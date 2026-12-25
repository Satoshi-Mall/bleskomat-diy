#ifndef RTOS_PATTERN_LOGGER_H
#define RTOS_PATTERN_LOGGER_H

#include <string>

namespace logger {
	void init();
	void write(const std::string &msg, const char* logLevel);
	void write(const std::string &msg);
	void write(const char* msg);
	void write(const char* msg, const char* logLevel);
}

#endif
