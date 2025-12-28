//MaNEJA LOS ESTADOS DE LA MÁQUINA DE ESTADOS

#pragma once
#include <Arduino.h>

enum class DeviceState : uint8_t {
  IDLE,
  RECORDING,
  PLAYING,
  ERROR
};

enum class UiEvent : uint8_t {
  NONE,
  BTN_SHORT,
  BTN_LONG
};

// Convierte estado a texto para Serial (útil para depurar)
inline const char* toString(DeviceState s) {
  switch (s) {
    case DeviceState::IDLE: return "IDLE";
    case DeviceState::RECORDING: return "RECORDING";
    case DeviceState::PLAYING: return "PLAYING";
    case DeviceState::ERROR: return "ERROR";
    default: return "UNKNOWN";
  }
}

// implementa la transición.
inline DeviceState reduce(DeviceState state, UiEvent ev) {
  switch (state) {
    case DeviceState::IDLE:
      if (ev == UiEvent::BTN_SHORT) return DeviceState::RECORDING;
      if (ev == UiEvent::BTN_LONG)  return DeviceState::PLAYING;
      break;

    case DeviceState::RECORDING:
      if (ev == UiEvent::BTN_SHORT) return DeviceState::IDLE;
      break;

    case DeviceState::PLAYING:
      if (ev == UiEvent::BTN_SHORT) return DeviceState::IDLE;
      break;

    default:
      break;
  }
  return state;
}
