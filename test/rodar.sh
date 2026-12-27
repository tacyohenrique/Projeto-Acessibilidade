#!/usr/bin/env bash
# Compila e roda todos os testes no computador, sem placa.
set -euo pipefail
cd "$(dirname "$0")/.."
pasta=$(mktemp -d)
trap 'rm -rf "$pasta"' EXIT
for teste in avisos alerta; do
  echo "== $teste"
  g++ -std=c++11 -Wall -Wextra -Werror -Itest "test/$teste.cpp" -o "$pasta/$teste"
  "$pasta/$teste"
done
python3 test/conferir.py
