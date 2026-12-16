// PUNHOS DE SHAOLIN — comparar os ids das tabelas (Data/*.csv) sem olhar maiúsculas.
// Fora do editor (jogo empacotado), a Unreal guarda um jeito só de escrever cada FName: o do primeiro registrado. O
// id "sombra" que um Blueprint guarda num FName volta como "Sombra" se o código tem um enum, uma função ou uma
// propriedade com esse nome (e tem: Sombra, Especial, Vida, Furia...). Toda busca por um id que pode ter vindo da
// ponte compara com MesmoId, nunca com ==.
#pragma once

#include <string>

namespace PDS
{
namespace Regras
{

inline char IdEmMinuscula(char Letra)
{
    return (Letra >= 'A' && Letra <= 'Z') ? static_cast<char>(Letra - 'A' + 'a') : Letra;
}

inline bool MesmoId(const std::string& A, const std::string& B)
{
    if (A.size() != B.size()) return false;
    for (size_t i = 0; i < A.size(); ++i)
    {
        if (IdEmMinuscula(A[i]) != IdEmMinuscula(B[i])) return false;
    }
    return true;
}

} // namespace Regras
} // namespace PDS
