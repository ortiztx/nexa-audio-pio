#include <Arduino.h>
#include "driver/i2s.h"

#include "config/pins_freenove_s3.h"  // usa tus #define I2S_BCLK/I2S_LRCK/I2S_DATA_OUT
#include "audio_tone.h"

static bool g_started = false;
static constexpr int kAmp = 2000; //Voumen del tono de prueba (con 12000) suena altisimo.

// Tono
static constexpr int kSampleRate = 16000;
static constexpr float kFreq = 440.0f;

// Buffer pequeño: 256 muestras mono (int16)
static int16_t g_buf[256];
static uint32_t g_phase = 0;

// Genera un seno aproximado (barato) con tabla simple
static int16_t fastSine(uint32_t phase) {
  // phase: 0..2^32-1 -> mapea a 0..2pi
  // Usamos aproximación muy simple con sin() por ahora (vale para validar hardware).
  // Más adelante lo optimizamos sin floats.
  float x = (phase / 4294967296.0f) * 2.0f * PI;
  float s = sinf(x);
  return (int16_t)(s * kAmp); // volumen decidido por la constate definida arrriba
}

bool audioToneBegin() {
  if (g_started) return true;

  // Config I2S (modo clásico)
  i2s_config_t cfg = {};
  cfg.mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX);
  cfg.sample_rate = kSampleRate;
  cfg.bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT;
  cfg.channel_format = I2S_CHANNEL_FMT_ONLY_LEFT;   // mono
  cfg.communication_format = I2S_COMM_FORMAT_STAND_I2S;
  cfg.intr_alloc_flags = 0;
  cfg.dma_buf_count = 6;
  cfg.dma_buf_len = 256; // frames por buffer DMA (ok para tono)
  cfg.use_apll = false;
  cfg.tx_desc_auto_clear = true;
  cfg.fixed_mclk = 0;

  // Instala driver
  esp_err_t err = i2s_driver_install(I2S_NUM_0, &cfg, 0, nullptr);
  if (err != ESP_OK) {
    Serial.printf("audioToneBegin: i2s_driver_install failed (%d)\n", (int)err);
    return false;
  }

  // Pines
  i2s_pin_config_t pins = {};
  pins.bck_io_num = I2S_BCLK;
  pins.ws_io_num = I2S_LRCK;
  pins.data_out_num = I2S_DATA_OUT;
  pins.data_in_num = I2S_PIN_NO_CHANGE;

  err = i2s_set_pin(I2S_NUM_0, &pins);
  if (err != ESP_OK) {
    Serial.printf("audioToneBegin: i2s_set_pin failed (%d)\n", (int)err);
    i2s_driver_uninstall(I2S_NUM_0);
    return false;
  }

  // Limpia cola
  i2s_zero_dma_buffer(I2S_NUM_0);

  g_phase = 0;
  g_started = true;
  Serial.println("audioToneBegin: I2S TX started");
  return true;
}

void audioToneEnd() {
  if (!g_started) return;
  i2s_zero_dma_buffer(I2S_NUM_0);
  i2s_driver_uninstall(I2S_NUM_0);
  g_started = false;
  Serial.println("audioToneEnd: I2S TX stopped");
}

void audioToneTick() {
  if (!g_started) return;

  // Genera buffer de muestras
  const uint32_t phaseInc = (uint32_t)((kFreq / kSampleRate) * 4294967296.0f);
  for (size_t i = 0; i < (sizeof(g_buf) / sizeof(g_buf[0])); i++) {
    g_buf[i] = fastSine(g_phase);
    g_phase += phaseInc;
  }

  // Escribe a I2S
  size_t bytesWritten = 0;
  esp_err_t err = i2s_write(I2S_NUM_0, (const void*)g_buf, sizeof(g_buf), &bytesWritten, 0);
  if (err != ESP_OK) {
    // No spamees mucho; esto es solo para depurar
    // Serial.printf("audioToneTick: i2s_write err=%d\n", (int)err);
  }
}
