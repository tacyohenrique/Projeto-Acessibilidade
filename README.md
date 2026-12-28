# Alerta de proximidade e ruído

**Português** · [English](README.en.md)

Este protótipo com Arduino Uno avisa sobre obstáculos próximos e ruído. Não substitui bengala nem cão-guia. Teste na bancada antes de usar.

## Peças e montagem

Use um Uno R3, HC-SR04, KY-038, dois módulos de buzzer ativo de 5 V com entrada ativa em nível alto e driver integrado, um LED, um resistor de 330 Ω, jumpers e protoboard. São peças de referência. Monte com o USB desconectado e confira a polaridade antes de alimentar pelo USB. Não ligue buzzers sem driver diretamente aos pinos. D13 também aciona o LED da placa.

```text
Uno 5V  ── VCC (HC-SR04, KY-038, buzzer 1, buzzer 2)
Uno GND ── GND (HC-SR04, KY-038, buzzer 1, buzzer 2)
D5      ── TRIG (HC-SR04)
D6      ── ECHO (HC-SR04)
A0      ── AO (KY-038)
D9      ── IN (buzzer 1)
D13     ── IN (buzzer 2)
D11     ── 330 Ω ── LED (+) ── LED (−) ── GND
```

## Avisos

| Entrada | Som | LED externo |
| --- | --- | --- |
| Obstáculo de 2 a 160 cm | Bipes de 50 ms a cada 100–350 ms, mais rápidos de perto | Aceso por 200 ms a cada 500 ms |
| Ruído de 50 a 69 | Dois bipes de 150 ms com pausa de 150 ms, a cada segundo por 5 s | Sem alteração |
| Ruído ≥70 | Sem novo bipe | Aceso por 5 s após a última leitura alta |
| Obstáculo durante ruído | Obstáculo tem prioridade | Se estava aceso, apaga por 200 ms a cada 500 ms |

Leituras a cada 100 ms, com espera de até 25 ms pelo eco. A mediana de três amostras trata ausência de eco como fora da faixa. A falta de eco não garante caminho livre. Calibre os limiares analógicos no módulo real.

## Verificação

```bash
arduino-cli core update-index
arduino-cli core install arduino:avr@1.8.8
arduino-cli compile --fqbn arduino:avr:uno Alerta
g++ -std=c++11 test/avisos.cpp -o /tmp/avisos && /tmp/avisos
```

A simulação injeta leituras e tempos na lógica dos avisos. Na bancada, acompanhe o monitor serial a 9600 baud. Ative o LED com som e aproxime um objeto a 20 cm durante o aviso. Verifique se as leituras continuam e o bipe começa antes de a luz apagar. A validação física e a calibração continuam necessárias.

[Trello público](https://trello.com/b/UDkC9xAK)
