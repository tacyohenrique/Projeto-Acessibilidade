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
  const auto barulho = e().som;
  e() = Estado();
  e().eco = eco;
  e().som = barulho;
  avisos = Avisos();
  ultimaLeitura = 0;
  distancia = 0;
  microfone = Microfone();
  setup();
}

// Som contínuo: o microfone sobe e desce a cada milissegundo em volta do repouso.
static std::function<int(uint64_t)> onda(int tamanho, int repouso = 512) {
  return [=](uint64_t us) { return repouso + (us / 1000 % 2 ? tamanho : 0); };
}

static void ligarCom(long eco, int som, int repouso = 512) {
  e().eco = eco;
  e().som = onda(0, repouso);
  ligar();
  e().som = onda(som, repouso);
}

// Quantas vezes o pino ligou nos últimos ms.
static int vezes(int pino, int ms) {
  int n = 0;
  for (const Mudanca &m : e().mudancas)
    n += m.pino == pino && m.valor == HIGH && m.us + ms * 1000ULL >= e().us;
  return n;
}
static int bipes(int ms) { return vezes(FIO_BUZZER1, ms); }
// Duração do bipe completo mais comprido dos últimos ms.
static int maiorBipe(int ms) {
  uint64_t ligou = 0, maior = 0;
  for (const Mudanca &m : e().mudancas) {
    if (m.pino != FIO_BUZZER1 || m.us + ms * 1000ULL < e().us) continue;
    if (m.valor == HIGH) ligou = m.us;
    else if (ligou && m.us - ligou > maior) maior = m.us - ligou;
  }
  return maior / 1000;
}
static bool noMonitor(const char *texto) {
  return e().serial.find(texto) != std::string::npos;
}

TESTE("os pinos ficam no modo certo e o monitor abre a 9600") {
  ligarCom(ECO_LONGO, 0);
  for (int p : {FIO_TRIG, FIO_BUZZER1, FIO_BUZZER2, FIO_LED}) CONFERE(e().modo[p] == OUTPUT);
  CONFERE(e().modo[FIO_ECHO] != OUTPUT && e().modo[FIO_SOM] == INPUT);
  CONFERE(e().velocidade == 9600);
}

