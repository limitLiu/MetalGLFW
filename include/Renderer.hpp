#ifndef RENDERER_HPP
#define RENDERER_HPP

#include <Metal/Metal.hpp>
#include <QuartzCore/QuartzCore.hpp>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_COCOA
#include <GLFW/glfw3native.h>

namespace Engine {
struct Renderer {
  explicit Renderer(GLFWwindow *window);
  ~Renderer();

  void init();
  void render();
  void resize(const CGFloat width, const CGFloat height);

private:
  auto loadShaders() -> void;

  auto createPipeline() -> void;

  auto createBuffers() -> void;

  auto createSwapChain() -> void;

  GLFWwindow *m_window;

  NS::SharedPtr<MTL::Device> m_device;
  NS::SharedPtr<MTL::CommandQueue> m_commandQueue;
  NS::SharedPtr<MTL::RenderPipelineState> m_pipelineState;
  NS::SharedPtr<MTL::Buffer> m_vertexBuffer;
  NS::SharedPtr<MTL::Function> m_vertexFunc;
  NS::SharedPtr<MTL::Function> m_fragmentFunc;
  CA::MetalLayer *m_metalLayer = nullptr;
  CA::MetalDrawable *m_currentDrawable = nullptr;
};
} // namespace Engine

#endif
