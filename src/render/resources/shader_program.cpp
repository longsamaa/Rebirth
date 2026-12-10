#include "render/resources/shader_program.hpp"

#include "core/file.hpp"

#include <spdlog/spdlog.h>

#include <cstring>
#include <stdexcept>
#include <utility>

namespace render {
	const	bgfx::ShaderHandle ShaderProgram::loadShader(const std::string& name)
	{
		const std::string path = core::AssetPath(
			std::string("shaders/bin/") + ShaderProgram::PlatformDirectory() + "/" + name + ".sc.bin");
		const std::vector<uint8_t> bytes = core::ReadFileBytes(path);

		const bgfx::Memory* mem = bgfx::alloc(static_cast<uint32_t>(bytes.size() + 1));
		std::memcpy(mem->data, bytes.data(), bytes.size());
		mem->data[bytes.size()] = '\0';

		bgfx::ShaderHandle handle = bgfx::createShader(mem);
		if (!bgfx::isValid(handle)) {
			throw std::runtime_error("Cannot create shader: " + path);
		}
		bgfx::setName(handle, name.c_str());
		return handle;
	}

	ShaderProgram::ShaderProgram(bgfx::ProgramHandle handle)
		: m_Handle(handle)
	{}

	ShaderProgram::~ShaderProgram()
	{
		Destroy();
	}

	ShaderProgram::ShaderProgram(ShaderProgram&& other) noexcept
		: m_Handle(std::exchange(other.m_Handle, bgfx::ProgramHandle{ bgfx::kInvalidHandle }))
	{}

	ShaderProgram& ShaderProgram::operator=(ShaderProgram&& other) noexcept
	{
		if (this != &other) {
			Destroy();
			m_Handle = std::exchange(other.m_Handle, bgfx::ProgramHandle{ bgfx::kInvalidHandle });
		}
		return *this;
	}

	void ShaderProgram::Destroy()
	{
		if (bgfx::isValid(m_Handle)) {
			bgfx::destroy(m_Handle);
			m_Handle = BGFX_INVALID_HANDLE;
		}
	}

	const char* ShaderProgram::PlatformDirectory()
	{
		switch (bgfx::getRendererType()) {
		case bgfx::RendererType::Direct3D11:
		case bgfx::RendererType::Direct3D12:
			return "dx11";
		case bgfx::RendererType::OpenGL:
			return "glsl";
		case bgfx::RendererType::OpenGLES:
			return "essl";
		case bgfx::RendererType::Vulkan:
			return "spirv";
		case bgfx::RendererType::Metal:
			return "metal";
		default:
			throw std::runtime_error("No compiled shaders for this renderer");
		}
	}

	ShaderProgram ShaderProgram::Load(const std::string& vertexName, const std::string& fragmentName)
	{
		bgfx::ShaderHandle vs = loadShader(vertexName);
		bgfx::ShaderHandle fs = BGFX_INVALID_HANDLE;
		try {
			fs = loadShader(fragmentName);
		}
		catch (...) {
			bgfx::destroy(vs);
			throw;
		}

		bgfx::ProgramHandle program = bgfx::createProgram(vs, fs, true);
		if (!bgfx::isValid(program)) {
			throw std::runtime_error("Cannot link program: " + vertexName + " + " + fragmentName);
		}

		spdlog::info("Shader program loaded: {} + {} ({})", vertexName, fragmentName, PlatformDirectory());
		return ShaderProgram(program);
	}

	bgfx::ProgramHandle ShaderProgram::Handle() const
	{
		return m_Handle;
	}

	bool ShaderProgram::IsValid() const
	{
		return bgfx::isValid(m_Handle);
	}
}