#include "render/sprite/tileset.hpp"

#include <stdexcept>
#include <utility>

namespace render {
	Tileset::Tileset(bgfx::TextureHandle texture, std::vector<Rectf> uvs)
		: m_Texture(texture)
		, m_Uvs(std::move(uvs))
	{}

	Tileset Tileset::FromGrid(bgfx::TextureHandle texture, uint32_t columns, uint32_t rows)
	{
		if (columns == 0 || rows == 0) {
			throw std::invalid_argument("Tileset grid must have at least one column and one row");
		}

		const float cellW = 1.0f / static_cast<float>(columns);
		const float cellH = 1.0f / static_cast<float>(rows);

		std::vector<Rectf> uvs;
		uvs.reserve(static_cast<size_t>(columns) * rows);
		for (uint32_t row = 0; row < rows; ++row) {
			for (uint32_t column = 0; column < columns; ++column) {
				uvs.push_back({ static_cast<float>(column) * cellW, static_cast<float>(row) * cellH, cellW, cellH });
			}
		}
		return Tileset(texture, std::move(uvs));
	}

	bgfx::TextureHandle Tileset::Texture() const
	{
		return m_Texture;
	}

	size_t Tileset::TileCount() const
	{
		return m_Uvs.size();
	}

	bool Tileset::Contains(uint16_t id) const
	{
		return id < m_Uvs.size();
	}

	const Rectf& Tileset::Uv(uint16_t id) const
	{
		return m_Uvs.at(id);
	}

	uint16_t Tileset::AddTile(const Rectf& uv)
	{
		if (m_Uvs.size() >= UINT16_MAX) {
			throw std::out_of_range("Tileset is full");
		}
		m_Uvs.push_back(uv);
		return static_cast<uint16_t>(m_Uvs.size() - 1);
	}
}
