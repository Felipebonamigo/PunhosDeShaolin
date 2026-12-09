// PUNHOS DE SHAOLIN — a pausa com até 4 jogadores na mesma tela. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Qualquer monge na luta pausa com Start (Esc no teclado). Quem pausou é o DONO da pausa: só ele anda pelo menu,
// confirma e volta; os outros esperam (o Start deles não faz nada). Um controle que se desconecta no meio da luta
// também pausa, com o dono sendo quem caiu, para ninguém morrer sem controle. Recomeçar a fase e voltar ao menu
// perguntam "Tem certeza?" com o Não marcado, porque perder a fase por um toque sem querer não tem graça.
#pragma once

#include <vector>

namespace PDS
{
namespace Regras
{

enum class EItemDaPausa { Continuar, Opcoes, ModoFoto, RecomecarFase, VoltarAoMenu, ModoAprendiz };

// AlternarAprendiz liga ou desliga o Modo Aprendiz do DONO da pausa e a pausa continua aberta.
enum class EAcaoDaPausa { Nada, Continuar, AbrirOpcoes, AbrirModoFoto, RecomecarFase, VoltarAoMenu, AlternarAprendiz };

struct FPausa
{
    bool Pausado = false;
    int Dono = -1;              // 0 a 3
    int Selecionado = 0;        // índice em ItensDaPausa
    bool Confirmando = false;   // a pergunta "Tem certeza?" aberta
    bool SimMarcado = false;    // na pergunta: começa no Não
};

const std::vector<EItemDaPausa>& ItensDaPausa();
EItemDaPausa ItemSelecionado(const FPausa& Pausa);

// Start de um jogador na luta. Sem pausa: pausa e ele vira o dono (devolve Nada). Pausado: do dono, é o mesmo que
// Continuar; de outro, nada.
EAcaoDaPausa ApertarPausa(FPausa& Pausa, int Jogador);
// O controle do jogador caiu: pausa com ele de dono (se já estava pausado, a pausa passa a ser dele).
void PausarPorControle(FPausa& Pausa, int Jogador);
// A janela do jogo perdeu o foco (alt-tab) ou o console suspendeu o jogo: pausa com o jogador 1 de dono, como no
// protótipo, ou com quem a ponte disser (no console, o primeiro que ainda tem monge na luta: o jogador 1 pode ter
// saído, e só o dono despausa). Já pausado, nada muda.
void PausarPorFoco(FPausa& Pausa, int Dono = 0);
// Cima e baixo (Passo -1 ou +1) no menu; na pergunta, qualquer passo troca entre Sim e Não.
void MoverNaPausa(FPausa& Pausa, int Jogador, int Passo);
// Confirmar: Continuar, Opções e Modo foto (Nucleo/PDSModoFoto.h, com o jogo ainda pausado) saem na hora; Modo
// Aprendiz liga ou desliga o do dono e a pausa segue aberta; Recomeçar e Menu abrem a pergunta, e só saem com o Sim.
EAcaoDaPausa ConfirmarNaPausa(FPausa& Pausa, int Jogador);
// Voltar: fecha a pergunta, ou continua o jogo.
EAcaoDaPausa VoltarNaPausa(FPausa& Pausa, int Jogador);
// A ponte executou a ação (ou fechou as opções): a pausa termina se a ação tira dela.
void Despausar(FPausa& Pausa);

} // namespace Regras
} // namespace PDS
