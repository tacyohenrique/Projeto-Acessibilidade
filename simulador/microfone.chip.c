// Microfone de mentira para o Wokwi. O botão giratório é o volume do ambiente:
// a saída fica parada em 2,5 V e sobe e desce mais quanto mais alto o volume.
#include "wokwi-api.h"
#include <stdbool.h>
#include <stdlib.h>

typedef struct {
  pin_t volume, saida;
  bool alto;
} chip_state_t;

static void onda(void *dados) {
  chip_state_t *chip = dados;
  // No máximo 1 V de ponta a ponta, uns 200 na leitura do Arduino.
  const float tamanho = pin_adc_read(chip->volume) / 5.0f;
  chip->alto = !chip->alto;
  pin_dac_write(chip->saida, 2.5f + (chip->alto ? tamanho : -tamanho) / 2.0f);
}

void chip_init(void) {
  chip_state_t *chip = malloc(sizeof(chip_state_t));
  chip->volume = pin_init("VOLUME", ANALOG);
  chip->saida = pin_init("SAIDA", ANALOG);
  chip->alto = false;
  const timer_config_t config = {.callback = onda, .user_data = chip};
  timer_start(timer_init(&config), 1000, true);
}
