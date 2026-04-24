#include "Game.hpp"

auto main() -> i32 {
  Engine::Game game;
  game.initialize();
  game.run();

  return 0;
}
