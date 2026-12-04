#include "Level.hpp"

bool Level::load(const std::string &csvPath) {
  if (!m_tiles.loadCSV(csvPath))
    return false;

  m_markers = LevelMarkers{};
  for (int row = 0; row < m_tiles.height(); row++)
    for (int col = 0; col < m_tiles.width(); col++) {
      const Vector2D centre = m_tiles.toWorld(col, row);
      switch (m_tiles.at(col, row)) {
      case FISH_TILE:
        m_markers.fish.push_back(centre);
        break;
      case EXIT_TILE:
        m_markers.exit = centre;
        break;
      case PATROL_TILE:
        m_markers.patrols.push_back(centre);
        break;
      case SHOOTER_TILE:
        m_markers.shooters.push_back(centre);
        break;
      default:
        break;
      }
    }
  return true;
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

  sf::RectangleShape door({TILE_SIZE * 0.6f, TILE_SIZE});
  door.setOrigin({TILE_SIZE * 0.3f, TILE_SIZE * 0.5f});
  door.setPosition({m_markers.exit.x, m_markers.exit.y});
  door.setFillColor(sf::Color(50, 170, 80));
  door.setOutlineThickness(3.f);
  door.setOutlineColor(sf::Color(240, 200, 40));
  target.draw(door);
}

const LevelMarkers &Level::markers() const noexcept { return m_markers; }

const TileMap &Level::tiles() const noexcept { return m_tiles; }

sf::Vector2u Level::pixelSize() const noexcept {
  unsigned width, height;

  width = static_cast<unsigned int>(m_tiles.width() * TILE_SIZE);
  height = static_cast<unsigned int>(m_tiles.height() * TILE_SIZE);

  return {width, height};
}
