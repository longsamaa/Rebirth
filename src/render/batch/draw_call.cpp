#include "render/batch/draw_call.hpp"

namespace render {
	uint32_t Color::ToAbgr() const
	{
		return (static_cast<uint32_t>(a) << 24) | (static_cast<uint32_t>(b) << 16)
			| (static_cast<uint32_t>(g) << 8) | static_cast<uint32_t>(r);
	}
}