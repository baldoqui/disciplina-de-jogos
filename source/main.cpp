#include <SFML/Graphics.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/VideoMode.hpp>

int main() {
  sf::RenderWindow window(sf::VideoMode({1290, 768}), "Game");
  window.setFramerateLimit(60);

  // run the program as long as the window is open
  while (window.isOpen()) {
    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>())
        window.close();
    }

    window.clear(sf::Color::White);

    window.display();
  }
}
