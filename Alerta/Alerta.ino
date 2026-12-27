#include <Arduino.h>
#include "Avisos.h"
#include "Microfone.h"

const byte trig = 5, echo = 6, buzzer1 = 9, buzzer2 = 13, led = 11, som = A0;
Avisos avisos;
Microfone microfone;
uint32_t ultimaLeitura = 0;
int distancia = 0;

// Um buzzer de cada vez, com a luz acesa: dá para saber se os três funcionam.
void sinalDePartida() {
  digitalWrite(led, HIGH);
  digitalWrite(buzzer1, HIGH);
  delay(150);
  digitalWrite(buzzer1, LOW);
  delay(100);
  digitalWrite(buzzer2, HIGH);
  delay(150);
  digitalWrite(buzzer2, LOW);
  digitalWrite(led, LOW);
}

// Meio segundo ouvindo o ambiente.
void medirRepouso() {
  microfone.aprenderRepouso(millis());
  const unsigned long inicio = millis();
  while (millis() - inicio < 500) microfone.ouvir(millis(), analogRead(som), false);
  microfone.aprendendo = false;
}

void setup() {
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT_PULLUP);  // com o fio solto, lê sempre ligado em vez de ruído
  pinMode(buzzer1, OUTPUT);
  pinMode(buzzer2, OUTPUT);
  pinMode(led, OUTPUT);
  pinMode(som, INPUT);
  Serial.begin(9600);
  sinalDePartida();
  medirRepouso();
}

int medirDistancia() {
  // ECHO ligado antes do pedido: a medida anterior não acabou ou o fio está em curto.
  if (digitalRead(echo) == HIGH) return SEM_RESPOSTA;
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  // O sensor levanta o ECHO logo depois do pedido. Se não levantar, não está respondendo.
  const unsigned long pedido = micros();
  while (digitalRead(echo) == LOW)
    if (micros() - pedido >= 2000) return SEM_RESPOSTA;

  // O tempo com o ECHO ligado é a ida e a volta do som. 24 ms já passam de 400 cm.
  const unsigned long subiu = micros();
  while (digitalRead(echo) == HIGH)
    if (micros() - subiu >= 24000) return CAMINHO_LIVRE;
  const int cm = (micros() - subiu) * 17UL / 1000UL;
  if (cm > 400) return CAMINHO_LIVRE;
  return cm < 1 ? 1 : cm;  // menos de 1 cm é objeto encostado
}

void loop() {
  if (millis() - ultimaLeitura >= 100) {
    ultimaLeitura = millis();
    distancia = medirDistancia();
    Serial.print("Distancia (cm): ");
    if (distancia == SEM_RESPOSTA) Serial.print("sensor sem resposta");
    else if (distancia == CAMINHO_LIVRE) Serial.print("livre");
    else Serial.print(distancia);
    Serial.print(" | Som: ");
    Serial.println(microfone.nivel);
  }
  // Uma leitura do som por volta, sem esperar: o obstáculo continua sendo medido.
  microfone.ouvir(millis(), analogRead(som), avisos.bipe);
  avisos.atualizar(millis(), distancia, microfone.nivel);
  digitalWrite(led, avisos.luz);
  digitalWrite(buzzer1, avisos.bipe);
  digitalWrite(buzzer2, avisos.bipe);
}
