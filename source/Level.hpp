#ifndef GAME_LEVEL_HPP
#define GAME_LEVEL_HPP

#include <string>
#include <vector>

#include <SFML/Graphics.hpp>

#include "TileMap.hpp"
#include "Vector2D.hpp"

/// Positions (tile centres, in pixels) of the special tiles found in the CSV.
struct LevelMarkers {
  std::vector<Vector2D> fish;
  std::vector<Vector2D> patrols;
  std::vector<Vector2D> shooters;
  Vector2D exit;
};

/**
 * @file Level.hpp
 * @brief The playable level: its tile map and how it is drawn.
 *
 * Level owns the TileMap loaded from a CSV file and draws every WALL_TILE as
 * a TILE_SIZE x TILE_SIZE square. Other systems (player, collision) read the
 * tiles through tiles().
 */
class Level {
public:
  /**
   * @brief Loads the tile matrix from a CSV file (see TileMap::loadCSV).
   * @return true on success; on failure the level is left unchanged.
   */
  [[nodiscard]] bool load(const std::string &csvPath);

  /// Draws every wall tile. Does not clear or display the target.
  void draw(sf::RenderTarget &target) const;

  /// Read-only access to the tile matrix, e.g. for collision queries.
  [[nodiscard]] const TileMap &tiles() const noexcept;

  /// Level size in pixels (width * TILE_SIZE, height * TILE_SIZE).
  [[nodiscard]] sf::Vector2u pixelSize() const noexcept;

  [[nodiscard]] const LevelMarkers &markers() const noexcept;

private:
  TileMap m_tiles;
  LevelMarkers m_markers;
};

#endif // GAME_LEVEL_HPP
