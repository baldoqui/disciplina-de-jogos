#include "Player.hpp"

Player::Player(const Vector2D &start) {
  id = PLAYER_ID;
  body.position = start;

  const sf::Vector2f half{collision.halfExtents.x, collision.halfExtents.y};

  // init player shape
  m_shape.setSize(half * 2.f);
  m_shape.setOrigin(half);
  m_shape.setFillColor(sf::Color(230, 140, 40));
  m_shape.setPosition({body.position.x, body.position.y});
}

bool Player::findWall(const TileMap &map, int &col, int &row) const {
  AABB box = bounds();

  int colMin, rowMin, colMax, rowMax;
  map.toIndices(box.min, colMin, rowMin);
  map.toIndices({box.max.x - EPSILON, box.max.y - EPSILON}, colMax, rowMax);

  for (row = rowMin; row <= rowMax; row++)
    for (col = colMin; col <= colMax; col++) {
      if (col < 0 || col >= map.width() || row < 0 || row >= map.height())
        continue;

      if (map.isWall(col, row))
        return true;
    }

  return false;
}

void Player::resolveY(const TileMap &map) {
  if (body.velocity.y == 0)
    return;

  int col, row;
  if (findWall(map, col, row)) {
    if (body.velocity.y > 0) {
      // Falling: land on top of the tile.
      body.position.y = row * TILE_SIZE - collision.halfExtents.y;
      m_onGround = true;
    } else {
      // Rising: hit the underside of the tile.
      body.position.y = (row + 1) * TILE_SIZE + collision.halfExtents.y;
    }
    body.velocity.y = 0;
  }
}

void Player::resolveX(const TileMap &map) {
  if (body.velocity.x == 0)
    return;

  int col, row;
  if (findWall(map, col, row)) {
    if (body.velocity.x > 0)
      body.position.x = col * TILE_SIZE - collision.halfExtents.x;
    else
      body.position.x = (col + 1) * TILE_SIZE + collision.halfExtents.x;
    body.velocity.x = 0;
  }
}

void Player::update(float dt, const TileMap &map) {
  const bool leftKey = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left);
  const bool rightKey = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);
  const bool upKey = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up);

  body.velocity.x = (rightKey - leftKey) * SPEED;
  body.acceleration.y = GRAVITY;

  if (upKey && m_onGround)
    body.velocity.y = -JUMP_SPEED;

  // Move and resolve one axis at a time: Y is tested with the old X.
  const float oldX = body.position.x;
  body.integrate(dt);
  const float newX = body.position.x;

  body.position.x = oldX;
  m_onGround = false;
  resolveY(map);

  body.position.x = newX;
  resolveX(map);

  m_shape.setPosition({body.position.x, body.position.y});
}

void Player::draw(sf::RenderTarget &target) const { target.draw(m_shape); }
