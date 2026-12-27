# Como o programa funciona

O aparelho tem dois sensores. O de distância avisa quando tem algo perto, com bipes. O de som avisa quando tem barulho, com bipes ou com a luz.

O código fica em três arquivos:

- [Alerta.ino](Alerta/Alerta.ino) fala com as peças: lê os sensores e liga a luz e os buzzers.
- [Avisos.h](Alerta/Avisos.h) decide quando avisar e de que jeito.
- [Microfone.h](Alerta/Microfone.h) transforma o que o microfone lê em um nível de barulho.

## Os pinos

```cpp
const byte trig = 5, echo = 6, buzzer1 = 9, buzzer2 = 13, led = 11, som = A0;
```

São apelidos para os números das portas do Arduino. Fica mais fácil ler `led` do que lembrar que ele está na 11.

## Ao ligar

O `setup()` roda uma vez só. Ele diz quais pinos mandam sinal e quais recebem, e depois faz duas coisas:

```cpp
sinalDePartida();
medirRepouso();
```

`sinalDePartida()` acende a luz e toca um buzzer de cada vez. Se faltar um dos dois bipes ou a luz, tem peça com defeito.

`medirRepouso()` ouve o ambiente por meio segundo. Todo microfone treme um pouco no silêncio, e esse tremor é descontado depois. O melhor é ligar o aparelho num lugar quieto.

## Medir a distância

O sensor funciona como um grito num lugar com eco: ele manda um som que a gente não ouve e espera voltar. Quanto mais demora, mais longe está o objeto.

O programa pede a medida com um pulso no TRIG:

```cpp
digitalWrite(trig, HIGH);
delayMicroseconds(10);
digitalWrite(trig, LOW);
```

O sensor responde ligando o ECHO, que fica ligado pelo tempo da ida e da volta. Esse tempo vira centímetros:

```cpp
const int cm = (micros() - subiu) * 17UL / 1000UL;
```

O som anda 0,034 cm por microssegundo. Como ele vai e volta, a conta usa metade: 0,017, que é 17 dividido por 1000.

Quando não sai uma distância, o motivo importa:

```cpp
const int SEM_RESPOSTA = -1;  // o sensor não respondeu: fio solto ou defeito
const int CAMINHO_LIVRE = 0;  // o sensor respondeu e não há nada até 400 cm
```

No caminho livre o aparelho fica quieto. Se o sensor não respondeu, ninguém sabe o que tem na frente, então ele avisa.

## Por que o programa não fica parado esperando

A versão antiga usava `delay()`. Com ele, o Arduino para e não faz mais nada até o tempo acabar. A luz do barulho ficava cinco segundos acesa e, nesse tempo, o sensor de distância não era lido. Dava para bater em algo sem ouvir nenhum bipe.

Agora o programa olha o relógio, como quem cozinha com duas panelas no fogo: ninguém fica parado olhando uma só. O `millis()` diz há quantos milissegundos o Arduino está ligado, e o `loop()` pergunta toda hora se já deu o tempo de cada coisa:

```cpp
if (millis() - ultimaLeitura >= 100) {
  ultimaLeitura = millis();
  distancia = medirDistancia();
```

A distância é medida a cada 100 ms, mesmo com a luz acesa ou com o alarme tocando. O `delay()` só aparece no sinal de partida, antes de o aparelho começar a trabalhar.

## Medir o barulho

O som faz a leitura do microfone subir e descer. Olhar um ponto só pode pegar a onda bem no meio, como se não tivesse barulho. Por isso o programa ouve um trecho de 50 ms e guarda o maior e o menor valor:

```cpp
if (valor < menor) menor = valor;
if (valor > maior) maior = valor;
```

A diferença entre os dois é o tamanho do som. Dela sai o tremor medido ao ligar:

```cpp
nivel = tamanho > repouso ? tamanho - repouso : 0;
```

Essa linha é um "se" curto: se o tamanho passou do repouso, o nível é a diferença; se não passou, é zero.

Enquanto o buzzer toca, o microfone é ignorado. Sem isso, o aparelho ouviria o próprio bipe e acharia que é barulho.

## Decidir o aviso

`avisos.atualizar()` recebe a hora, a distância e o barulho, e responde se a luz e o bipe ficam ligados agora. A ordem é esta:

1. **Obstáculo perto.** Bipes curtos, mais rápidos quanto mais perto.
2. **Sensor de distância sem resposta.** Bipes compridos, um a cada dois segundos.
3. **Barulho médio.** Bipes curtos e bem rápidos por cinco segundos.

A luz é separada: acende com barulho alto e apaga cinco segundos depois do último.

### Obstáculo

```cpp
const bool vendo = cm >= 1 && cm <= 30;
```

`bool` é uma resposta de sim ou não. Aqui a pergunta é "tem algo entre 1 e 30 cm?".

A pausa entre os bipes vem de uma regra de três: 50 ms encostado, 300 ms a 30 cm.

```cpp
const uint32_t pausa = 50 + (cmPerto - 1) * 250 / 29;
```

Dois cuidados:

- **O objeto sumiu da leitura.** Encostado demais, ele pode deixar de ser visto. O aviso continua por um segundo antes de desistir.
- **O objeto está parado.** Quem senta de frente para uma mesa não precisa de bipe sem parar. Depois de quatro segundos na mesma distância, vira um bipe a cada três segundos. Se a distância mudar dois centímetros ou mais, volta ao normal na hora.

### Barulho

```cpp
if (som >= 70) {
  ultimoRuido = agora;
  luz = true;
} else if (agora - ultimoRuido >= 5000) {
  luz = false;
}
```

De 70 para cima, acende a luz e anota a hora. Quando passam cinco segundos sem outro barulho alto, apaga. De 50 a 69 é o barulho médio, que toca o alarme.

## Mudar os números

Os tempos têm nome e ficam no começo do [Avisos.h](Alerta/Avisos.h) e do [Microfone.h](Alerta/Microfone.h). Mudou algum? Roda `test/rodar.sh`: ele testa o programa no computador, sem placa, e diz o nome do que quebrou. Ele também confere se os trechos deste guia continuam iguais aos do código.
