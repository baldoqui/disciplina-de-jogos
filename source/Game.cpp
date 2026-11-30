#include "Game.hpp"

#include <algorithm>
#include <optional>

bool Game::init() {
  if (!m_level.load("assets/fase1.csv"))
    return false;

  sf::Vector2u size = m_level.pixelSize();
  m_window.create(sf::VideoMode(size), "Game");
  m_window.setFramerateLimit(60);

  sf::View view(sf::FloatRect({0.f, 0.f}, {float(size.x), float(size.y)}));
  m_window.setView(view);

  m_player = Player(m_level.tiles().toWorld(2, 10));

  return true;
}

void Game::run() {
  sf::Clock clock;
  float acc = 0.f;
  const float DT = 1.f / 60.f;

  while (m_window.isOpen()) {
    processEvents();

    // Run the simulation in fixed steps of DT seconds.
    acc += std::min(clock.restart().asSeconds(), 0.25f);
    while (acc >= DT) {
      update(DT);
      acc -= DT;
    }

    render();
  }
}

void Game::processEvents() {
  while (const std::optional event = m_window.pollEvent()) {
    if (event->is<sf::Event::Closed>())
      m_window.close();
  }
}

void Game::update(float dt) { m_player.update(dt, m_level.tiles()); }

void Game::render() {
  m_window.clear(sf::Color::White);

  m_level.draw(m_window);
  m_player.draw(m_window);

  m_window.display();
}
