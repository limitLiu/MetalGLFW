#ifndef GAME_HPP
#define GAME_HPP

#include <GLFW/glfw3.h>
#include <entt/entt.hpp>
#include <memory>

#include "Common.hpp"
#include "Input.hpp"

namespace Engine {

constexpr i32 FPS = 60;
constexpr f32 MILLION_SECS_PER_FRAME = 1000 / FPS;

struct Game {
  Game();

  ~Game();

  auto inputEvent() -> void;

  auto initialize() -> void;

  auto destroy() -> void;

  auto update() -> void;

  auto render() -> void;

  auto setup() -> void const;

  auto run() -> void;

  static i32 s_width;

  static i32 s_height;

private:
  auto onKeyEvent(const KeyEvent &event) const -> void;

  GLFWwindow *m_window{nullptr};
  std::unique_ptr<class Renderer> m_renderer;
  Input m_input;
  entt::dispatcher m_bus;
};
} // namespace Engine

#endif
