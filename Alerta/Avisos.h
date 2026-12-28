#pragma once
#include <stdint.h>

struct FiltroDistancia {
  // Sem eco equivale a uma distância maior que qualquer leitura válida.
  int anterior = 401;
  int penultima = 401;

  int registrar(int cm) {
    const int atual = cm == 0 ? 401 : cm;
    int menor = anterior < penultima ? anterior : penultima;
    int maior = anterior > penultima ? anterior : penultima;
    const int mediana = atual < menor ? menor : (atual > maior ? maior : atual);
    penultima = anterior;
    anterior = atual;
    return mediana == 401 ? 0 : mediana;
  }
};

struct Avisos {
  static constexpr int limiteCm = 160;
  bool luz = false;
  bool bipe = false;
  bool luzRuido = false;
  bool alarme = false;
  bool obstaculo = false;
  uint32_t ultimoRuido = 0;
  uint32_t inicioBipe = 0;
  uint32_t inicioAlarme = 0;
  uint32_t inicioPulso = 0;
  bool pulso = false;
  bool intervaloAtivo = false;

  static uint32_t periodoBipe(int cm) {
    return 100UL + (cm - 2) * 250UL / (limiteCm - 2);
  }

  void atualizar(uint32_t agora, int cm, int som) {
    if (som >= 70) {
      ultimoRuido = agora;
      luzRuido = true;
    } else if (agora - ultimoRuido >= 5000) {
      luzRuido = false;
    }

    const bool perto = cm >= 2 && cm <= limiteCm;
    if (perto) {
      if (!obstaculo || agora - inicioBipe >= periodoBipe(cm)) inicioBipe = agora;
      alarme = false;
      bipe = agora - inicioBipe < 50;
    } else {
      if (alarme && agora - inicioAlarme >= 5000) alarme = false;
      if (!alarme && som >= 50 && som < 70) {
        alarme = true;
        inicioAlarme = agora;
      }
      // Dois bipes longos separados por uma pausa, uma vez por segundo.
      const uint32_t fase = (agora - inicioAlarme) % 1000;
      bipe = alarme && (fase < 150 || (fase >= 300 && fase < 450));
    }

    // Um pulso de 200 ms a cada 500 ms. Com ruído, o pulso apaga a luz.
    if (agora - inicioPulso >= 500) intervaloAtivo = false;
    if (perto && !intervaloAtivo) {
      intervaloAtivo = true;
      inicioPulso = agora;
      pulso = true;
    }
    if (!perto || agora - inicioPulso >= 200) pulso = false;
    luz = luzRuido != pulso;
    obstaculo = perto;
  }
};
