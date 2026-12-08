#!/usr/bin/env bash
# Compila e roda os testes das regras puras (Source/PunhosDeShaolin/Nucleo).
# Compila como a Unreal compila: sem exceções, sem RTTI, avisos viram erro.
# Roda na nuvem e no PC (Git Bash ou WSL). Uso: Tools/testar-nucleo.sh
set -euo pipefail
cd "$(dirname "$0")/.."
saida="$(mktemp -d)/testes-nucleo"
"${CXX:-g++}" -std=c++17 -O1 -Wall -Wextra -Wshadow -Werror -fno-exceptions -fno-rtti \
    Source/PunhosDeShaolin/Nucleo/PDSRegras.cpp Tests/Nucleo/testes.cpp -o "$saida"
"$saida"
