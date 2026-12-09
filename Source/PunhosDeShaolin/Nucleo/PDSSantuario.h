// PUNHOS DE SHAOLIN — o santuário entre as fases da história. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Depois do resultado de uma fase da história que tem próxima, o grupo para no santuário para gastar a experiência
// nas melhorias de cada monge (Nucleo/PDSCaminho.h). Cada jogador compra para o seu monge e aperta "Seguir"; quem
// seguiu pode voltar atrás para comprar mais enquanto os outros não seguiram. A próxima fase abre quando todos os
// presentes seguem, ou depois de MaximoNoSantuario (ninguém prende o grupo para sempre). Fora da história (fase
// avulsa, arenas, treino) e depois da última fase, não há santuário.
#pragma once

#include "PDSResultado.h"

namespace PDS
{
namespace Regras
{

constexpr float MinimoNoSantuario = 1.f;        // s antes de aceitar o "Seguir" (o botão do resultado não pula)
constexpr float MaximoNoSantuario = 120.f;      // s

// Há santuário entre a fase vencida e a próxima? ProximaFase é a que a história vai abrir (0 se nenhuma).
bool TemSantuario(int FaseVencida, int ProximaFase);

FTelaDeResultado ComecarSantuario(unsigned Presentes);

// "Seguir": devolve verdadeiro se marcou agora.
bool SeguirNoSantuario(FTelaDeResultado& Tela, int Jogador);

// Voltar atrás (para comprar mais): devolve verdadeiro se desmarcou.
bool VoltarNoSantuario(FTelaDeResultado& Tela, int Jogador);

// Verdadeiro quando o santuário fecha (todos seguiram ou o tempo acabou).
bool AvancarSantuario(FTelaDeResultado& Tela, float Dt);

} // namespace Regras
} // namespace PDS