TESTE("ao ligar, a luz acende e cada buzzer toca uma vez, um depois do outro") {
  ligarCom(ECO_LONGO, 0);
  CONFERE(vezes(FIO_LED, 2000) == 1);
  CONFERE(vezes(FIO_BUZZER1, 2000) == 1 && vezes(FIO_BUZZER2, 2000) == 1);
  bool um = false, dois = false;
  for (const Mudanca &m : e().mudancas) {
    if (m.pino == FIO_BUZZER1) um = m.valor;
    if (m.pino == FIO_BUZZER2) dois = m.valor;
    CONFERE(!(um && dois));
  }
  for (int p : {FIO_LED, FIO_BUZZER1, FIO_BUZZER2}) CONFERE(e().pino[p] == LOW);
  CONFERE(e().us < 1500000);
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

TESTE("objeto que chega até encostar e some continua avisando por um segundo") {
  for (long sumido : {ECO_LONGO, SEM_ECO}) {
    ligarCom(pulsoDe(20), 0);
    rodar(1000);
    e().eco = pulsoDe(3);
    rodar(1000);
    e().eco = sumido;
    rodar(900);
    CONFERE(bipes(700) >= 5);
  }
  e().eco = ECO_LONGO;
  rodar(1500);
  CONFERE(bipes(1000) == 0);
}

TESTE("objeto que se afastou para de bipar na hora") {
  ligarCom(pulsoDe(10), 0);
  rodar(1000);
  e().eco = pulsoDe(150);
  rodar(700);
  CONFERE(bipes(500) == 0);
}

TESTE("objeto parado por 30 segundos vira um lembrete espaçado") {
  ligarCom(pulsoDe(20), 0);
  rodar(3500);
  CONFERE(bipes(3000) >= 10);
  rodar(26500);
  CONFERE(bipes(24000) >= 7 && bipes(24000) <= 9);
}

TESTE("depois de parado, chegar mais perto volta ao aviso normal na hora") {
  ligarCom(pulsoDe(20), 0);
  rodar(30000);
  e().eco = pulsoDe(18);
  rodar(150);
  CONFERE(bipes(150) == 1);
  rodar(1000);
  CONFERE(bipes(1000) >= 3);
}

TESTE("chegar perto bem devagar também volta ao aviso normal") {
  ligarCom(pulsoDe(25), 0);
  rodar(10000);
  for (int cm = 24; cm >= 15; cm--) {
    e().eco = pulsoDe(cm);
    rodar(1500);
  }
  CONFERE(bipes(13000) >= 35);
}

TESTE("a leitura tremendo 1 cm ainda conta como parado") {
  ligarCom(pulsoDe(20), 0);
  for (int i = 0; i < 100; i++) {
    e().eco = pulsoDe(19 + i % 2);
    rodar(100);
  }
  CONFERE(bipes(5000) <= 2);
}

TESTE("sensor desligado aparece como sem resposta") {
  ligarCom(SEM_ECO, 0);
  rodar(1000);
  CONFERE(noMonitor("sensor sem resposta") && !noMonitor("livre"));
}

TESTE("sensor desligado toca bipes compridos, diferentes dos de obstáculo") {
  ligarCom(SEM_ECO, 0);
  rodar(9000);
  CONFERE(bipes(8000) == 4);
  CONFERE(maiorBipe(8000) >= 580 && maiorBipe(8000) <= 640);
  ligarCom(pulsoDe(20), 0);
  rodar(9000);
  CONFERE(maiorBipe(8000) <= 80);
}

TESTE("fio do ECHO solto também toca o aviso de sensor desligado") {
  ligarCom(FIO_SOLTO, 0);
  rodar(9000);
  CONFERE(noMonitor("sensor sem resposta") && !noMonitor("livre"));
  CONFERE(bipes(8000) == 4 && maiorBipe(8000) >= 580);
}

TESTE("o aviso de sensor desligado vem antes do alarme de barulho") {
  ligarCom(SEM_ECO, 60);
  rodar(9000);
  CONFERE(bipes(8000) == 4);
}

TESTE("uma falha rápida do sensor não toca o aviso de defeito") {
  ligarCom(ECO_LONGO, 0);
  rodar(1000);
  e().eco = SEM_ECO;
  rodar(300);
  e().eco = ECO_LONGO;
  rodar(2000);
  CONFERE(bipes(3000) == 0);
}

TESTE("o aviso para quando o sensor volta") {
  ligarCom(SEM_ECO, 0);
  rodar(3000);
  e().eco = ECO_LONGO;
  rodar(2000);
  CONFERE(bipes(1800) == 0 && e().pino[FIO_BUZZER1] == LOW);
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

TESTE("no silêncio fica quieto, com o microfone parado em 0 ou em 512") {
  for (int repouso : {0, 512}) {
    ligarCom(ECO_LONGO, 0, repouso);
    rodar(6000);
    CONFERE(bipes(5000) == 0 && vezes(FIO_LED, 5000) == 0);
  }
}

TESTE("conversa toca o alarme, com o microfone parado em 0 ou em 512") {
  for (int repouso : {0, 512}) {
    ligarCom(ECO_LONGO, 0, repouso);
    e().som = onda(60, repouso);
    rodar(1000);
    CONFERE(bipes(800) >= 7 && e().pino[FIO_LED] == LOW);
  }
}

TESTE("batida de 30 ms é ouvida em qualquer momento, 100 de 100") {
  int ouvidas = 0;
  for (int i = 0; i < 100; i++) {
    ligarCom(ECO_LONGO, 0);
    const uint64_t batida = e().us + 1000000 + i * 1000;
    const auto barulho = onda(200);
    e().som = [=](uint64_t us) {
      return us >= batida && us < batida + 30000 ? barulho(us) : 512;
    };
    rodar(1400);
    ouvidas += e().pino[FIO_LED] == HIGH;
  }
  CONFERE(ouvidas == 100);
}

TESTE("com barulho e obstáculo juntos, a distância continua sendo medida a cada 100 ms") {
  ligarCom(pulsoDe(20), 200);
  rodar(5000);
  for (size_t i = 1; i < e().medidas.size(); i++)
    CONFERE(e().medidas[i] - e().medidas[i - 1] <= 102000);
  CONFERE(bipes(5000) >= 10 && e().pino[FIO_LED] == HIGH);
}

TESTE("o tremor do microfone no silêncio é descontado") {
  e().eco = ECO_LONGO;
  e().som = onda(25);
  ligar();
  CONFERE(microfone.repouso == 25);
  rodar(3000);
  CONFERE(microfone.nivel == 0);
  e().som = onda(25 + 49);
  rodar(1000);
  CONFERE(bipes(800) == 0);
  e().som = onda(25 + 50);
  rodar(1000);
  CONFERE(bipes(800) >= 7);
}

TESTE("ligar no meio do barulho não deixa o aparelho surdo") {
  e().eco = ECO_LONGO;
  e().som = onda(300);
  ligar();
  rodar(1000);
  CONFERE(e().pino[FIO_LED] == HIGH);
}

// Microfone que também escuta os buzzers do próprio aparelho, com 10 ms de sobra.
static int ouvindoOsBuzzers(uint64_t us) {
  static uint64_t ultimo = 0;
  if (us < ultimo) ultimo = 0;
  if (e().pino[FIO_BUZZER1] || e().pino[FIO_BUZZER2]) ultimo = us;
  return ultimo && us - ultimo < 10000 ? onda(300)(us) : 512;
}

TESTE("o bipe do próprio aparelho não conta como barulho") {
  for (long eco : {pulsoDe(5), pulsoDe(20), SEM_ECO}) {
    e().eco = eco;
    e().som = ouvindoOsBuzzers;
    ligar();
    CONFERE(microfone.repouso == 0);
    rodar(8000);
    CONFERE(vezes(FIO_LED, 7900) == 0);
  }
}

TESTE("o alarme de barulho não se alimenta do próprio bipe") {
  ligarCom(ECO_LONGO, 60);
  rodar(500);
  e().som = ouvindoOsBuzzers;
  rodar(8000);
  CONFERE(bipes(2000) == 0 && e().pino[FIO_LED] == LOW);
}

TESTE("barulho alto ainda acende a luz durante os bipes de obstáculo") {
  ligarCom(pulsoDe(5), 0);
  rodar(1000);
  e().som = onda(200);
  rodar(500);
  CONFERE(e().pino[FIO_LED] == HIGH);
}

TESTE("trecho todo coberto pelo bipe não zera a medida do som") {
  Microfone m;
  m.abrirTrecho(0);
  for (uint32_t ms = 0; ms <= 50; ms++) m.ouvir(ms, ms % 2 ? 560 : 500, false);
  CONFERE(m.nivel == 60);
  for (uint32_t ms = 51; ms <= 101; ms++) m.ouvir(ms, 900, true);
  CONFERE(m.nivel == 60);
}
