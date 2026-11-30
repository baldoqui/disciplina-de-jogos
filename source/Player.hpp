#ifndef GAME_PLAYER_HPP
#define GAME_PLAYER_HPP

#include <SFML/Graphics.hpp>

#include "Entity.hpp"
#include "TileMap.hpp"
#include "Vector2D.hpp"

/**
 * @file Player.hpp
 * @brief The player character: an Entity driven by the keyboard.
 *
 * Player IS an Entity, so it already carries body, collision, active and id.
 * It adds the input handling, the per-step update and its own drawing.
 */
class Player : public Entity {
public:
  /**
   * @brief Creates the player centred at a world position.
   * @param start World position (pixels) of the player's centre.
   * @post id == PLAYER_ID.
   */
  explicit Player(const Vector2D &start);

  /**
   * @brief Advances the player by one fixed step: reads the arrow keys, sets
   *        the horizontal velocity and integrates the body.
   * @param dt  Timestep in seconds.
   * @param map Level tiles, for collision queries.
   */
  void update(float dt, const TileMap &map);

  /// Draws the player. Does not clear or display the target.
  void draw(sf::RenderTarget &target) const;

private:
  /// Finds the first wall tile the player overlaps.
  /// @return true and its column/row in col/row, or false if there is none.
  bool findWall(const TileMap &map, int &col, int &row) const;

  /// Pushes the player out of walls along each axis after it has moved.
  void resolveX(const TileMap &map);
  void resolveY(const TileMap &map);

  /// Horizontal speed, in pixels per second.
  static constexpr float SPEED = 250.0f;

  static constexpr float GRAVITY = 1800.0f;

  /// Initial upward speed of a jump, in pixels per second.
  static constexpr float JUMP_SPEED = 850.0f;

  bool m_onGround{false};

  sf::RectangleShape m_shape;
};

#endif // GAME_PLAYER_HPP
