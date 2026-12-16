// PUNHOS DE SHAOLIN — trocar os botões: cada perfil (controle, teclado, setas e WASD do teclado dividido) pode pôr
// soco, chute, especial, defesa, pulo, agarrar e fúria em outras teclas. Regras puras, sem Unreal (ver PDSRegras.h).
//
// As teclas são os nomes das FKey da Unreal ("Gamepad_FaceButton_Bottom", "Z", "LeftShift"). O padrão vem dos mapas
// de controle do jogo (a ponte lê e passa); o progresso só guarda o perfil que o jogador mudou. Andar, o direcional
// e a pausa não trocam: ficam onde todo mundo espera.
#pragma once

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

enum class EBotaoDoJogo { Soco, Chute, Especial, Defender, Pular, Agarrar, Furia };
constexpr int NumeroDeBotoes = 7;

enum class EPerfilDeTeclas { Controle, Teclado, Setas, Wasd };
constexpr int NumeroDePerfis = 4;

struct FTeclasDoPerfil
{
    bool Mudado = false;        // falso: vale o padrão dos mapas do jogo
    std::string Tecla[NumeroDeBotoes];
};

struct FTeclas
{
    FTeclasDoPerfil Perfis[NumeroDePerfis];
};

const char* NomeDoBotao(EBotaoDoJogo Botao);
bool LerBotao(const std::string& Nome, EBotaoDoJogo& Saida);
const char* NomeDoPerfil(EPerfilDeTeclas Perfil);
bool LerPerfil(const std::string& Nome, EPerfilDeTeclas& Saida);

bool EhTeclaDeControle(const std::string& Tecla);   // Gamepad_*
// O gatilho analógico como botão: "Gamepad_RightTriggerAxis" vira "Gamepad_RightTrigger" (o mapa do jogo pode usar o
// eixo; a troca compara pelo botão). As outras teclas voltam como estão.
std::string TeclaComoBotao(const std::string& Tecla);
// A tecla serve para o perfil: do controle no controle, do teclado nos outros, nunca uma das que não trocam (andar,
// direcional, pausa, menu do sistema) nem o mouse.
bool TeclaServeNoPerfil(EPerfilDeTeclas Perfil, const std::string& Tecla);

// A tecla que vale agora (a do jogador ou a do padrão).
const std::string& TeclaEfetiva(const FTeclas& Teclas, const FTeclas& Padroes, EPerfilDeTeclas Perfil, EBotaoDoJogo Botao);

enum class EResultadoDaTroca
{
    Trocou,
    Permutou,       // a tecla era de outro botão do perfil: ele ficou com a tecla antiga deste
    Igual,          // já era esta (o perfil fica como estava, mudado ou não)
    NaoServe,       // tecla do tipo errado ou que não troca
    DoOutroLado,    // teclado dividido: a tecla é do outro jogador (setas x WASD)
};

EResultadoDaTroca TrocarTecla(FTeclas& Teclas, const FTeclas& Padroes, EPerfilDeTeclas Perfil, EBotaoDoJogo Botao, const std::string& Tecla);
void VoltarAoPadrao(FTeclas& Teclas, EPerfilDeTeclas Perfil);

// Confirmar e voltar nos menus seguem a plataforma: na Nintendo, confirmar é o botão da direita (A) e voltar o de
// baixo (B), ao contrário do Xbox e do PlayStation. A ponte pergunta à Unreal qual é a tecla de confirmar da
// plataforma (FPlatformInput::GetGamepadAcceptKey); se for a da direita, as teclas de controle de confirmar e voltar
// dos menus trocam entre si (as dos golpes, não: o pulo fica embaixo em todo lugar).
bool ConfirmarFicaADireita(const std::string& TeclaDeConfirmarDaPlataforma);
std::string TeclaDoMenuNaPlataforma(const std::string& Tecla, bool bConfirmarADireita);

// A tela da escolha ouve cada aparelho por conta própria: no menu não há um jogador da Unreal para cada controle.
// Confirmar faz entrar quem está fora e confirma o monge de quem está dentro; Voltar desfaz; os lados trocam o monge,
// cima e baixo o traje; Aprendiz liga ou desliga o modo Aprendiz de quem ainda não confirmou.
enum class EComandoDaEscolha { Nenhum, Confirmar, Voltar, Esquerda, Direita, TrajeAcima, TrajeAbaixo, Aprendiz };

struct FTeclaNaEscolha
{
    EComandoDaEscolha Comando = EComandoDaEscolha::Nenhum;
    bool DoWasd = false;        // do lado do WASD (é do jogador 2 quando o teclado está dividido)
};

// Controle: Start e o de confirmar da plataforma confirmam, o de voltar volta, o direcional anda, o de cima é o
// Aprendiz. Teclado: Enter e espaço confirmam, Esc e Backspace voltam, as setas andam, Tab é o Aprendiz; do lado do
// WASD, J confirma, K volta, L é o Aprendiz, WASD anda.
FTeclaNaEscolha TeclaNaEscolha(const std::string& Tecla, bool bConfirmarADireita);

// As colunas da tela de trocar os botões: no PC, o controle e os três jeitos de teclado; no console, só o controle.
std::vector<EPerfilDeTeclas> PerfisNasOpcoes(bool bTemTeclado);

// No progresso: "tecla.<perfil>.<botão>=<FKey>", só dos perfis mudados.
bool LerLinhaDasTeclas(FTeclas& Teclas, const std::string& Chave, const std::string& Valor);
std::string EscreverTeclas(const FTeclas& Teclas);

} // namespace Regras
} // namespace PDS
