#ifndef RTOS_PATTERN_UTIL_H
#define RTOS_PATTERN_UTIL_H

#include <string>
#include <vector>

namespace util {
	std::vector<float> stringListToFloatVector(const std::string &stringList, const char delimiter = ',');
	std::string floatToStringWithPrecision(const float &value, const unsigned short &precision = 2);
}

#endif
