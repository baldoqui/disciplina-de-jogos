#include <iostream>

#include "Game.hpp"

int main() {
  Game game;

  if (!game.init()) {
    std::cerr << "Error loading scene\n";
    return 1;
  }

  game.run();
  return 0;
}
