#ifndef GAME_ENEMY_HPP
#define GAME_ENEMY_HPP

#include <vector>

#include <SFML/Graphics.hpp>

#include "Entity.hpp"
#include "TileMap.hpp"
#include "Vector2D.hpp"

/// A bullet fired by a shooter. Dies when it hits a wall.
struct Projectile {
  Vector2D position;
  Vector2D velocity;
  bool alive{true};

  static constexpr float RADIUS = 8.0f;

  void update(float dt, const TileMap &map);
  [[nodiscard]] AABB bounds() const noexcept;
  void draw(sf::RenderTarget &target) const;
};

/// Enemy that either patrols back and forth or stands still and shoots.
class Enemy : public Entity {
public:
  enum class Kind { Patrol, Shooter };

  /// @param tileCentre Centre of the spawn tile, in pixels.
  Enemy(Kind kind, const Vector2D &tileCentre);

  /// Patrol: walks and turns at walls and ledges.
  /// Shooter: fires towards the player every few seconds into `shots`.
  void update(float dt, const TileMap &map, const Vector2D &playerPos,
              std::vector<Projectile> &shots);

  void draw(sf::RenderTarget &target) const;

private:
  static constexpr float HALF = 26.0f;
  static constexpr float SPEED = 90.0f;
  static constexpr float SHOT_SPEED = 320.0f;
  static constexpr float SHOT_INTERVAL = 2.0f;

  Kind m_kind;
  float m_dir{1.0f};
  float m_timer{0.0f};
  sf::RectangleShape m_shape;
};

#endif // GAME_ENEMY_HPP
