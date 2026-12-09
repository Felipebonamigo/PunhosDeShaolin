// PUNHOS DE SHAOLIN — o Caminho do Mestre (o "novo jogo +"). Regras puras, sem Unreal (ver PDSRegras.h).
//
// Depois de vencer a história uma vez, o "Novo jogo" oferece o Caminho do Mestre: a história de novo, com as
// melhorias compradas e a experiência guardada, mas com os inimigos mais duros (35% mais vida, 25% mais dano, por
// cima da dificuldade escolhida) e elites mais frequentes. O placar do final (finalizar ou poupar) começa do zero:
// o final é da nova volta. Vencer o Caminho do Mestre dá a conquista "Mestre do Templo".
#pragma once

#include "PDSProgresso.h"

namespace PDS
{
namespace Regras
{

constexpr float VidaNoMestre = 1.35f;
constexpr float DanoNoMestre = 1.25f;
constexpr float EliteAMaisNoMestre = 0.15f;    // somado à chance de cada onda (sem passar de 1)

bool CaminhoDoMestreLiberado(const FProgresso& Progresso);
FDificuldade DificuldadeNoMestre(FDificuldade Base, bool Mestre);
float ChanceDeEliteNoMestre(float Chance, bool Mestre);
// O novo jogo: com Mestre, guarda melhorias e experiência e zera só o placar do final; sem, zera o caminho todo
// (ComecarHistoria). Marca no progresso para o "Continuar" seguir na mesma volta, da fase 1 (FaseDoMestre).
void ComecarVolta(FProgresso& Progresso, bool Mestre);

} // namespace Regras
} // namespace PDS
