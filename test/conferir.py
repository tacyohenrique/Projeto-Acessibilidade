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

# Os trechos do guia são iguais aos do código.
def linhas(texto):
    return [l.strip() for l in texto.strip().splitlines()]


fontes = [linhas(a.read_text(encoding="utf-8")) for a in (RAIZ / "Alerta").iterdir()]
guia = (RAIZ / "explicacao.md").read_text(encoding="utf-8")
for trecho in re.findall(r"```cpp\n(.*?)```", guia, re.S):
    t = linhas(trecho)
    if not any(f[i : i + len(t)] == t for f in fontes for i in range(len(f))):
        erros.append(f"explicacao.md: este trecho não existe mais no código:\n{trecho}")

print("\n".join(erros) or "Circuito e guia iguais ao programa.")
sys.exit(bool(erros))
