#include "core/file.hpp"

#include <fstream>
#include <iterator>
#include <stdexcept>

#ifndef REBIRTH_ASSET_DIR
#define REBIRTH_ASSET_DIR "assets"
#endif

namespace core {

	std::vector<uint8_t> ReadFileBytes(const std::string& path)
	{
		std::ifstream file(path, std::ios::binary);
		if (!file) {
			throw std::runtime_error("Cannot open file: " + path);
		}
		return std::vector<uint8_t>(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
	}

	std::string AssetPath(const std::string& relative)
	{
		return std::string(REBIRTH_ASSET_DIR) + "/" + relative;
	}

}
