#pragma once
#include <Arduino.h>
#include "../core/state.h"

class StatusLed {
public:
  explicit StatusLed(uint8_t pin) : _pin(pin) {}

  void begin() {
    pinMode(_pin, OUTPUT);
    digitalWrite(_pin, LOW);
  }

  void setState(DeviceState s) {
    if (s == _state) return;
    _state = s;
    _lastToggleMs = millis();
    _ledLevel = false;
    // aplica estado inmediatamente (sin esperar al tick)
    applyImmediate();
  }

  void tick() {
    const uint32_t now = millis();

    switch (_state) {
      case DeviceState::IDLE:
        // apagado fijo
        digitalWrite(_pin, LOW);
        break;

      case DeviceState::PLAYING:
        // encendido fijo
        digitalWrite(_pin, HIGH);
        break;

      case DeviceState::RECORDING:
        // parpadeo rápido no bloqueante
        if (now - _lastToggleMs >= 150) {
          _lastToggleMs = now;
          _ledLevel = !_ledLevel;
          digitalWrite(_pin, _ledLevel ? HIGH : LOW);
        }
        break;

      case DeviceState::ERROR:
      default:
        // patrón simple de error: parpadeo medio
        if (now - _lastToggleMs >= 300) {
          _lastToggleMs = now;
          _ledLevel = !_ledLevel;
          digitalWrite(_pin, _ledLevel ? HIGH : LOW);
        }
        break;
    }
  }

private:
  void applyImmediate() {
    if (_state == DeviceState::IDLE) digitalWrite(_pin, LOW);
    else if (_state == DeviceState::PLAYING) digitalWrite(_pin, HIGH);
    else if (_state == DeviceState::RECORDING) digitalWrite(_pin, LOW);
    else digitalWrite(_pin, LOW);
  }

  uint8_t _pin;
  DeviceState _state = DeviceState::IDLE;
  uint32_t _lastToggleMs = 0;
  bool _ledLevel = false;
};
