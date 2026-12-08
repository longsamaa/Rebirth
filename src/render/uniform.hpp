#pragma once

#include <bgfx/bgfx.h>

namespace render {

	class Uniform {
	public:
		Uniform(const char* name, bgfx::UniformType::Enum type, uint16_t count = 1)
			: m_Handle(bgfx::createUniform(name, type, count))
		{
		}

		~Uniform()
		{
			if (bgfx::isValid(m_Handle)) {
				bgfx::destroy(m_Handle);
			}
		}

		Uniform(const Uniform&) = delete;
		Uniform& operator=(const Uniform&) = delete;
		Uniform(Uniform&&) = delete;
		Uniform& operator=(Uniform&&) = delete;

		bgfx::UniformHandle Handle() const { return m_Handle; }

	private:
		bgfx::UniformHandle m_Handle = BGFX_INVALID_HANDLE;
	};

}
