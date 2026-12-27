// Testa só as regras dos avisos, passando a hora, a distância e o som na mão.
#include "../Alerta/Avisos.h"
#include "testes.h"

TESTE("obstáculo bipa mesmo com a luz do barulho acesa") {
  Avisos a;
  a.atualizar(0, 100, 70);
  CONFERE(a.luz && !a.bipe);
  a.atualizar(100, 20, 0);
  CONFERE(a.luz && a.bipe);
  a.atualizar(150, 20, 0);
  CONFERE(a.luz && !a.bipe);
}

TESTE("a luz apaga cinco segundos depois do último barulho") {
  Avisos a;
  a.atualizar(0, 100, 70);
  a.atualizar(4999, 0, 0);
  CONFERE(a.luz && !a.bipe);
  a.atualizar(5000, 0, 0);
  CONFERE(!a.luz);
}

TESTE("obstáculo passa na frente do alarme de barulho") {
  Avisos a;
  a.atualizar(6000, 31, 50);
  CONFERE(a.alarme && a.bipe);
  a.atualizar(6060, 30, 50);
  CONFERE(!a.alarme && a.bipe);
}

TESTE("depois do obstáculo, o aviso de defeito começa pelo bipe inteiro") {
  Avisos a;
  a.atualizar(5000, 10, 0);
  a.atualizar(5100, SEM_RESPOSTA, 0);
  a.atualizar(5999, SEM_RESPOSTA, 0);
  CONFERE(a.obstaculo);
  a.atualizar(6000, SEM_RESPOSTA, 0);
  CONFERE(!a.obstaculo && a.bipe);
  a.atualizar(6599, SEM_RESPOSTA, 0);
  CONFERE(a.bipe);
  a.atualizar(6600, SEM_RESPOSTA, 0);
  CONFERE(!a.bipe);
}

TESTE("a virada do relógio, depois de 49 dias, não apaga a luz antes da hora") {
  Avisos a;
  a.atualizar(UINT32_MAX - 100, 0, 70);
  a.atualizar(0, 0, 0);
  CONFERE(a.luz);
  a.atualizar(4900, 0, 0);
  CONFERE(!a.luz);
}
