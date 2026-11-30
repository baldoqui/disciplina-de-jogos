#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/View.hpp>
#include <iostream>

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/VideoMode.hpp>

#include "Global.hpp"
#include "TileMap.hpp"

int main() {
  TileMap map;
  bool ok = map.loadCSV("assets/fase1.csv");
  if (!ok) {
    std::cerr << "Error loading scene";
    return 1;
  }

  unsigned int width, height;
  width = static_cast<unsigned int>(map.width() * TILE_SIZE);
  height = static_cast<unsigned int>(map.height() * TILE_SIZE);

  sf::RenderWindow window(sf::VideoMode({width, height}), "Game");
  window.setFramerateLimit(60);

  sf::View view(sf::FloatRect({0.f, 0.f}, {float(width), float(height)}));
  window.setView(view);

  // run the program as long as the window is open
  while (window.isOpen()) {
    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>())
        window.close();
    }

    window.clear(sf::Color::White);

    sf::RectangleShape tile({TILE_SIZE, TILE_SIZE});
    tile.setFillColor(sf ::Color(110, 75, 50));

    for (int row = 0; row < map.height(); row++)
      for (int col = 0; col < map.width(); col++)
        if (map.isWall(col, row)) {
          tile.setPosition({col * TILE_SIZE, row * TILE_SIZE});
          window.draw(tile);
        }

    window.display();
  }
}
