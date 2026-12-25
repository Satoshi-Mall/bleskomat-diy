#include "screen/console.h"
#include "config.h"
#include "logger.h"
#include "util.h"

#include <string>

namespace {

	std::string currentScreen;
	std::string amountText(const float &amount) {
		return util::floatToStringWithPrecision(amount, config::getUnsignedShort("fiatPrecision"))
			+ " " + config::getString("fiatCurrency");
	}
}

namespace screen_console {

	void init() {
		logger::write("Initializing console screen...");
		currentScreen.clear();
	}

	void showInsertFiatScreen(const float &amount) {
		logger::write("screen insertFiat: " + amountText(amount));
		currentScreen = "insertFiat";
	}

	void showTradeCompleteScreen(const float &amount, const std::string &qrcodeData) {
		logger::write("screen tradeComplete: " + amountText(amount) + " qr=" + qrcodeData);
		currentScreen = "tradeComplete";
	}
}
