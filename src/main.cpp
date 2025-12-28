#include <Arduino.h>

#include "config/pins_freenove_s3.h"
#include "core/state.h"
#include "ui/status_led.h"
#include "ui/button.h"

StatusLed led(LED_PIN);
Button btn(BUTTON_PIN);

static DeviceState state = DeviceState::IDLE;

#include "audio_tone.h"
static bool audioPlaying = false;

// función auxiliar para depurar eventos
static const char* evName(UiEvent ev) {
  switch (ev) {
    case UiEvent::BTN_SHORT: return "BTN_SHORT";
    case UiEvent::BTN_LONG: return "BTN_LONG";
    default: return "NONE";
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);

  Serial.println();
  Serial.println("NEXA: UI skeleton (BOOT + LED) starting...");

  led.begin();
  btn.begin();

  led.setState(state);
  Serial.printf("State: %s\n", toString(state));
}

void loop() {

  // 1) Lee botón
  UiEvent ev = btn.tick();

  // 2) Transición de estado
  if (ev != UiEvent::NONE) {
    DeviceState next = reduce(state, ev);
    if (next != state) {

      // Salida de PLAYING
      if (state == DeviceState::PLAYING && next != DeviceState::PLAYING) {
        //audioToneEnd();
        audioPlaying = false;
      }

      // Entrada a PLAYING
      if (next == DeviceState::PLAYING && state != DeviceState::PLAYING) {
        audioPlaying = false; // sin audio por ahora
      }

      /*if (next == DeviceState::PLAYING && state != DeviceState::PLAYING) {
        if (audioToneBegin()) {
          audioPlaying = true;
        } else {
          audioPlaying = false;
          next = DeviceState::ERROR;  // opcional pero útil
        }
      }*/

      state = next;

      Serial.printf("Event: %s -> State: %s\n",
              evName(ev),
              toString(state));

      led.setState(state);
    }else {
      Serial.printf("Event: %s (no state change)\n", evName(ev));
    }
  }

  // 3) Actualiza LED (no bloqueante)
  led.tick();

  if (state == DeviceState::PLAYING && audioPlaying) {
    //audioToneTick();
  }
}
