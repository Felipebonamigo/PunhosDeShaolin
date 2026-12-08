// PUNHOS DE SHAOLIN — o que fica guardado e a escolha antes da luta. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Porta de web/js/progresso.js e da tela de seleção de web/js/principal.js. O progresso é texto "chave=valor", uma
// linha por item: legível, fácil de comparar e tolerante. Tudo passa por LerProgresso: um arquivo velho, truncado ou
// editado à mão nunca derruba o jogo; o que faltar vira padrão e o que sobrar é ignorado.
#pragma once

#include "PDSFase.h"
#include "PDSRegras.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

// ── Progresso ────────────────────────────────────────────────────────────────────────────
constexpr int VersaoDoProgresso = 1;
constexpr int UltimaFase = 4;

enum class ENivelDeDificuldade { Facil, Normal, Dificil };
enum class EQualidade { Alta, Media };

struct FOpcoes
{
    float Musica = 0.7f;        // 0 a 1
    float Efeitos = 0.8f;       // 0 a 1
    bool Tremor = true;         // tremor de câmera (há quem passe mal)
    bool TelaCheia = true;
    EQualidade Qualidade = EQualidade::Alta;
    bool Sangue = true;         // padrão do Felipe: sangue com opção de desligar
};

struct FEstatisticas
{
    long long Inimigos = 0;
    long long Finalizacoes = 0;
    long long MaiorCombo = 0;
    long long Itens = 0;
    long long Mortes = 0;
    long long TempoJogado = 0;  // s
    long long FasesConcluidas = 0;
    long long Vitorias = 0;
    long long Partidas = 0;
};

struct FProgresso
{
    int Versao = VersaoDoProgresso;
    int FaseAlcancada = 1;      // 1 a UltimaFase: onde "Continuar" começa
    long long Recorde = 0;
    ENivelDeDificuldade Dificuldade = ENivelDeDificuldade::Normal;
    FOpcoes Opcoes;
    FEstatisticas Estatisticas;
};

// Aceita QUALQUER texto e devolve um progresso válido (é também a migração de versões velhas).
FProgresso LerProgresso(const std::string& Texto);
std::string EscreverProgresso(const FProgresso& Progresso);

// Passou de fase: a próxima fica liberada para "Continuar" (nunca volta para trás).
void RegistrarFaseAlcancada(FProgresso& Progresso, int Fase);
// Devolve verdadeiro se é recorde novo.
bool RegistrarRecorde(FProgresso& Progresso, long long Pontos);
// Apagar guarda as opções: quem apaga quer recomeçar o jogo, não reconfigurar o som.
void ApagarProgresso(FProgresso& Progresso);

FDificuldade DificuldadeDoNivel(ENivelDeDificuldade Nivel);

// ── Menu ─────────────────────────────────────────────────────────────────────────────────
enum class EItemDoMenu { NovoJogo, Continuar, Opcoes, Sair };

// "Continuar" só aparece depois de passar da fase 1.
std::vector<EItemDoMenu> ItensDoMenu(const FProgresso& Progresso);

// ── Escolha dos monges ───────────────────────────────────────────────────────────────────
// O jogador 1 escolhe e confirma; o jogador 2 entra com o próprio botão (já no outro monge), escolhe e confirma.
// Os dois podem ser o mesmo monge. Começa quando o 1 confirmou e o 2 não entrou, ou confirmou também.
struct FEscolha
{
    std::vector<std::string> Monges = { "long", "shen" };
    int Jogador1 = 0;
    int Jogador2 = 1;
    bool Jogador1Confirmou = false;
    bool Jogador2Entrou = false;
    bool Jogador2Confirmou = false;
};

void MudarMonge(FEscolha& Escolha, int Jogador, int Passo);     // Passo +1 ou -1, dá a volta
void ConfirmarMonge(FEscolha& Escolha, int Jogador);
void EntrarJogador2(FEscolha& Escolha);
// Voltar: o 2 sai (se entrou e não confirmou), senão desfaz a confirmação; falso se não há o que desfazer (volta ao menu).
bool VoltarNaEscolha(FEscolha& Escolha);
bool EscolhaPronta(const FEscolha& Escolha);
std::vector<std::string> MongesEscolhidos(const FEscolha& Escolha);

// ── De uma fase para a outra ─────────────────────────────────────────────────────────────
// Quem passou de fase leva vidas, chi, pontos e pelo menos metade da vida.
struct FJogadorSalvo
{
    int Vidas = VidasIniciais;
    int Chi = 0;
    float Vida = 0;
    long long Pontos = 0;
};

float VidaAoEntrarNaFase(const FJogadorSalvo& Salvo, float VidaMax);

} // namespace Regras
} // namespace PDS
