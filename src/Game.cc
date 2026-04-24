#include "Game.hpp"
#include "RenderComponents.hpp"
#include "RenderSystem.hpp"
#include "Vertex.hpp"

#include <spdlog/spdlog.h>

using namespace Engine;

static auto mapGlfwKey(const i32 key) -> KeyCode {
  switch (key) {
  case GLFW_KEY_ESCAPE:
    return KeyCode::Escape;
  case GLFW_KEY_SPACE:
    return KeyCode::Space;
  case GLFW_KEY_W:
    return KeyCode::W;
  case GLFW_KEY_A:
    return KeyCode::A;
  case GLFW_KEY_S:
    return KeyCode::S;
  case GLFW_KEY_D:
    return KeyCode::D;
  default:
    return KeyCode::Unknown;
  }
}

static auto mapGlfwAction(const i32 action) -> KeyAction {
  switch (action) {
  case GLFW_PRESS:
    return KeyAction::Press;
  case GLFW_RELEASE:
    return KeyAction::Release;
  case GLFW_REPEAT:
    return KeyAction::Repeat;
  default:
    return KeyAction::Release;
  }
}

static auto mapGlfwModifiers(const i32 mods) -> KeyModifiers {
  KeyModifiers modifiers = KeyModifierNone;

  if ((mods & GLFW_MOD_SHIFT) != 0) {
    modifiers |= KeyModifierShift;
  }

  if ((mods & GLFW_MOD_CONTROL) != 0) {
    modifiers |= KeyModifierControl;
  }

  if ((mods & GLFW_MOD_ALT) != 0) {
    modifiers |= KeyModifierAlt;
  }

  if ((mods & GLFW_MOD_SUPER) != 0) {
    modifiers |= KeyModifierSuper;
  }

  return modifiers;
}

i32 Game::s_width = 960;
i32 Game::s_height = 544;

Game::Game() { spdlog::info("Game constructor called"); }

Game::~Game() {
  destroy();
  spdlog::info("Game destructor called");
}

auto Game::initialize() -> void {
  if (!glfwInit()) {
    const char *description = nullptr;
    glfwGetError(&description);
    spdlog::error("glfw Error: {}", description);
    return;
  }

  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

  m_window = glfwCreateWindow(s_width, s_height, "Metal Renderer", nullptr, nullptr);

  if (!m_window) {
    spdlog::error("Failed to create GLFW window");
    glfwTerminate();
    return;
  }

  glfwSetWindowUserPointer(m_window, this);
  m_bus.sink<KeyEvent>().connect<&Game::onKeyEvent>(*this);

  glfwSetKeyCallback(m_window,
                     [](GLFWwindow *window, const i32 key, const i32 scancode, const i32 action, const i32 mods) {
                       auto *game = static_cast<Game *>(glfwGetWindowUserPointer(window));
                       if (!game) {
                         return;
                       }
                       const KeyEvent event{mapGlfwKey(key), mapGlfwAction(action), mapGlfwModifiers(mods)};
                       game->m_input.onKeyEvent(event);
                       game->m_bus.enqueue<KeyEvent>(event);
                     });

  m_renderer = std::make_unique<RenderSystem>(m_window);
  m_renderer->init();
}

auto Game::destroy() -> void {
  glfwDestroyWindow(m_window);
  glfwTerminate();
}

auto Game::update() -> void {
  const f64 wait = SECS_PER_FRAME - glfwGetTime() + m_previousFrameTime;
  if (wait > 0.0 && wait <= SECS_PER_FRAME) {
    std::this_thread::sleep_for(std::chrono::duration<f64>(wait));
  }
  const f64 deltaTime = glfwGetTime() - m_previousFrameTime;
  m_previousFrameTime = glfwGetTime();
  m_bus.update<KeyEvent>();
}

auto Game::render() -> void { m_renderer->render(m_registry); }

auto Game::setup() -> void {
  const entt::entity triangle = m_registry.create();

  m_registry.emplace<RenderableComponent>(triangle);
  auto &[vertices] = m_registry.emplace<MeshComponent>(triangle);
  vertices = {
      Vertex{{0.0f, 0.5f}, {1.0f, 0.0f, 0.0f, 1.0f}},
      Vertex{{-0.5f, -0.5f}, {0.0f, 1.0f, 0.0f, 1.0f}},
      Vertex{{0.5f, -0.5f}, {0.0f, 0.0f, 1.0f, 1.0f}},
  };
}

auto Game::onKeyEvent(const KeyEvent &event) const -> void {
  if (event.key == KeyCode::Escape && event.action == KeyAction::Press) {
    glfwSetWindowShouldClose(m_window, GLFW_TRUE);
  }
}

auto Game::run() -> void {
  setup();
  while (!glfwWindowShouldClose(m_window)) {
    inputEvent();
    update();
    render();
  }
}

auto Game::inputEvent() -> void { glfwPollEvents(); }
