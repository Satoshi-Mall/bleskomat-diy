#include "button.h"
#include "config.h"
#include "events.h"
#include "logger.h"

#include <driver/gpio.h>
#include <esp_timer.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>

namespace {

	enum class State {
		uninitialized,
		initialized,
		failed
	};

	State state = State::uninitialized;
	bool pressed = false;
	int lastLevel = 1;
	int64_t lastChangeUs = 0;
	unsigned int debounceMs = 100;
	gpio_num_t pin = GPIO_NUM_NC;
	QueueHandle_t edgeQueue = nullptr;

	void IRAM_ATTR onEdge(void*) {
		const int level = gpio_get_level(pin);
		BaseType_t woken = pdFALSE;
		xQueueSendFromISR(edgeQueue, &level, &woken);
		if (woken == pdTRUE) {
			portYIELD_FROM_ISR();
		}
	}

	void task(void*) {
		int level = 1;
		while (true) {
			if (xQueueReceive(edgeQueue, &level, portMAX_DELAY) != pdTRUE) {
				continue;
			}
			const int64_t nowUs = esp_timer_get_time();
			if ((nowUs - lastChangeUs) < static_cast<int64_t>(debounceMs) * 1000) {
				continue;
			}
			if (level == lastLevel) {
				continue;
			}
			lastLevel = level;
			lastChangeUs = nowUs;
			pressed = (level == 1);
			events::Event event {};
			event.amount = 0;
			if (pressed) {
				logger::write("Button pressed");
				event.type = events::Type::buttonPressed;
			} else {
				logger::write("Button released");
				event.type = events::Type::buttonReleased;
			}
			events::post(event);
		}
	}
}

namespace button {

	void init() {
		pin = static_cast<gpio_num_t>(config::getUnsignedShort("buttonPin"));
		debounceMs = config::getUnsignedInt("buttonDebounce");
		if (pin == GPIO_NUM_NC || static_cast<int>(pin) <= 0) {
			logger::write("Cannot initialize button: \"buttonPin\" not set", "warn");
			state = State::failed;
			return;
		}

		logger::write("Initializing button...");
		edgeQueue = xQueueCreate(8, sizeof(int));

		gpio_config_t io = {};
		io.pin_bit_mask = 1ULL << pin;
		io.mode = GPIO_MODE_INPUT;
		io.pull_down_en = GPIO_PULLDOWN_ENABLE;
		io.pull_up_en = GPIO_PULLUP_DISABLE;
		io.intr_type = GPIO_INTR_ANYEDGE;
		gpio_config(&io);

		const esp_err_t isrErr = gpio_install_isr_service(0);
		if (isrErr != ESP_OK && isrErr != ESP_ERR_INVALID_STATE) {
			logger::write("Cannot install GPIO ISR service", "error");
			state = State::failed;
			return;
		}
		gpio_isr_handler_add(pin, onEdge, nullptr);

		lastLevel = gpio_get_level(pin);
		xTaskCreate(task, "button", 3072, nullptr, 5, nullptr);
		state = State::initialized;
	}

	bool isPressed() {
		return state == State::initialized && pressed;
	}
}
