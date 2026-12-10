#pragma once

#include <bgfx/bgfx.h>

namespace render {
	class Uniform {
	public:
		Uniform(const char* name, bgfx::UniformType::Enum type, uint16_t count = 1);
		~Uniform();

		Uniform(const Uniform&) = delete;
		Uniform& operator=(const Uniform&) = delete;
		Uniform(Uniform&&) = delete;
		Uniform& operator=(Uniform&&) = delete;

		bgfx::UniformHandle Handle() const;

	private:
		bgfx::UniformHandle m_Handle = BGFX_INVALID_HANDLE;
	};
}