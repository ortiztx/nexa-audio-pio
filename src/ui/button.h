#pragma once
#include <Arduino.h>
#include "../core/state.h"

class Button {
public:
  explicit Button(uint8_t pin) { _pin = pin; }

  void begin() {
    pinMode(_pin, INPUT_PULLUP);
    _stableLevel = digitalRead(_pin);
    _lastRawLevel = _stableLevel;
    _lastDebounceMs = millis();
    _pressed = false;
    _pressStartMs = 0;
  }

  UiEvent tick() {
    const uint32_t now = millis();
    const bool raw = digitalRead(_pin);

    if (raw != _lastRawLevel) {
      _lastRawLevel = raw;
      _lastDebounceMs = now;
    }

    if (now - _lastDebounceMs < kDebounceMs) {
      return UiEvent::NONE;
    }

    if (raw != _stableLevel) {
      _stableLevel = raw;

      if (_stableLevel == LOW) { // pressed
        _pressStartMs = now;
        _pressed = true;
      } else { // released
        if (_pressed) {
          _pressed = false;
          const uint32_t heldMs = now - _pressStartMs;
          return (heldMs >= kLongPressMs) ? UiEvent::BTN_LONG : UiEvent::BTN_SHORT;
        }
      }
    }

    return UiEvent::NONE;
  }

private:
  static constexpr uint32_t kDebounceMs = 30;
  static constexpr uint32_t kLongPressMs = 600;

  uint8_t _pin = 0;
  bool _lastRawLevel = true;
  bool _stableLevel = true;
  uint32_t _lastDebounceMs = 0;
  bool _pressed = false;
  uint32_t _pressStartMs = 0;
};
