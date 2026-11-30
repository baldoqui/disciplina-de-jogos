#ifndef GAME_GAME_HPP
#define GAME_GAME_HPP

#include <SFML/Graphics.hpp>

#include "Level.hpp"
#include "Player.hpp"

/**
 * @file Game.hpp
 * @brief Owns the window, the level and the player, and runs the main loop.
 *
 * Usage: call init() once, then run().
 */
class Game {
public:
  /// Loads the level, opens the window and places the player.
  /// @return false if the level file cannot be loaded.
  bool init();

  /// Runs the main loop until the window is closed.
  void run();

private:
  void processEvents();
  void update(float dt);
  void render();

  Level m_level;
  sf::RenderWindow m_window;
  Player m_player{Vector2D{}}; // placeholder, replaced in init()
};

#endif // GAME_GAME_HPP
