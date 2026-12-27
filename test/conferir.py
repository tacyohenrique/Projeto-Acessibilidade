#!/usr/bin/env python3
"""Confere se o que está fora do programa continua igual ao programa."""
import json
import re
import sys
from pathlib import Path

RAIZ = Path(__file__).resolve().parent.parent
erros = []

# O circuito do simulador usa os mesmos pinos do Alerta.ino.
codigo = (RAIZ / "Alerta/Alerta.ino").read_text(encoding="utf-8")
pinos = dict(re.findall(r"(\w+) = (A?\d+)", re.search(r"const byte (.*?);", codigo).group(1)))
circuito = json.loads((RAIZ / "simulador/diagram.json").read_text(encoding="utf-8"))
fios = {frozenset(c[:2]) for c in circuito["connections"]}
ligacoes = {
    "trig": "distancia:TRIG",
    "echo": "distancia:ECHO",
    "led": "r1:2",
    "buzzer1": "ativo1:SIG",
    "buzzer2": "ativo2:SIG",
    "som": "microfone:SAIDA",
}
for nome, peca in ligacoes.items():
    if frozenset((f"uno:{pinos[nome]}", peca)) not in fios:
        erros.append(f"diagram.json: {peca} deveria estar no pino {pinos[nome]} ({nome})")

print("\n".join(erros) or "Circuito igual ao programa.")
sys.exit(bool(erros))
