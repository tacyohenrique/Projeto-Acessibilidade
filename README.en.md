# Proximity and noise alert

[Português](README.md) · **English**

Open [Alerta.ino](Alerta/Alerta.ino) in the Arduino IDE. The reference board is the Arduino Uno. `historico-comentado.txt` documents the older version, which paused readings during alerts.

| Component | Pin |
| --- | --- |
| Ultrasonic TRIG and ECHO | D5 and D6 |
| Buzzers | D9 and D13 |
| LED | D11 |
| Sound sensor | A0 |

Readings occur every 100 ms, with up to 25 ms for the echo. Obstacles between 2 and 30 cm take priority over sound alerts. Analog values from 50 to 69 trigger intermittent beeps. At 70 or above, the LED stays on for five seconds after the last high reading. Thresholds depend on module calibration.

## Verification

```bash
arduino-cli core update-index
arduino-cli core install arduino:avr@1.8.8
arduino-cli compile --fqbn arduino:avr:uno Alerta
g++ -std=c++11 test/avisos.cpp -o /tmp/avisos && /tmp/avisos
```

The simulation supplies readings and timestamps to the alert logic. On the bench, monitor serial output at 9600 baud. Trigger the LED with sound and move an object to 20 cm during the alert. Confirm that readings continue and the buzzer sounds before the LED turns off. Hardware validation and calibration are still required.

[Public Trello board](https://trello.com/b/UDkC9xAK)
