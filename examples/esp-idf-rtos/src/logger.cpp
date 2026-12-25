#include "logger.h"
#include "config.h"

#include <esp_log.h>

#include <cstdint>
#include <map>
#include <string>

namespace {

	const char* tag = "app";
	const char* defaultLogLevel = "info";
	uint8_t configuredLogLevelValue = 2;

	const std::map<std::string, uint8_t> logLevelValues = {
		{ "trace", 0 },
		{ "debug", 1 },
		{ "info", 2 },
		{ "warn", 3 },
		{ "error", 4 },
		{ "none", 5 }
	};

	uint8_t getLogLevelValue(const char* logLevel) {
		const auto it = logLevelValues.find(logLevel);
		if (it == logLevelValues.end()) {
			return 5;
		}
		return it->second;
	}

	void writeToEspLog(const std::string &msg, const char* logLevel) {
		if (std::string(logLevel) == "error") {
			ESP_LOGE(tag, "%s", msg.c_str());
		} else if (std::string(logLevel) == "warn") {
			ESP_LOGW(tag, "%s", msg.c_str());
		} else if (std::string(logLevel) == "debug" || std::string(logLevel) == "trace") {
			ESP_LOGD(tag, "%s", msg.c_str());
		} else {
			ESP_LOGI(tag, "%s", msg.c_str());
		}
	}
}

namespace logger {

	void init() {
		configuredLogLevelValue = getLogLevelValue(config::getString("logLevel").c_str());
		esp_log_level_set(tag, ESP_LOG_DEBUG);
	}

	void write(const std::string &msg, const char* logLevel) {
		write(msg.c_str(), logLevel);
	}

	void write(const std::string &msg) {
		write(msg.c_str(), defaultLogLevel);
	}

	void write(const char* msg) {
		write(msg, defaultLogLevel);
	}

	void write(const char* msg, const char* logLevel) {
		if (getLogLevelValue(logLevel) >= configuredLogLevelValue) {
			writeToEspLog(msg, logLevel);
		}
	}
}
