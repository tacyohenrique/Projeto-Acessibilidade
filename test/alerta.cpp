// Roda o Alerta.ino inteiro na placa de mentira (test/Arduino.h).
#include "../Alerta/Alerta.ino"
#include "testes.h"
using namespace placa;

static void rodar(int ms) {
  const uint64_t fim = e().us + ms * 1000ULL;
  while (e().us < fim) {
    loop();
    e().us += 20;
  }
}

static void ligar() {
  const long eco = e().eco;
  const auto microfone = e().som;
  e() = Estado();
  e().eco = eco;
  e().som = microfone;
  avisos = Avisos();
  ultimaLeitura = 0;
  distancia = 0;
  ruido = 0;
  setup();
}

static void ligarCom(long eco, int som) {
  e().eco = eco;
  e().som = [som](uint64_t) { return som; };
  ligar();
}

// Quantas vezes o pino ligou nos últimos ms.
static int vezes(int pino, int ms) {
  int n = 0;
  for (const Mudanca &m : e().mudancas)
    n += m.pino == pino && m.valor == HIGH && m.us + ms * 1000ULL >= e().us;
  return n;
}
static int bipes(int ms) { return vezes(FIO_BUZZER1, ms); }
static bool noMonitor(const char *texto) {
  return e().serial.find(texto) != std::string::npos;
}

TESTE("os pinos ficam no modo certo e o monitor abre a 9600") {
  ligarCom(ECO_LONGO, 0);
  for (int p : {FIO_TRIG, FIO_BUZZER1, FIO_BUZZER2, FIO_LED}) CONFERE(e().modo[p] == OUTPUT);
  for (int p : {FIO_ECHO, FIO_SOM}) CONFERE(e().modo[p] == INPUT);
  CONFERE(e().velocidade == 9600);
}

TESTE("a distância é medida a cada 100 ms") {
  ligarCom(ECO_LONGO, 0);
  rodar(3000);
  CONFERE(e().medidas.size() >= 28);
  for (size_t i = 1; i < e().medidas.size(); i++)
    CONFERE(e().medidas[i] - e().medidas[i - 1] <= 102000);
}

TESTE("objeto a 2 cm bipa rápido") {
  ligarCom(pulsoDe(2), 0);
  rodar(2000);
  CONFERE(noMonitor("Distancia (cm): 2 "));
  CONFERE(bipes(1000) >= 9);
}

TESTE("objeto a 30 cm bipa devagar") {
  ligarCom(pulsoDe(30), 0);
  rodar(2000);
  CONFERE(noMonitor("Distancia (cm): 30 "));
  CONFERE(bipes(1000) >= 2 && bipes(1000) <= 4);
}

TESTE("objeto a 31 cm não bipa") {
  ligarCom(pulsoDe(31), 0);
  rodar(2000);
  CONFERE(noMonitor("Distancia (cm): 31 "));
  CONFERE(bipes(1000) == 0);
}

TESTE("a leitura vai até 400 cm") {
  ligarCom(pulsoDe(400), 0);
  rodar(1000);
  CONFERE(noMonitor("Distancia (cm): 400 "));
  CONFERE(bipes(1000) == 0);
}

TESTE("acima de 400 cm não vira distância") {
  ligarCom(pulsoDe(401), 0);
  rodar(1000);
  CONFERE(noMonitor("Distancia (cm): livre ") && !noMonitor("401"));
}

TESTE("objeto encostado no sensor bipa rápido") {
  ligarCom(20, 0);
  rodar(2000);
  CONFERE(noMonitor("Distancia (cm): 1 "));
  CONFERE(bipes(1000) >= 9);
}

TESTE("nada na frente aparece como livre e fica quieto") {
  ligarCom(ECO_LONGO, 0);
  rodar(2000);
  CONFERE(noMonitor("livre") && !noMonitor("sem resposta"));
  CONFERE(bipes(1000) == 0);
}

TESTE("sensor desligado aparece como sem resposta") {
  ligarCom(SEM_ECO, 0);
  rodar(1000);
  CONFERE(noMonitor("sensor sem resposta") && !noMonitor("livre"));
}

TESTE("os dois buzzers tocam juntos") {
  ligarCom(pulsoDe(20), 0);
  rodar(1000);
  CONFERE(vezes(FIO_BUZZER1, 1000) > 0);
  CONFERE(vezes(FIO_BUZZER1, 1000) == vezes(FIO_BUZZER2, 1000));
}

TESTE("som em 49 não avisa") {
  ligarCom(ECO_LONGO, 49);
  rodar(1000);
  CONFERE(bipes(800) == 0 && e().pino[FIO_LED] == LOW);
}

TESTE("som em 50 toca o alarme sem a luz") {
  ligarCom(ECO_LONGO, 50);
  rodar(1000);
  CONFERE(bipes(800) >= 7 && e().pino[FIO_LED] == LOW);
}

TESTE("som em 69 toca o alarme sem a luz") {
  ligarCom(ECO_LONGO, 69);
  rodar(1000);
  CONFERE(bipes(800) >= 7 && e().pino[FIO_LED] == LOW);
}

TESTE("som em 70 acende a luz sem o alarme") {
  ligarCom(ECO_LONGO, 70);
  rodar(1000);
  CONFERE(bipes(800) == 0 && e().pino[FIO_LED] == HIGH);
}
