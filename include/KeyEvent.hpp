#ifndef KEY_EVENT_HPP
#define KEY_EVENT_HPP

#include "Common.hpp"

namespace Engine {
enum class KeyAction { Press, Release, Repeat };

enum class KeyCode { Escape, Space, W, A, S, D, Count, Unknown };

enum KeyModifier : u32 {
  KeyModifierNone = 0,
  KeyModifierShift = 1u << 0,
  KeyModifierControl = 1u << 1,
  KeyModifierAlt = 1u << 2,
  KeyModifierSuper = 1u << 3
};

using KeyModifiers = u32;

struct KeyEvent {
  KeyCode key;
  KeyAction action;
  KeyModifiers modifiers;
};
} // namespace Engine

#endif
