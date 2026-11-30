#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <iostream>

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/VideoMode.hpp>

#include "Entity.hpp"
#include "Global.hpp"
#include "Level.hpp"

void update(float dt, Entity &player) {
  const float SPEED = 250;

  bool leftKey = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left);
  bool righKey = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);

  player.body.velocity.x = (righKey - leftKey) * SPEED;
  player.body.integrate(dt);
}

int main() {
  Level level;
  bool ok = level.load("assets/fase1.csv");
  if (!ok) {
    std::cerr << "Error loading scene\n";
    return 1;
  }

  sf::Vector2u size = level.pixelSize();

  sf::RenderWindow window(sf::VideoMode(size), "Game");
  window.setFramerateLimit(60);

  sf::View view(sf::FloatRect({0.f, 0.f}, {float(size.x), float(size.y)}));
  window.setView(view);

  sf::Clock clock;
  float acc = 0.f;
  const float DT = 1.f / 60.f;

  Entity player;
  player.id = PLAYER_ID;
  player.body.position = level.tiles().toWorld(2, 10);

  const sf::Vector2f half{player.collision.halfExtents.x,
                          player.collision.halfExtents.y};
  sf::RectangleShape playerShape(half * 2.f);
  playerShape.setOrigin(half);
  playerShape.setFillColor(sf::Color(230, 140, 40));

  // run the program as long as the window is open
  while (window.isOpen()) {
    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>())
        window.close();
    }

    acc += std::min(clock.restart().asSeconds(), 0.25f);
    while (acc >= DT) {
      update(DT, player);
      acc -= DT;
    }

    window.clear(sf::Color::White);

    level.draw(window);

    playerShape.setPosition({player.body.position.x, player.body.position.y});
    window.draw(playerShape);

    window.display();
  }
}
