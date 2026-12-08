#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace core {

	std::vector<uint8_t> ReadFileBytes(const std::string& path);

	std::string AssetPath(const std::string& relative);

}
