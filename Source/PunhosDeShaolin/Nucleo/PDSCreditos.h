// PUNHOS DE SHAOLIN — créditos: a lista que sobe na tela depois do final e no item "Créditos" do menu. A equipe
// está em Data/Creditos.csv (escrita à mão); os recursos de terceiros em Data/CreditosDeTerceiros.csv, gerada de
// docs/licencas.csv por Tools/gerar-creditos.py (a atribuição que as licenças CC BY pedem). Regras puras, sem
// Unreal (ver PDSRegras.h).
#pragma once

#include "PDSRegras.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

struct FLinhaDosCreditos
{
    std::string Secao;      // "Direção", "Recursos de terceiros"...
    std::string Nome;
    std::string Papel;      // pode ficar vazio
};

// Seção e nome não vazios.
std::vector<FLinhaDosCreditos> LerCreditos(const std::string& Csv, std::vector<std::string>& Erros);

enum class ETipoNosCreditos { Secao, Nome };

struct FItemDosCreditos
{
    ETipoNosCreditos Tipo = ETipoNosCreditos::Nome;
    std::string Texto;
    std::string Papel;
};

// Junta as listas na ordem dada, com o título de cada seção uma vez, na ordem em que aparece (uma seção que volta
// mais adiante junta os nomes à primeira).
std::vector<FItemDosCreditos> MontarCreditos(const std::vector<std::vector<FLinhaDosCreditos>>& Listas);

// A rolagem: a altura (px) de cada tipo de item e a velocidade normal; segurar um botão acelera.
constexpr float AlturaDaSecao = 120.f;
constexpr float AlturaDoNome = 60.f;
constexpr float VelocidadeDosCreditos = 60.f;   // px/s
constexpr float AceleracaoSegurando = 4.f;

float AlturaDosCreditos(const std::vector<FItemDosCreditos>& Itens);

struct FRolagem
{
    float Subiu = 0;        // px
    bool Acabou = false;
};

// Avança a rolagem; acaba quando tudo passou da tela (Altura da tela, px). Devolve verdadeiro no quadro em que acaba.
bool AvancarCreditos(FRolagem& R, float Dt, bool Segurando, float AlturaDosItens, float AlturaDaTela);

} // namespace Regras
} // namespace PDS
