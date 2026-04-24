#ifndef GAME_HPP
#define GAME_HPP

#include <GLFW/glfw3.h>
#include <entt/entt.hpp>
#include <memory>

#include "Common.hpp"
#include "Input.hpp"

namespace Engine {

constexpr i32 FPS = 60;
constexpr f64 SECS_PER_FRAME = 1.0 / FPS;

struct Game {
  Game();

  ~Game();

  auto inputEvent() -> void;

  auto initialize() -> void;

  auto destroy() -> void;

  auto update() -> void;

  auto render() -> void;

  auto setup() -> void;

  auto run() -> void;

  static i32 s_width;

  static i32 s_height;

private:
  auto onKeyEvent(const KeyEvent &event) const -> void;

  GLFWwindow *m_window{nullptr};
  std::unique_ptr<class RenderSystem> m_renderer;
  Input m_input;
  entt::dispatcher m_bus;
  f32 m_previousFrameTime;
  entt::registry m_registry;
};
} // namespace Engine

#endif
