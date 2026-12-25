#include "app.h"
#include "button.h"
#include "coin-acceptor.h"
#include "config.h"
#include "events.h"
#include "logger.h"
#include "screen.h"

#include <esp_timer.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

namespace {

	unsigned int buttonDelayMs = 5000;
	float amountShown = 0;
	int64_t tradeCompleteTimeUs = 0;

	void disinhibitAcceptors() {
		if (coinAcceptor::isInhibited()) {
			coinAcceptor::disinhibit();
		}
	}

	void inhibitAcceptors() {
		if (!coinAcceptor::isInhibited()) {
			coinAcceptor::inhibit();
		}
	}

	void resetAccumulatedValues() {
		coinAcceptor::resetAccumulatedValue();
	}

	void showIdleScreen() {
		screen::showInsertFiatScreen(0);
		amountShown = 0;
	}

	void handleCoinAccepted() {
		const std::string currentScreen = screen::getCurrentScreen();
		const float accumulatedValue = coinAcceptor::getAccumulatedValue();
		if (
			accumulatedValue > 0 &&
			currentScreen != "insertFiat" &&
			currentScreen != "tradeComplete"
		) {
			screen::showInsertFiatScreen(accumulatedValue);
			amountShown = accumulatedValue;
			return;
		}
		if (currentScreen == "insertFiat" && amountShown != accumulatedValue) {
			screen::showInsertFiatScreen(accumulatedValue);
			amountShown = accumulatedValue;
		}
	}

	void handleButtonPressed() {
		const std::string currentScreen = screen::getCurrentScreen();
		const float accumulatedValue = coinAcceptor::getAccumulatedValue();
		if (currentScreen == "insertFiat" && accumulatedValue > 0) {
			screen::showTradeCompleteScreen(accumulatedValue, "LNURL-EXAMPLE");
			logger::write("Trade completed");
			inhibitAcceptors();
			tradeCompleteTimeUs = esp_timer_get_time();
			return;
		}
		if (currentScreen == "tradeComplete") {
			const int64_t elapsedMs = (esp_timer_get_time() - tradeCompleteTimeUs) / 1000;
			if (elapsedMs > buttonDelayMs) {
				resetAccumulatedValues();
				showIdleScreen();
				logger::write("Screen cleared");
			}
		}
	}

	void task(void*) {
		buttonDelayMs = config::getUnsignedInt("buttonDelay");
		showIdleScreen();
		disinhibitAcceptors();

		events::Event event {};
		while (true) {
			if (!events::receive(event, portMAX_DELAY)) {
				continue;
			}
			if (event.type == events::Type::coinAccepted) {
				handleCoinAccepted();
			} else if (event.type == events::Type::buttonPressed) {
				handleButtonPressed();
			}

			if (screen::getCurrentScreen() == "insertFiat") {
				disinhibitAcceptors();
			} else if (screen::getCurrentScreen() == "tradeComplete") {
				inhibitAcceptors();
			}
		}
	}
}

namespace app {

	void start() {
		xTaskCreate(task, "app", 4096, nullptr, 4, nullptr);
	}
}
