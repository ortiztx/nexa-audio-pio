#pragma once
#include <Arduino.h>

bool audioToneBegin();     // configura I2S para salida
void audioToneEnd();       // apaga I2S
void audioToneTick();      // escribe pequeñas porciones de audio (no bloqueante)
