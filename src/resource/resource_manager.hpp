#pragma once

#include "render/resources/texture.hpp"
#include "render/sprite/tileset.hpp"

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>

namespace resource {
	class ResourceManager {
	public:
		~ResourceManager();

		ResourceManager(const ResourceManager&) = delete;
		ResourceManager& operator=(const ResourceManager&) = delete;
		ResourceManager(ResourceManager&&) = delete;
		ResourceManager& operator=(ResourceManager&&) = delete;

		static ResourceManager& instance();

		render::Texture& LoadTexture(const std::string& name, const std::string& relativePath);
		render::Texture* FindTexture(const std::string& name);
		render::Texture& GetTexture(const std::string& name);

		render::Tileset& AddTileset(const std::string& name, render::Tileset tileset);
		render::Tileset& CreateGridTileset(const std::string& name, const std::string& textureName,
			uint32_t columns, uint32_t rows);
		render::Tileset* FindTileset(const std::string& name);
		render::Tileset& GetTileset(const std::string& name);

		void Clear();

	private:
		ResourceManager();

		std::unordered_map<std::string, std::unique_ptr<render::Texture>> m_Textures;
		std::unordered_map<std::string, std::unique_ptr<render::Tileset>> m_Tilesets;
	};
}
