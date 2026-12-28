#include <initializer_list>
#include <cassert>
#include <cstdio>
#include "../Alerta/Avisos.h"

void aproximacao(int velocidade, bool falha) {
  FiltroDistancia filtro;
  Avisos alerta;
  int primeiro = -1;
  const int contato = 300000 / velocidade;
  for (int ms = 0; ms < contato; ms += 100) {
    int cm = 300 - ms * velocidade / 1000;
    if (falha && cm <= 160 && cm > 160 - velocidade / 10) cm = 0;
    alerta.atualizar(ms, filtro.registrar(cm), 0);
    if (alerta.bipe && primeiro < 0) primeiro = ms;
  }
  assert(primeiro >= 0 && contato - primeiro >= 1000);
  printf("%d cm/s, falha=%d, antecedencia=%d ms\n", velocidade, falha, contato - primeiro);
}

void leiturasFalsas() {
  FiltroDistancia filtro;
  Avisos alerta;
  for (int i = 0; i < 200; ++i) {
    alerta.atualizar(i * 100, filtro.registrar(i % 50 == 10 ? 10 : 0), 0);
    assert(!alerta.bipe && !alerta.obstaculo);
  }
  alerta.atualizar(20000, filtro.registrar(30), 0);
  assert(!alerta.obstaculo);
  alerta.atualizar(20100, filtro.registrar(20), 0);
  assert(alerta.bipe);
  alerta.atualizar(20120, filtro.registrar(0), 0);
  assert(alerta.bipe && alerta.obstaculo);
  assert(filtro.registrar(10) == 20);
  assert(filtro.registrar(0) == 0);
}

void padroes() {
  Avisos a;
  a.atualizar(0, 161, 50);
  assert(a.alarme && a.bipe && !a.luz);
  a.atualizar(150, 0, 0);
  assert(!a.bipe);
  a.atualizar(300, 0, 0);
  assert(a.bipe);
  a.atualizar(450, 0, 0);
  assert(!a.bipe);
  a.atualizar(500, 160, 50);
  assert(!a.alarme && a.bipe && a.luz);
  a.atualizar(550, 160, 0);
  assert(!a.bipe);
  a.atualizar(700, 160, 0);
  assert(!a.luz);
  a.atualizar(850, 160, 0);
  assert(a.bipe);
  a.atualizar(1000, 160, 70);
  assert(!a.luz && a.luzRuido);
  a.atualizar(1200, 160, 0);
  assert(a.luz);
  a.atualizar(5999, 0, 0);
  assert(a.luz);
  a.atualizar(6000, 0, 0);
  assert(!a.luz);
  a.atualizar(UINT32_MAX - 100, 0, 70);
  a.atualizar(0, 0, 0);
  assert(a.luz);
  a.atualizar(4900, 0, 0);
  assert(!a.luz);
}

int main() {
  for (int velocidade : {60, 120}) {
    aproximacao(velocidade, false);
    aproximacao(velocidade, true);
  }
  leiturasFalsas();
  padroes();
  for (int cm = 3; cm <= Avisos::limiteCm; ++cm)
    assert(Avisos::periodoBipe(cm) > Avisos::periodoBipe(cm - 1));
  Avisos a;
  int pulsos = 0;
  for (int ms = 0; ms < 1000; ++ms) {
    bool anterior = a.luz;
    a.atualizar(ms, 10, 0);
    if (a.luz && !anterior) ++pulsos;
  }
  assert(pulsos == 2);

  Avisos intermitente;
  pulsos = 0;
  for (int ms = 0; ms < 1000; ms += 100) {
    intermitente.atualizar(ms, ms % 200 == 0 ? 160 : 161, 0);
    if (intermitente.luz) ++pulsos;
  }
  assert(pulsos == 2);
}
