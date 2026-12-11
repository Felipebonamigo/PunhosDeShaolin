#!/usr/bin/env bash
# Confere o núcleo do jeito mais perto do compilador da Microsoft que dá para ter na nuvem:
# - cada cabeçalho e cada .cpp compila sozinho com a libc++ sem includes por tabela (o MSVC não traz por tabela o que
#   o g++ traz; faltar um #include é o erro mais comum ao passar de um para o outro);
# - conversões implícitas de double para float e de size_t para int viram erro (C4244 e C4267 no MSVC);
# - os testes rodam com essa biblioteca.
# Precisa de clang++ e da libc++ (no Ubuntu: apt-get install libc++-dev libc++abi-dev). Uso: Tools/conferir-nucleo-estrito.sh
set -euo pipefail
cd "$(dirname "$0")/.."
N=Source/PunhosDeShaolin/Nucleo
temp="$(mktemp -d)"
F=(-std=c++17 -stdlib=libc++ -D_LIBCPP_REMOVE_TRANSITIVE_INCLUDES -fno-exceptions -fno-rtti
   -Wall -Wextra -Wshadow -Wfloat-conversion -Wimplicit-int-conversion -Wshorten-64-to-32 -Werror)
erros=0
for h in "$N"/*.h; do
    echo "#include \"$(basename "$h")\"" > "$temp/so.cpp"
    clang++ "${F[@]}" -fsyntax-only -I"$N" "$temp/so.cpp" || { echo "  ^ cabeçalho que não compila sozinho: $h"; erros=$((erros + 1)); }
done
for c in "$N"/*.cpp; do
    clang++ "${F[@]}" -fsyntax-only "$c" || { echo "  ^ $c"; erros=$((erros + 1)); }
done
if [ "$erros" -gt 0 ]; then
    echo "$erros arquivo(s) com erro."
    exit 1
fi
clang++ "${F[@]}" -O1 "$N"/*.cpp Tests/Nucleo/testes.cpp -o "$temp/testes"
"$temp/testes"
echo "Núcleo estrito: cabeçalhos e arquivos compilam sozinhos, sem conversão implícita."
