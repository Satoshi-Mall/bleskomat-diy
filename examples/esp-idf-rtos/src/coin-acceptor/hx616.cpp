#include "coin-acceptor/hx616.h"
#include "config.h"
#include "events.h"
#include "logger.h"

#include <driver/gpio.h>
#include <esp_timer.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>

#include <cstdint>

namespace {

	enum class State {
		uninitialized,
		initialized,
		failed
	};

	State state = State::uninitialized;
	float valueIncrement = 0.05f;
	uint16_t numPulses = 0;
	gpio_num_t pin = GPIO_NUM_NC;
	QueueHandle_t edgeQueue = nullptr;
	int64_t fallTimeUs = 0;
	const int64_t minPulseUs = 20 * 1000;
	const int64_t maxPulseUs = 200 * 1000;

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
			if (state != State::initialized) {
				continue;
			}
			if (level == 0) {
				fallTimeUs = esp_timer_get_time();
				continue;
			}
			if (fallTimeUs == 0) {
				continue;
			}
			const int64_t widthUs = esp_timer_get_time() - fallTimeUs;
			fallTimeUs = 0;
			if (widthUs < minPulseUs || widthUs > maxPulseUs) {
				continue;
			}
			numPulses++;
			events::Event event {};
			event.type = events::Type::coinAccepted;
			event.amount = valueIncrement;
			events::post(event);
			logger::write("Coin pulse accepted");
		}
	}
}

namespace coinAcceptor_hx616 {

	void init() {
		pin = static_cast<gpio_num_t>(config::getUnsignedShort("coinSignalPin"));
		valueIncrement = config::getFloat("coinValueIncrement");
		if (static_cast<int>(pin) <= 0) {
			logger::write("Cannot initialize coin acceptor: \"coinSignalPin\" not set", "warn");
			state = State::failed;
			return;
		}

		logger::write("Initializing HX616 coin acceptor...");
		edgeQueue = xQueueCreate(16, sizeof(int));

		gpio_config_t io = {};
		io.pin_bit_mask = 1ULL << pin;
		io.mode = GPIO_MODE_INPUT;
		io.pull_up_en = GPIO_PULLUP_ENABLE;
		io.pull_down_en = GPIO_PULLDOWN_DISABLE;
		io.intr_type = GPIO_INTR_ANYEDGE;
		gpio_config(&io);

		const esp_err_t isrErr = gpio_install_isr_service(0);
		if (isrErr != ESP_OK && isrErr != ESP_ERR_INVALID_STATE) {
			logger::write("Cannot install GPIO ISR service", "error");
			state = State::failed;
			return;
		}
		gpio_isr_handler_add(pin, onEdge, nullptr);
		state = State::initialized;
		xTaskCreate(task, "hx616", 3072, nullptr, 6, nullptr);
	}

	float getAccumulatedValue() {
		return numPulses * valueIncrement;
	}

	void resetAccumulatedValue() {
		numPulses = 0;
	}
}
