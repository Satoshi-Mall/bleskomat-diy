#ifndef RTOS_PATTERN_CONFIG_H
#define RTOS_PATTERN_CONFIG_H

#include <string>
#include <vector>

namespace config {
	void init();
	std::string getString(const char* key);
	unsigned int getUnsignedInt(const char* key);
	unsigned short getUnsignedShort(const char* key);
	float getFloat(const char* key);
	std::vector<float> getFloatVector(const char* key);
	bool getBool(const char* key);
	std::string getConfigurationsAsString();
}

#endif
