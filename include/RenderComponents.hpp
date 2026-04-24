#ifndef RENDER_COMPONENTS_HPP
#define RENDER_COMPONENTS_HPP

#include "Vertex.hpp"

#include <vector>

namespace Engine {
struct MeshComponent {
  std::vector<Vertex> vertices;
};

struct RenderableComponent {};

} // namespace Engine

#endif
