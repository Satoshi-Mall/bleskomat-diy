#ifndef RTOS_PATTERN_SCREEN_H
#define RTOS_PATTERN_SCREEN_H

#include <string>

namespace screen {
	void init();
	std::string getCurrentScreen();
	void showInsertFiatScreen(const float &amount);
	void showTradeCompleteScreen(const float &amount, const std::string &qrcodeData);
}

#endif
