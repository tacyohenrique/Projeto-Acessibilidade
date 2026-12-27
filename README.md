# Alerta de proximidade e ruído

Aparelho com Arduino Uno que avisa com som e luz quando tem algo perto ou quando o ambiente está barulhento.

Para usar, abra [Alerta.ino](Alerta/Alerta.ino) na IDE do Arduino e envie para a placa. Para entender o código, leia [Como o programa funciona](explicacao.md).

## Ligação

| Componente | Pino |
|---|---|
| Ultrassom TRIG e ECHO | D5 e D6 |
| Buzzers | D9 e D13 |
| LED | D11 |
| Sensor de som, saída analógica | A0 |

Falta anotar aqui o modelo do módulo de som que foi usado. O programa aceita tanto os que ficam em 0 no silêncio quanto os que ficam perto de 512.

## O que cada aviso quer dizer

| Aviso | Significado |
|---|---|
| Luz e um bipe de cada buzzer, ao ligar | Som e luz funcionam |
| Bipes curtos, mais rápidos ao chegar perto | Obstáculo a até 30 cm |
| Um bipe curto a cada 3 segundos | O obstáculo está parado há mais de 4 segundos |
| Bipes compridos, um a cada 2 segundos | O sensor de distância não responde. Confira os fios |
| Bipes curtos e muito rápidos por 5 segundos | Barulho médio (50 a 69) |
| Luz acesa por 5 segundos | Barulho alto (70 ou mais) |

Ligue o aparelho num lugar quieto: no primeiro segundo ele mede o silêncio. Os limites de barulho dependem do módulo e precisam ser acertados na placa.

## Testar no navegador

Dá para usar o circuito no Wokwi, sem placa e sem instalar nada:

1. Abra um [projeto novo com Arduino Uno](https://wokwi.com/projects/new/arduino-uno).
2. Na seta ao lado das abas, escolha **Upload file(s)** e envie `Avisos.h` e `Microfone.h`, da pasta `Alerta`, e os quatro arquivos `.chip.json` e `.chip.c`, da pasta `simulador`.
3. Cole o conteúdo de [Alerta.ino](Alerta/Alerta.ino) em `sketch.ino` e o de [diagram.json](simulador/diagram.json) em `diagram.json`.
4. Aperte o botão verde.

O que experimentar:

- Clique no sensor de distância e arraste até menos de 30 cm. O bipe começa e acelera ao chegar perto.
- Deixe parado por 4 segundos. O bipe vira um lembrete.
- Gire o botão, que faz o papel do microfone. Perto de 30% toca o alarme. Da metade para cima acende a luz.
- Apague o fio do ECHO e ligue de novo. Tocam os bipes compridos.

## Verificação

```bash
test/rodar.sh
```

Só precisa do `g++` e do Python 3. Ele testa as regras dos avisos, roda o Alerta.ino inteiro numa placa de mentira e confere se o circuito e o guia continuam iguais ao programa. O GitHub roda o mesmo teste e também compila para o Uno:

```bash
arduino-cli core update-index
arduino-cli core install arduino:avr@1.8.8
arduino-cli compile --fqbn arduino:avr:uno Alerta
```

Na placa, ainda falta conferir com o monitor serial em 9600:

- os bipes com um objeto a 20 cm, encostado e parado;
- o aviso com o fio do ECHO solto;
- os limites de barulho com conversa e com uma batida de palma.
