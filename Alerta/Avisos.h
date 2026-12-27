#pragma once
#include <stdint.h>

// O que a leitura diz quando não é uma distância.
const int SEM_RESPOSTA = -1;  // o sensor não respondeu: fio solto ou defeito
const int CAMINHO_LIVRE = 0;  // o sensor respondeu e não há nada até 400 cm

// Tempos em milissegundos.
const uint32_t MEMORIA_PERTO = 1000;    // continua avisando se o objeto sumir da leitura
const uint32_t ESPERA_DEFEITO = 500;    // sem resposta por este tempo, é defeito
const uint32_t DEFEITO_LIGADO = 600;    // bipe comprido, para não parecer obstáculo
const uint32_t DEFEITO_PERIODO = 2000;
const uint32_t PARADO_APOS = 4000;      // sem mudar de distância, vira lembrete
const uint32_t LEMBRETE_PERIODO = 3000;
const int TREMOR_CM = 1;                // a leitura varia 1 cm sozinha

struct Avisos {
  bool luz = false;
  bool bipe = false;
  uint32_t ultimoRuido = 0;
  uint32_t inicioBipe = 0;
  uint32_t inicioAlarme = 0;
  uint32_t inicioFalha = 0;
  uint32_t inicioDefeito = 0;
  uint32_t ultimoPerto = 0;
  int cmPerto = 0;
  int cmParado = 0;
  uint32_t inicioParado = 0;
  bool alarme = false;
  bool obstaculo = false;
  bool lembrete = false;
  bool semResposta = false;
  bool defeito = false;

  void atualizar(uint32_t agora, int cm, int som) {
    if (som >= 70) {
      ultimoRuido = agora;
      luz = true;
    } else if (agora - ultimoRuido >= 5000) {
      luz = false;
    }

    if (cm == SEM_RESPOSTA && !semResposta) inicioFalha = agora;
    semResposta = cm == SEM_RESPOSTA;
    const bool semSensor = semResposta && agora - inicioFalha >= ESPERA_DEFEITO;

    // A proximidade tem prioridade mesmo durante os cinco segundos do aviso.
    const bool vendo = cm >= 1 && cm <= 30;
    if (vendo) {
      ultimoPerto = agora;
      cmPerto = cm;
    }
    // Encostado demais, o objeto pode sumir da leitura. Não é caminho livre ainda.
    const bool sumiu = obstaculo && cm <= 0 && agora - ultimoPerto < MEMORIA_PERTO;
    const bool perto = vendo || sumiu;
    if (perto) {
      const int mudou = cmPerto - cmParado;
      if (!obstaculo || mudou > TREMOR_CM || mudou < -TREMOR_CM) {
        // Chegou agora ou se mexeu: volta ao aviso normal sem esperar o lembrete.
        if (!obstaculo || lembrete) inicioBipe = agora;
        cmParado = cmPerto;
        inicioParado = agora;
      }
      lembrete = agora - inicioParado >= PARADO_APOS;
      alarme = false;
      const uint32_t pausa = 50 + (cmPerto - 1) * 250 / 29;
      const uint32_t periodo = lembrete ? LEMBRETE_PERIODO : 50 + pausa;
      if (agora - inicioBipe >= periodo) inicioBipe = agora;
      bipe = agora - inicioBipe < 50;
    } else if (semSensor) {
      // Sem o sensor ninguém sabe se o caminho está livre: vem antes do barulho.
      if (!defeito) inicioDefeito = agora;
      alarme = false;
      bipe = (agora - inicioDefeito) % DEFEITO_PERIODO < DEFEITO_LIGADO;
    } else {
      if (alarme && agora - inicioAlarme >= 5000) alarme = false;
      if (!alarme && som >= 50 && som < 70) {
        alarme = true;
        inicioAlarme = agora;
      }
      bipe = alarme && (agora - inicioAlarme) % 100 < 50;
    }
    obstaculo = perto;
    defeito = semSensor && !perto;
  }
};
