#include "util.h"

#include <cstdlib>
#include <iomanip>
#include <sstream>

namespace util {

	std::vector<float> stringListToFloatVector(const std::string &stringList, const char delimiter) {
		std::vector<float> values;
		if (stringList.empty()) {
			return values;
		}
		std::istringstream stream(stringList);
		std::string token;
		while (std::getline(stream, token, delimiter)) {
			values.push_back(std::strtof(token.c_str(), nullptr));
		}
		return values;
	}

	std::string floatToStringWithPrecision(const float &value, const unsigned short &precision) {
		std::ostringstream out;
		out << std::fixed << std::setprecision(precision) << value;
		return out.str();
	}
}
