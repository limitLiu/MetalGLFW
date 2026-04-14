#include "Renderer.hpp"

#include <entt/entt.hpp>
#include <spdlog/spdlog.h>

int main() {
  if (!glfwInit()) {
    spdlog::error("Failed to initialize GLFW");
    return -1;
  }

  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

  constexpr int width = 800;
  constexpr int height = 600;

  GLFWwindow *window = glfwCreateWindow(width, height, "Metal Triangle", nullptr, nullptr);

  if (!window) {
    spdlog::error("Failed to create GLFW window");
    glfwTerminate();
    return -1;
  }

  Renderer renderer(window);
  renderer.init();

  while (!glfwWindowShouldClose(window)) {
    renderer.render();
    glfwPollEvents();
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
      glfwSetWindowShouldClose(window, true);
    }
  }

  glfwDestroyWindow(window);
  glfwTerminate();

  return 0;
}
