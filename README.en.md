# Proximity and noise alert

[Português](README.md) · **English**

This Arduino Uno prototype warns of nearby obstacles and noise. It does not replace a cane or guide dog. Test it on a bench before use.

## Parts and wiring

Use an Uno R3, HC-SR04, KY-038, two 5 V active buzzer modules with a high-level input and onboard driver, an LED, a 330 Ω resistor, jumper wires and a breadboard. These are reference parts. With USB disconnected, wire the circuit below. Connect USB for power after checking polarity. Do not drive bare buzzers directly from the pins. D13 also drives the onboard LED.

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

## Alerts

| Input | Sound | External LED |
| --- | --- | --- |
| Obstacle 2–160 cm | 50 ms pulses every 100–350 ms, faster when closer | 200 ms on every 500 ms |
| Noise 50–69 | Two 150 ms beeps, 150 ms apart, each second for 5 s | No change |
| Noise ≥70 | No new beep | Steady for 5 s after last high reading |
| Obstacle during noise | Obstacle takes priority | With steady light, 200 ms dark every 500 ms |

Readings every 100 ms, echo timeout 25 ms. The median of three samples treats missing echoes as out of range. A missing echo cannot prove the path is clear. Calibrate the raw sound thresholds on the actual module.

## Verification

```bash
arduino-cli core update-index
arduino-cli core install arduino:avr@1.8.8
arduino-cli compile --fqbn arduino:avr:uno Alerta
g++ -std=c++11 test/avisos.cpp -o /tmp/avisos && /tmp/avisos
```

The simulation supplies readings and timestamps to the alert logic. On the bench, monitor serial output at 9600 baud. Trigger the LED with sound and move an object to 20 cm during the alert. Confirm that readings continue and the buzzer sounds before the LED turns off. Hardware validation and calibration are still required.

[Public Trello board](https://trello.com/b/UDkC9xAK)
