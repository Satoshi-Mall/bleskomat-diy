#include "coin-acceptor/dg600f.h"
#include "config.h"
#include "events.h"
#include "logger.h"
#include "util.h"

#include <driver/gpio.h>
#include <driver/uart.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>

#include <cstdint>
#include <deque>
#include <vector>

namespace {

	enum class State {
		uninitialized,
		initialized,
		failed
	};

	State state = State::uninitialized;
	float accumulatedValue = 0.00f;
	std::deque<int> buffer;
	std::vector<float> coinValues;
	gpio_num_t signalPin = GPIO_NUM_NC;
	gpio_num_t inhibitPin = GPIO_NUM_NC;
	unsigned int baudRate = 9600;
	unsigned short fiatPrecision = 2;
	const uart_port_t uartPort = UART_NUM_2;
	QueueHandle_t uartQueue = nullptr;

	float getCoinValue(const int &byteIn) {
		const int index = byteIn - 1;
		if (index >= 0 && index < static_cast<int>(coinValues.size())) {
			return coinValues[index];
		}
		return 0;
	}

	void parseBuffer() {
		while (buffer.size() >= 3) {
			const int byte1 = buffer.front();
			buffer.pop_front();
			if (byte1 != 0xAA) {
				continue;
			}
			const int byte2 = buffer.front();
			buffer.pop_front();
			const float coinValue = getCoinValue(byte2);
			if (coinValue <= 0) {
				continue;
			}
			const int byte3 = buffer.front();
			buffer.pop_front();
			if (byte3 != (byte1 ^ byte2)) {
				continue;
			}
			accumulatedValue += coinValue;
			logger::write("Coin inserted with value = " + util::floatToStringWithPrecision(coinValue, fiatPrecision));
			events::Event event {};
			event.type = events::Type::coinAccepted;
			event.amount = coinValue;
			events::post(event);
		}
	}

	void task(void*) {
		uart_event_t uartEvent;
		uint8_t bytes[64];
		while (true) {
			if (xQueueReceive(uartQueue, &uartEvent, portMAX_DELAY) != pdTRUE) {
				continue;
			}
			if (state != State::initialized || uartEvent.type != UART_DATA) {
				continue;
			}
			const int read = uart_read_bytes(uartPort, bytes, uartEvent.size, 0);
			for (int i = 0; i < read; i++) {
				if (bytes[i] > 0 && bytes[i] < 254) {
					buffer.push_back(bytes[i]);
				}
			}
			parseBuffer();
		}
	}
}

namespace coinAcceptor_dg600f {

	void init() {
		signalPin = static_cast<gpio_num_t>(config::getUnsignedShort("coinSignalPin"));
		inhibitPin = static_cast<gpio_num_t>(config::getUnsignedShort("coinInhibitPin"));
		baudRate = config::getUnsignedInt("coinBaudRate");
		coinValues = config::getFloatVector("coinValues");
		fiatPrecision = config::getUnsignedShort("fiatPrecision");

		if (static_cast<int>(signalPin) <= 0 || static_cast<int>(inhibitPin) <= 0 || baudRate == 0) {
			logger::write("Cannot initialize DG600F coin acceptor: pin or baud rate not set", "warn");
			state = State::failed;
			return;
		}

		logger::write("Initializing DG600F coin acceptor...");
		uart_config_t uartConfig = {};
		uartConfig.baud_rate = static_cast<int>(baudRate);
		uartConfig.data_bits = UART_DATA_8_BITS;
		uartConfig.parity = UART_PARITY_EVEN;
		uartConfig.stop_bits = UART_STOP_BITS_1;
		uartConfig.flow_ctrl = UART_HW_FLOWCTRL_DISABLE;
		uartConfig.source_clk = UART_SCLK_DEFAULT;

		uart_driver_install(uartPort, 1024, 0, 16, &uartQueue, 0);
		uart_param_config(uartPort, &uartConfig);
		uart_set_pin(uartPort, UART_PIN_NO_CHANGE, signalPin, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

		gpio_set_direction(inhibitPin, GPIO_MODE_OUTPUT);
		state = State::initialized;
		disinhibit();
		xTaskCreate(task, "dg600f", 4096, nullptr, 6, nullptr);
	}

	float getAccumulatedValue() {
		return accumulatedValue;
	}

	void resetAccumulatedValue() {
		accumulatedValue = 0.00f;
	}

	void inhibit() {
		if (state == State::initialized) {
			gpio_set_level(inhibitPin, 0);
		}
	}

	void disinhibit() {
		if (state == State::initialized) {
			gpio_set_level(inhibitPin, 1);
		}
	}
}
