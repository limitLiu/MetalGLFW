#ifndef INPUT_HPP
#define INPUT_HPP

#include <array>

#include "Common.hpp"
#include "KeyEvent.hpp"

namespace Engine {
struct Input {
  auto onKeyEvent(const KeyEvent &event) -> void;

  auto isKeyDown(KeyCode key) const -> bool;

private:
  static constexpr usize KEY_COUNT = static_cast<usize>(KeyCode::Count);

  std::array<bool, KEY_COUNT> m_keys{};
};
} // namespace Engine

#endif
