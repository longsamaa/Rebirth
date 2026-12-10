#include "render/resources/uniform.hpp"

namespace render {
	Uniform::Uniform(const char* name, bgfx::UniformType::Enum type, uint16_t count)
		: m_Handle(bgfx::createUniform(name, type, count))
	{}

	Uniform::~Uniform()
	{
		if (bgfx::isValid(m_Handle)) {
			bgfx::destroy(m_Handle);
		}
	}

	bgfx::UniformHandle Uniform::Handle() const
	{
		return m_Handle;
	}
}