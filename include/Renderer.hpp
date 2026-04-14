#ifndef RENDERER_HPP
#define RENDERER_HPP

#include <Metal/Metal.hpp>
#include <QuartzCore/QuartzCore.hpp>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_COCOA
#include <GLFW/glfw3native.h>

class Renderer {
public:
  explicit Renderer(GLFWwindow *window);
  ~Renderer();

  void init();
  void render();
  void resize(const CGFloat width, const CGFloat height);

private:
  void loadShaders();
  void createPipeline();
  void createBuffers();
  void createSwapChain();

  GLFWwindow *m_window;
  CGFloat m_width = 800;
  CGFloat m_height = 600;

  NS::SharedPtr<MTL::Device> m_device;
  NS::SharedPtr<MTL::CommandQueue> m_commandQueue;
  NS::SharedPtr<MTL::RenderPipelineState> m_pipelineState;
  NS::SharedPtr<MTL::Buffer> m_vertexBuffer;
  NS::SharedPtr<MTL::Function> m_vertexFunc;
  NS::SharedPtr<MTL::Function> m_fragmentFunc;
  CA::MetalLayer *m_metalLayer = nullptr;
  CA::MetalDrawable *m_currentDrawable = nullptr;
};

#endif
