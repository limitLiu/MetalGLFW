#ifndef RENDERER_SYSTEM_HPP
#define RENDERER_SYSTEM_HPP

#include <Metal/Metal.hpp>
#include <QuartzCore/QuartzCore.hpp>
#include <entt/entt.hpp>
#include "RenderComponents.hpp"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_COCOA
#include <GLFW/glfw3native.h>

#include <unordered_map>

namespace Engine {
struct RenderSystem {
  explicit RenderSystem(GLFWwindow *window);
  ~RenderSystem();

  void init();
  void render(const entt::registry &registry);
  void resize(const CGFloat width, const CGFloat height);

private:
  auto loadShaders() -> void;

  auto createPipeline() -> void;

  auto createSwapChain() -> void;

  auto getVertexBuffer(entt::entity entity, const MeshComponent &mesh) -> MTL::Buffer *;

  GLFWwindow *m_window;

  NS::SharedPtr<MTL::Device> m_device;
  NS::SharedPtr<MTL::CommandQueue> m_commandQueue;
  NS::SharedPtr<MTL::RenderPipelineState> m_pipelineState;
  NS::SharedPtr<MTL::Function> m_vertexFunc;
  NS::SharedPtr<MTL::Function> m_fragmentFunc;
  CA::MetalLayer *m_metalLayer{nullptr};
  CA::MetalDrawable *m_currentDrawable{nullptr};
  std::unordered_map<entt::id_type, NS::SharedPtr<MTL::Buffer>> m_meshBuffers;
};
} // namespace Engine

#endif
