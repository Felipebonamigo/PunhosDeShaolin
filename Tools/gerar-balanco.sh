#!/usr/bin/env bash
# Gera docs/balanco.md com as regras do núcleo e as tabelas de Data/ (o relatório de balanço para o PC ajustar).
# Rodar depois de mexer em Lutadores, Golpes, Elites ou na dificuldade. Uso: Tools/gerar-balanco.sh
set -euo pipefail
cd "$(dirname "$0")/.."
saida="$(mktemp -d)/balanco"
"${CXX:-g++}" -std=c++17 -O1 -Wall -Wextra -Wshadow -Werror -fno-exceptions -fno-rtti \
    Source/PunhosDeShaolin/Nucleo/*.cpp Tools/balanco/balanco.cpp -o "$saida"
"$saida" docs/balanco.md
