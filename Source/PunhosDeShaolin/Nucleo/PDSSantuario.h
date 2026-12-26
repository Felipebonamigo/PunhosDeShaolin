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

// Quem aperta "Seguir" sem ter escolhido a habilidade deste santuário é avisado uma vez, e fica; apertando de novo,
// segue sem ela. Verdadeiro quando é para avisar agora.
bool AvisarAntesDeSeguir(FTelaDeResultado& Tela, int Jogador, bool bEscolheu);

// Onde cada jogador está na coluna dele: uma linha por santuário já aberto (duas habilidades lado a lado, a mais antiga
// em cima) e, embaixo, uma por melhoria.
struct FCursorDoSantuario
{
    int Linha = 0;
    int Lado = 0;                   // 0 ou 1; só vale nas linhas de habilidade
};

// Abre na habilidade do santuário de agora.
FCursorDoSantuario ComecarCursor(int LinhasDeHabilidade);

// Um peteleco do direcional (Y para cima). Nas pontas, para. Verdadeiro se andou.
bool AndarNoSantuario(FCursorDoSantuario& Cursor, int LinhasDeHabilidade, int Melhorias, float X, float Y);

// Verdadeiro quando o santuário fecha (todos seguiram ou o tempo acabou).
bool AvancarSantuario(FTelaDeResultado& Tela, float Dt);

} // namespace Regras
} // namespace PDS
