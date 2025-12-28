//  Configuración Pines Freenove básica ------------------------

#define I2S_PORT        I2S_NUM_0

// Pines I2S compartidos
#define I2S_BCLK        12
#define I2S_LRCK        11
#define I2S_DATA_IN     10   // INMP441 SD
#define I2S_DATA_OUT    9    // MAX98357A DIN

// Pines SD_MMC Freenove (1-bit)
#define SD_CMD_PIN      38
#define SD_CLK_PIN      39
#define SD_D0_PIN       40

// Botón BOOT
#define BUTTON_PIN      0

// LED Azul Freenove
#define LED_PIN         2

// Audio
#define SAMPLE_RATE     16000
#define BITS_PER_SAMPLE I2S_BITS_PER_SAMPLE_16BIT
#define CHANNELS        1
#define MAX_RECORDING_MS 60000UL  // 60 segundos máx

// Tamaños de buffer
#define I2S_READ_SAMPLES 512      // nº de muestras 16-bit por lectura
#define PLAY_BUFFER_SIZE 1024     // bytes para reproducción desde SD