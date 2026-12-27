// O buzzer do Wokwi só toca se receber uma onda. O do aparelho é ativo: basta
// ligar. Esta peça faz a onda enquanto o pino do Arduino estiver ligado.
#include "wokwi-api.h"
#include <stdbool.h>
#include <stdlib.h>

typedef struct {
  pin_t sinal, som;
  bool alto;
} chip_state_t;

static void onda(void *dados) {
  chip_state_t *chip = dados;
  chip->alto = pin_read(chip->sinal) && !chip->alto;
  pin_write(chip->som, chip->alto);
}

void chip_init(void) {
  chip_state_t *chip = malloc(sizeof(chip_state_t));
  chip->sinal = pin_init("SIG", INPUT);
  chip->som = pin_init("SOM", OUTPUT_LOW);
  chip->alto = false;
  const timer_config_t config = {.callback = onda, .user_data = chip};
  timer_start(timer_init(&config), 250, true);  // 2 kHz
}
