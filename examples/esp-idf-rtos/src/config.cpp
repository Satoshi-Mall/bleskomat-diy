#include "config.h"
#include "util.h"

#include <nvs.h>
#include <nvs_flash.h>

#include <cstdlib>
#include <map>
#include <string>

namespace {

	const char* nvsNamespace = "rtos_pattern";
	const unsigned short nvsKeyMaxLength = 15;

	const std::map<std::string, std::string> defaultValues = {
		{ "fiatCurrency", "EUR" },
		{ "fiatPrecision", "2" },
		{ "coinValues", "0.05,0.10,0.20,0.50,1.00,2.00" },
		{ "coinValueIncrement", "0.05" },
		{ "coinSignalPin", "3" },
		{ "coinInhibitPin", "1" },
		{ "coinBaudRate", "9600" },
		{ "coinAcceptorType", "hx616" },
		{ "buttonPin", "33" },
		{ "buttonDelay", "5000" },
		{ "buttonDebounce", "100" },
		{ "logLevel", "info" }
	};

	std::map<std::string, std::string> values;

	std::string truncateNvsKey(const char* key) {
		return std::string(key).substr(0, nvsKeyMaxLength);
	}

	bool readStringFromNvs(nvs_handle_t handle, const char* key, std::string &out) {
		const std::string nvsKey = truncateNvsKey(key);
		size_t length = 0;
		if (nvs_get_str(handle, nvsKey.c_str(), nullptr, &length) != ESP_OK || length == 0) {
			return false;
		}
		std::string buffer(length, '\0');
		if (nvs_get_str(handle, nvsKey.c_str(), buffer.data(), &length) != ESP_OK) {
			return false;
		}
		if (!buffer.empty() && buffer.back() == '\0') {
			buffer.pop_back();
		}
		out = buffer;
		return true;
	}
}

namespace config {

	void init() {
		values.clear();
		nvs_handle_t handle;
		const bool nvsOpen = nvs_open(nvsNamespace, NVS_READONLY, &handle) == ESP_OK;
		for (const auto &entry : defaultValues) {
			std::string stored;
			if (nvsOpen && readStringFromNvs(handle, entry.first.c_str(), stored)) {
				values[entry.first] = stored;
			} else {
				values[entry.first] = entry.second;
			}
		}
		if (nvsOpen) {
			nvs_close(handle);
		}
	}

	std::string getString(const char* key) {
		const auto it = values.find(key);
		if (it == values.end()) {
			return "";
		}
		return it->second;
	}

	unsigned int getUnsignedInt(const char* key) {
		const std::string value = getString(key);
		if (value.empty()) {
			return 0;
		}
		return static_cast<unsigned int>(std::stoul(value));
	}

	unsigned short getUnsignedShort(const char* key) {
		return static_cast<unsigned short>(getUnsignedInt(key));
	}

	float getFloat(const char* key) {
		const std::string value = getString(key);
		if (value.empty()) {
			return 0;
		}
		return std::strtof(value.c_str(), nullptr);
	}

	std::vector<float> getFloatVector(const char* key) {
		return util::stringListToFloatVector(getString(key));
	}

	bool getBool(const char* key) {
		const std::string value = getString(key);
		return value == "true" || value == "1";
	}

	std::string getConfigurationsAsString() {
		std::string text = "configurations:\n";
		for (const auto &entry : values) {
			text += "  " + entry.first + "=" + entry.second + "\n";
		}
		if (!text.empty() && text.back() == '\n') {
			text.pop_back();
		}
		return text;
	}
}
