#include "Renderer.hpp"
#include "Common.hpp"
#include "Vertex.hpp"

#include <spdlog/spdlog.h>

#if __cplusplus >= 201703L
#if defined(__has_include)
#if __has_include(<filesystem>)
#define HAS_FILESYSTEM 1
#include <filesystem>
namespace fs = std::filesystem;
#else
#include <string>
#endif
#endif
#endif

static NS::String *getResourcePath(const char *filename) {
  const NS::Bundle *mainBundle = NS::Bundle::mainBundle();
  if (!mainBundle) {
    return nullptr;
  }

  const NS::String *resourceDir = mainBundle->resourcePath();
  if (!resourceDir) {
    return nullptr;
  }

#if defined(HAS_FILESYSTEM)
  fs::path path(resourceDir->utf8String());
  path /= filename;
  return NS::String::string(path.c_str(), NS::UTF8StringEncoding);
#else
  std::string fullPath = resourceDir->utf8String();
  fullPath += '/';
  fullPath += filename;
  return NS::String::string(fullPath.c_str(), NS::UTF8StringEncoding);
#endif
}

using namespace Engine;

// 三角形顶点数据
static constexpr Vertex vertices[] = {
    // 位置          // 颜色 (RGBA)
    {{0.0f, 0.5f}, {1.0f, 0.0f, 0.0f, 1.0f}},   // 顶部 - 红色
    {{-0.5f, -0.5f}, {0.0f, 1.0f, 0.0f, 1.0f}}, // 左下 - 绿色
    {{0.5f, -0.5f}, {0.0f, 0.0f, 1.0f, 1.0f}},  // 右下 - 蓝色
};

Renderer::Renderer(GLFWwindow *window) : m_window(window) {}

Renderer::~Renderer() {
  if (m_metalLayer) {
    m_metalLayer->release();
  }
}

void Renderer::init() {
  m_device = NS::TransferPtr(MTL::CreateSystemDefaultDevice());
  if (!m_device) {
    spdlog::error("Failed to create Metal device");
    return;
  }

  m_commandQueue = NS::TransferPtr(m_device->newCommandQueue());

  createSwapChain();
  loadShaders();
  createPipeline();
  createBuffers();
}

void Renderer::createSwapChain() {
  id nsWindow = glfwGetCocoaWindow(m_window);
  m_metalLayer = CA::MetalLayer::layer();
  m_metalLayer->setDevice(m_device.get());
  m_metalLayer->setPixelFormat(MTL::PixelFormatBGRA8Unorm);
  m_metalLayer->setFramebufferOnly(true);

  i32 width = 0;
  i32 height = 0;
  glfwGetFramebufferSize(m_window, &width, &height);
  m_metalLayer->setDrawableSize(CGSizeMake(width, height));

  id contentView = reinterpret_cast<id (*)(id, SEL)>(objc_msgSend)(nsWindow, sel_getUid("contentView"));
  reinterpret_cast<void (*)(id, SEL, id)>(objc_msgSend)(contentView, sel_getUid("setLayer:"), m_metalLayer);
  reinterpret_cast<void (*)(id, SEL, BOOL)>(objc_msgSend)(contentView, sel_getUid("setWantsLayer:"), YES);
}

auto Renderer::loadShaders() -> void {
  NS::Error *error = nullptr;
  const NS::String *libraryPath = getResourcePath("default.metallib");
  if (!libraryPath) {
    spdlog::warn("Failed to find default.metallib in bundle resources, trying current directory...");
    libraryPath = NS::String::string("./default.metallib", NS::UTF8StringEncoding);
  }
  MTL::Library *library = m_device->newLibrary(libraryPath, &error);
  if (!library) {
    spdlog::error("Failed to load shader library: {}",
                  error ? error->localizedDescription()->utf8String() : "unknown error");
    return;
  }
  const NS::SharedPtr<MTL::Library> libPtr = NS::TransferPtr(library);
  const NS::SharedPtr<MTL::Function> vertexFunc =
      NS::TransferPtr(libPtr->newFunction(NS::String::string("vertexShader", NS::UTF8StringEncoding)));
  const NS::SharedPtr<MTL::Function> fragmentFunc =
      NS::TransferPtr(libPtr->newFunction(NS::String::string("fragmentShader", NS::UTF8StringEncoding)));
  if (!vertexFunc || !fragmentFunc) {
    spdlog::error("Failed to load shader functions");
    return;
  }
  m_vertexFunc = vertexFunc;
  m_fragmentFunc = fragmentFunc;
}

