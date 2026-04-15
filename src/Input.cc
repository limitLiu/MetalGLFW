#include "Input.hpp"

using namespace Engine;

auto Input::onKeyEvent(const KeyEvent &event) -> void {
  if (event.key == KeyCode::Unknown || event.key == KeyCode::Count) {
    return;
  }

  const auto index = static_cast<usize>(event.key);
  m_keys[index] = event.action != KeyAction::Release;
}

auto Input::isKeyDown(const KeyCode key) const -> bool {
  if (key == KeyCode::Unknown || key == KeyCode::Count) {
    return false;
  }

  return m_keys[static_cast<usize>(key)];
}
