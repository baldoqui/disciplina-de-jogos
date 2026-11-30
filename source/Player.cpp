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

void Player::update(float dt, const TileMap & /*map*/) {
  const bool leftKey = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left);
  const bool rightKey = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);

  body.velocity.x = (rightKey - leftKey) * SPEED;
  body.integrate(dt);

  m_shape.setPosition({body.position.x, body.position.y});
}

void Player::draw(sf::RenderTarget &target) const { target.draw(m_shape); }
