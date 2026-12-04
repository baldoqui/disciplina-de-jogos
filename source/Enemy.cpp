#include "Enemy.hpp"

namespace {
bool solidAt(const TileMap &map, float x, float y) {
  int col, row;
  map.toIndices({x, y}, col, row);
  if (col < 0 || col >= map.width() || row < 0 || row >= map.height())
    return true;
  return map.isWall(col, row);
}
} // namespace

void Projectile::update(float dt, const TileMap &map) {
  position.x += velocity.x * dt;
  position.y += velocity.y * dt;
  if (solidAt(map, position.x, position.y))
    alive = false;
}

AABB Projectile::bounds() const noexcept {
  return AABB{{position.x - RADIUS, position.y - RADIUS},
              {position.x + RADIUS, position.y + RADIUS}};
}

void Projectile::draw(sf::RenderTarget &target) const {
  sf::CircleShape shape(RADIUS);
  shape.setOrigin({RADIUS, RADIUS});
  shape.setPosition({position.x, position.y});
  shape.setFillColor(sf::Color(40, 40, 40));
  target.draw(shape);
}

Enemy::Enemy(Kind kind, const Vector2D &tileCentre) : m_kind(kind) {
  collision.halfExtents = Vector2D{HALF, HALF};
  // Stand on the floor of the spawn tile.
  body.position = Vector2D{tileCentre.x, tileCentre.y + TILE_SIZE * 0.5f - HALF};

  m_shape.setSize({HALF * 2.f, HALF * 2.f});
  m_shape.setOrigin({HALF, HALF});
  m_shape.setFillColor(kind == Kind::Patrol ? sf::Color(200, 40, 40)
                                            : sf::Color(130, 50, 170));
  m_shape.setPosition({body.position.x, body.position.y});
}

void Enemy::update(float dt, const TileMap &map, const Vector2D &playerPos,
                   std::vector<Projectile> &shots) {
  if (m_kind == Kind::Patrol) {
    const float aheadX = body.position.x + m_dir * (HALF + 2.f);
    const bool wallAhead = solidAt(map, aheadX, body.position.y);
    const bool noFloor = !solidAt(map, aheadX, body.position.y + HALF + 2.f);
    if (wallAhead || noFloor)
      m_dir = -m_dir;

    body.velocity.x = m_dir * SPEED;
    body.integrate(dt);
  } else {
    m_timer += dt;
    if (m_timer >= SHOT_INTERVAL) {
      m_timer = 0.f;
      const float dir = playerPos.x < body.position.x ? -1.f : 1.f;
      Projectile shot;
      shot.position = Vector2D{body.position.x + dir * (HALF + 10.f),
                               body.position.y};
      shot.velocity = Vector2D{dir * SHOT_SPEED, 0.f};
      shots.push_back(shot);
    }
  }

  m_shape.setPosition({body.position.x, body.position.y});
}

void Enemy::draw(sf::RenderTarget &target) const { target.draw(m_shape); }
