#ifndef RTOS_PATTERN_SCREEN_CONSOLE_H
#define RTOS_PATTERN_SCREEN_CONSOLE_H

#include <string>

namespace screen_console {
	void init();
	void showInsertFiatScreen(const float &amount);
	void showTradeCompleteScreen(const float &amount, const std::string &qrcodeData);
}

#endif
