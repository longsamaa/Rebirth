#pragma once

#include <bgfx/bgfx.h>

#include <string>

namespace render {

	class ShaderProgram {
	public:
		ShaderProgram() = default;
		~ShaderProgram();

		ShaderProgram(const ShaderProgram&) = delete;
		ShaderProgram& operator=(const ShaderProgram&) = delete;
		ShaderProgram(ShaderProgram&& other) noexcept;
		ShaderProgram& operator=(ShaderProgram&& other) noexcept;

		static ShaderProgram Load(const std::string& vertexName, const std::string& fragmentName);

		static const char* PlatformDirectory();

		static const bgfx::ShaderHandle loadShader(const std::string& name);
		
		bgfx::ProgramHandle Handle() const { return m_Handle; }
		bool IsValid() const { return bgfx::isValid(m_Handle); }

	private:
		explicit ShaderProgram(bgfx::ProgramHandle handle);
		void Destroy();

		bgfx::ProgramHandle m_Handle = BGFX_INVALID_HANDLE;
	};

}