void Renderer::createPipeline() {
  if (!m_vertexFunc || !m_fragmentFunc) {
    spdlog::error("Shader functions not loaded");
    return;
  }

  MTL::RenderPipelineDescriptor *desc = MTL::RenderPipelineDescriptor::alloc()->init();
  desc->setVertexFunction(m_vertexFunc.get());
  desc->setFragmentFunction(m_fragmentFunc.get());
  desc->colorAttachments()->object(0)->setPixelFormat(MTL::PixelFormatBGRA8Unorm);

  MTL::VertexDescriptor *vertexDesc = MTL::VertexDescriptor::alloc()->init();

  vertexDesc->attributes()->object(0)->setFormat(MTL::VertexFormatFloat2);
  vertexDesc->attributes()->object(0)->setOffset(0);
  vertexDesc->attributes()->object(0)->setBufferIndex(0);

  vertexDesc->attributes()->object(1)->setFormat(MTL::VertexFormatFloat4);
  vertexDesc->attributes()->object(1)->setOffset(2 * sizeof(float));
  vertexDesc->attributes()->object(1)->setBufferIndex(0);

  vertexDesc->layouts()->object(0)->setStride(sizeof(Vertex));
  vertexDesc->layouts()->object(0)->setStepRate(1);
  vertexDesc->layouts()->object(0)->setStepFunction(MTL::VertexStepFunctionPerVertex);

  desc->setVertexDescriptor(vertexDesc);

  NS::Error *error = nullptr;
  m_pipelineState = NS::TransferPtr(m_device->newRenderPipelineState(desc, &error));

  if (!m_pipelineState) {
    spdlog::error("Failed to create pipeline state: {}",
                  error ? error->localizedDescription()->utf8String() : "unknown error");
  }

  desc->release();
  vertexDesc->release();
}

void Renderer::createBuffers() {
  m_vertexBuffer = NS::TransferPtr(m_device->newBuffer(vertices, sizeof(vertices), MTL::ResourceStorageModeShared));
}

void Renderer::resize(const CGFloat width, const CGFloat height) {
  if (m_metalLayer) {
    m_metalLayer->setDrawableSize(CGSizeMake(width, height));
  }
}

void Renderer::render() {
  if (!m_pipelineState || !m_vertexBuffer) {
    return;
  }

  m_currentDrawable = m_metalLayer->nextDrawable();
  if (!m_currentDrawable) {
    return;
  }

  const NS::SharedPtr<MTL::CommandBuffer> commandBuffer = NS::TransferPtr(m_commandQueue->commandBuffer());

  MTL::RenderPassDescriptor *passDesc = MTL::RenderPassDescriptor::alloc()->init();
  MTL::RenderPassColorAttachmentDescriptor *colorAttachment = passDesc->colorAttachments()->object(0);
  colorAttachment->setTexture(m_currentDrawable->texture());
  colorAttachment->setLoadAction(MTL::LoadActionClear);
  colorAttachment->setStoreAction(MTL::StoreActionStore);
  colorAttachment->setClearColor(MTL::ClearColor(0.1, 0.1, 0.1, 1.0));

  MTL::RenderCommandEncoder *encoder = commandBuffer->renderCommandEncoder(passDesc);
  encoder->setRenderPipelineState(m_pipelineState.get());
  encoder->setVertexBuffer(m_vertexBuffer.get(), 0, 0);
  encoder->drawPrimitives(MTL::PrimitiveTypeTriangle, static_cast<NS::UInteger>(0), static_cast<NS::UInteger>(3));
  encoder->endEncoding();

  passDesc->release();

  commandBuffer->presentDrawable(m_currentDrawable);
  commandBuffer->commit();
}
