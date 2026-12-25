#include "screen.h"
#include "screen/console.h"

namespace {
	std::string currentScreen;
}

namespace screen {

	void init() {
		screen_console::init();
	}

	std::string getCurrentScreen() {
		return currentScreen;
	}

	void showInsertFiatScreen(const float &amount) {
		screen_console::showInsertFiatScreen(amount);
		currentScreen = "insertFiat";
	}

	void showTradeCompleteScreen(const float &amount, const std::string &qrcodeData) {
		screen_console::showTradeCompleteScreen(amount, qrcodeData);
		currentScreen = "tradeComplete";
	}
}
