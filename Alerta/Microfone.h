#pragma once
#include <stdint.h>

const uint32_t TRECHO = 50;      // ms de som por medida
const int REPOUSO_MAXIMO = 30;   // ligar no meio do barulho não pode deixar o aparelho surdo

// O som faz a leitura subir e descer. O nível é a diferença entre o maior e o
// menor valor do trecho, então tanto faz se o módulo descansa em 0 ou em 512.
struct Microfone {
  int nivel = 0;
  int repouso = 0;  // quanto a leitura treme sozinha, no silêncio
  int menor = 1023;
  int maior = 0;
  uint32_t inicio = 0;
  bool aprendendo = false;

  void abrirTrecho(uint32_t agora) {
    menor = 1023;
    maior = 0;
    inicio = agora;
  }

  void aprenderRepouso(uint32_t agora) {
    aprendendo = true;
    repouso = REPOUSO_MAXIMO;
    abrirTrecho(agora);
  }

  void ouvir(uint32_t agora, int valor) {
    if (valor < menor) menor = valor;
    if (valor > maior) maior = valor;
    if (agora - inicio < TRECHO) return;

    const int tamanho = maior - menor;
    abrirTrecho(agora);
    if (aprendendo) {
      // Vale o trecho mais quieto: uma tosse ao ligar não atrapalha.
      if (tamanho < repouso) repouso = tamanho;
    } else {
      nivel = tamanho > repouso ? tamanho - repouso : 0;
    }
  }
};
