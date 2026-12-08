#pragma once

#include <cstdint>

namespace platform {
	class SdlContext {
	public:
		explicit SdlContext(uint32_t flags);
		~SdlContext();

		SdlContext(const SdlContext&) = delete;
		SdlContext& operator=(const SdlContext&) = delete;
		SdlContext(SdlContext&&) = delete;
		SdlContext& operator=(SdlContext&&) = delete;
	};
}
