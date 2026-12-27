#pragma once
#include <stdint.h>

const uint32_t TRECHO = 50;  // ms de som por medida

// O som faz a leitura subir e descer. O nível é a diferença entre o maior e o
// menor valor do trecho, então tanto faz se o módulo descansa em 0 ou em 512.
struct Microfone {
  int nivel = 0;
  int menor = 1023;
  int maior = 0;
  uint32_t inicio = 0;

  void ouvir(uint32_t agora, int valor) {
    if (valor < menor) menor = valor;
    if (valor > maior) maior = valor;
    if (agora - inicio < TRECHO) return;
    nivel = maior - menor;
    menor = 1023;
    maior = 0;
    inicio = agora;
  }
};
