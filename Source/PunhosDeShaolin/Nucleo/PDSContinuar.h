// PUNHOS DE SHAOLIN — o "Continuar?" do fim de jogo. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Como nos fliperamas do gênero: quando o grupo todo cai sem vidas na história, a tela pergunta "CONTINUAR?" com uma
// contagem de 10. O Start de qualquer monge que estava na luta traz todos de volta ali mesmo, com a vida cheia e as
// vidas do começo, mas os pontos do grupo voltam a zero (o placar não premia quem comprou mais tempo). A contagem
// chegando a zero é o fim de jogo de sempre. Sobrevivência e Desafio dos Quatro não continuam: o fim é a medida
// deles.
#pragma once

namespace PDS
{
namespace Regras
{

constexpr float ContagemDoContinuar = 10.f;     // s

struct FContinuar
{
    bool Aberto = false;
    float Restante = 0;
    int Usados = 0;             // quantas vezes o grupo continuou nesta fase
};

// Só a história (e a fase avulsa) continua.
bool PodeContinuar(bool Sobrevivencia, bool DesafioDosQuatro);
void AbrirContinuar(FContinuar& Continuar);
// Anda a contagem. Verdadeiro no quadro em que chegou a zero (fecha: é o fim de jogo).
bool AvancarContinuar(FContinuar& Continuar, float Dt);
// O Start: com a contagem aberta, continua (fecha e conta). Falso se não havia o que aceitar.
bool AceitarContinuar(FContinuar& Continuar);
// O número grande da tela: 10, 9... 1 (arredondado para cima); 0 fechado.
int NumeroDoContinuar(const FContinuar& Continuar);

} // namespace Regras
} // namespace PDS
