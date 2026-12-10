#include "resource/resource_manager.hpp"

#include "core/file.hpp"

#include <spdlog/spdlog.h>

#include <stdexcept>
#include <utility>

namespace resource {
	ResourceManager::ResourceManager() = default;

	ResourceManager::~ResourceManager()
	{
		Clear();
	}

	ResourceManager& ResourceManager::instance()
	{
		static ResourceManager manager;
		return manager;
	}

	render::Texture& ResourceManager::LoadTexture(const std::string& name, const std::string& relativePath)
	{
		if (render::Texture* existing = FindTexture(name)) {
			return *existing;
		}

		auto texture = std::make_unique<render::Texture>(render::Texture::LoadFromFile(core::AssetPath(relativePath)));
		render::Texture& result = *texture;
		m_Textures.emplace(name, std::move(texture));
		spdlog::info("Resource texture loaded: {} ({})", name, relativePath);
		return result;
	}

	render::Texture* ResourceManager::FindTexture(const std::string& name)
	{
		const auto it = m_Textures.find(name);
		return it == m_Textures.end() ? nullptr : it->second.get();
	}

	render::Texture& ResourceManager::GetTexture(const std::string& name)
	{
		render::Texture* texture = FindTexture(name);
		if (texture == nullptr) {
			throw std::out_of_range("Texture not found: " + name);
		}
		return *texture;
	}

	render::Tileset& ResourceManager::AddTileset(const std::string& name, render::Tileset tileset)
	{
		if (FindTileset(name) != nullptr) {
			throw std::invalid_argument("Tileset already exists: " + name);
		}

		auto stored = std::make_unique<render::Tileset>(std::move(tileset));
		render::Tileset& result = *stored;
		m_Tilesets.emplace(name, std::move(stored));
		return result;
	}

	render::Tileset& ResourceManager::CreateGridTileset(const std::string& name, const std::string& textureName,
		uint32_t columns, uint32_t rows)
	{
		const render::Texture& texture = GetTexture(textureName);
		return AddTileset(name, render::Tileset::FromGrid(texture.Handle(), columns, rows));
	}

	render::Tileset* ResourceManager::FindTileset(const std::string& name)
	{
		const auto it = m_Tilesets.find(name);
		return it == m_Tilesets.end() ? nullptr : it->second.get();
	}

	render::Tileset& ResourceManager::GetTileset(const std::string& name)
	{
		render::Tileset* tileset = FindTileset(name);
		if (tileset == nullptr) {
			throw std::out_of_range("Tileset not found: " + name);
		}
		return *tileset;
	}

	void ResourceManager::Clear()
	{
		m_Tilesets.clear();
		m_Textures.clear();
	}
}
