#ifndef GAME_GAME_HPP
#define GAME_GAME_HPP

#include <SFML/Graphics.hpp>

#include <vector>

#include "Enemy.hpp"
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
  void reset();
  void loseLife();
  void drawHud();

  Level m_level;
  sf::RenderWindow m_window;
  Player m_player{Vector2D{}}; // placeholder, replaced in init()

  enum class State { Playing, Won, Lost };
  State m_state{State::Playing};
  int m_lives{3};
  int m_score{0};
  int m_totalFish{0};
  float m_invulnerable{0.f};
  Vector2D m_start;
  std::vector<Vector2D> m_fish;
  std::vector<Enemy> m_enemies;
  std::vector<Projectile> m_shots;
};

#endif // GAME_GAME_HPP
