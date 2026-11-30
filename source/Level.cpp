#include "Level.hpp"

bool Level::load(const std::string &csvPath) {
  bool ok = m_tiles.loadCSV(csvPath);
  return ok;
}

void Level::draw(sf::RenderTarget &target) const {
  sf::RectangleShape tile({TILE_SIZE, TILE_SIZE});
  tile.setFillColor(sf ::Color(110, 75, 50));

  for (int row = 0; row < m_tiles.height(); row++)
    for (int col = 0; col < m_tiles.width(); col++)
      if (m_tiles.isWall(col, row)) {
        tile.setPosition({col * TILE_SIZE, row * TILE_SIZE});
        target.draw(tile);
      }
}

const TileMap &Level::tiles() const noexcept { return m_tiles; }

sf::Vector2u Level::pixelSize() const noexcept {
  unsigned width, height;

  width = static_cast<unsigned int>(m_tiles.width() * TILE_SIZE);
  height = static_cast<unsigned int>(m_tiles.height() * TILE_SIZE);

  return {width, height};
}
