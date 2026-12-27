// Placa de mentira: deixa o Alerta.ino rodar no computador.
// O relógio só anda quando o programa faz alguma coisa, então 30 segundos
// de aparelho passam num piscar de olhos e o resultado é sempre o mesmo.
#pragma once
#include <stdint.h>
#include <functional>
#include <string>
#include <vector>

typedef uint8_t byte;
const int LOW = 0, HIGH = 1;
const int INPUT = 0, OUTPUT = 1, INPUT_PULLUP = 2;
const int A0 = 14;

namespace placa {

// Ligação de verdade dos fios. Se o programa usar outro pino, o teste quebra.
const int FIO_TRIG = 5, FIO_ECHO = 6, FIO_BUZZER1 = 9, FIO_BUZZER2 = 13;
const int FIO_LED = 11, FIO_SOM = A0;

const long SEM_ECO = -1;       // sensor desligado: o ECHO nunca sobe
const long FIO_SOLTO = -2;     // ECHO fora do pino: ninguém segura o valor
const long ECO_LONGO = 38000;  // nada na frente: o HC-SR04 segura 38 ms

struct Mudanca {
  uint64_t us;
  int pino, valor;
};

struct Estado {
  uint64_t us = 0;
  int modo[20], pino[20];
  long eco = ECO_LONGO;
  uint64_t subida = 0, descida = 0, trigEm = 0;
  bool mediu = false;
  std::function<int(uint64_t)> som = [](uint64_t) { return 0; };
  std::vector<uint64_t> medidas;
  std::vector<Mudanca> mudancas;
  std::string serial;
  long velocidade = 0;
  Estado() {
    for (int i = 0; i < 20; i++) modo[i] = -1, pino[i] = LOW;
  }
};
inline Estado &e() {
  static Estado estado;
  return estado;
}

// O sensor devolve um pulso de 1000/17 microssegundos por centímetro.
// O meio centímetro a mais põe o objeto no meio da faixa, longe da virada.
inline long pulsoDe(int cm) { return (cm * 2 + 1) * 500L / 17; }

inline int lerEcho() {
  if (e().eco == FIO_SOLTO) {
    // Com o resistor interno o pino solto fica ligado. Sem ele, lê ruído.
    if (e().modo[FIO_ECHO] == INPUT_PULLUP) return HIGH;
    return e().us * 7919 / 512 % 3 == 0;
  }
  return e().mediu && e().us >= e().subida && e().us < e().descida;
}

inline void escrever(int p, int v) {
  Estado &s = e();
  if (s.modo[p] != OUTPUT || s.pino[p] == v) return;
  s.pino[p] = v;
  s.mudancas.push_back({s.us, p, v});
  if (p != FIO_TRIG) return;
  if (v == HIGH) {
    s.trigEm = s.us;
  } else if (s.us - s.trigEm >= 10 && !lerEcho()) {
    // O HC-SR04 só mede com pelo menos 10 microssegundos de TRIG.
    s.medidas.push_back(s.us);
    s.mediu = s.eco > 0;
    s.subida = s.us + 450;
    s.descida = s.subida + s.eco;
  }
}

}  // namespace placa

inline unsigned long millis() { return uint32_t(placa::e().us / 1000); }
inline unsigned long micros() { return uint32_t(placa::e().us); }
inline void delayMicroseconds(unsigned int us) { placa::e().us += us; }
inline void delay(unsigned long ms) { placa::e().us += ms * 1000ULL; }
inline void pinMode(int p, int modo) { placa::e().modo[p] = modo; }
inline void digitalWrite(int p, int v) {
  placa::e().us += 4;
  placa::escrever(p, v ? HIGH : LOW);
}
inline int digitalRead(int p) {
  placa::e().us += 4;
  return p == placa::FIO_ECHO ? placa::lerEcho() : LOW;
}
inline int analogRead(int p) {
  placa::e().us += 112;  // tempo que o Uno leva para ler
  return p == placa::FIO_SOM ? placa::e().som(placa::e().us) : 0;
}
inline unsigned long pulseIn(int p, int valor, unsigned long limite) {
  const uint64_t inicio = placa::e().us;
  while (digitalRead(p) != valor)
    if (placa::e().us - inicio >= limite) return 0;
  const uint64_t subiu = placa::e().us;
  while (digitalRead(p) == valor)
    if (placa::e().us - inicio >= limite) return 0;
  return placa::e().us - subiu;
}

struct PortaSerial {
  void begin(long v) { placa::e().velocidade = v; }
  void print(const char *t) { placa::e().serial += t; }
  void print(long n) { placa::e().serial += std::to_string(n); }
  template <class T> void println(T v) {
    print(v);
    placa::e().serial += "\n";
  }
};
static PortaSerial Serial;
