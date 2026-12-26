// PUNHOS DE SHAOLIN — o caminho do monge: os dois finais e a experiência. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Roteiro, "Os dois finais": o final depende de como o jogador tratou os inimigos tontos ao longo do jogo. Quem
// ficou tonto e foi finalizado conta como FINALIZADO; quem ficou tonto e caiu de outro jeito (golpe comum,
// arremesso, armadilha) conta como POUPADO (nocauteado sem finalização). Quem nunca ficou tonto não conta. O placar
// fica escondido; a cena 4.5 mostra o resultado. Poupou pelo menos tanto quanto finalizou: Final da Disciplina.
// Finalizou mais: Final da Raiva.
//
// Bíblia, seção 4: pontos de experiência entre as fases compram mais vida, chi e força (os golpes novos chegam pelo
// capítulo, Data/Poderes.csv). A experiência da fase é o que o grupo fez de pontos nela, dividido por
// PontosPorExperiencia, e vai para um caixa só do grupo; as melhorias são por monge (Long e Shen), em
// Data/Melhorias.csv, e valem para todo jogador que escolher aquele monge.
#pragma once

#include "PDSRegras.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

// ── Os dois finais ───────────────────────────────────────────────────────────────────────
enum class EDestino { NaoConta, Finalizado, Poupado };
enum class EFinal { Disciplina, Raiva };

EDestino DestinoDoInimigo(bool FicouTonto, bool FoiFinalizado);

// ── Melhorias ────────────────────────────────────────────────────────────────────────────
enum class EEfeitoDaMelhoria { Vida, Chi, Furia, Forca };

struct FMelhoria
{
    std::string Id;                 // coluna Name
    std::string Nome;
    EEfeitoDaMelhoria Efeito = EEfeitoDaMelhoria::Vida;
    float PorNivel = 0;             // vida +PorNivel; chi +PorNivel por acerto; Fúria +PorNivel s; força +PorNivel (0,08 = 8%)
    int Niveis = 1;
    int Custo = 100;                // experiência do nível 1; o nível n custa n × Custo
};

std::vector<FMelhoria> LerMelhorias(const std::string& Csv, std::vector<std::string>& Erros);
const FMelhoria* AcharMelhoria(const std::vector<FMelhoria>& Todas, const std::string& Id);

// "+15 de vida": o que um nível dá, no idioma da tela.
std::string TextoDaMelhoria(const FMelhoria& Melhoria);

constexpr int PontosPorExperiencia = 10;

struct FNivelComprado
{
    std::string Monge;
    std::string Melhoria;
    int Nivel = 0;
};

constexpr int NumeroDeSantuarios = 3;       // um depois de cada fase, menos a última

// O que um jogador escolheu num santuário (a árvore: PDSHabilidades.h).
struct FHabilidadeEscolhida
{
    int Jogador = 0;                // 1 a MaximoDeJogadores
    std::string Monge;
    int Santuario = 0;              // 1 a NumeroDeSantuarios
    std::string Habilidade;
};

struct FCaminho
{
    long long Finalizados = 0;
    long long Poupados = 0;
    long long Experiencia = 0;      // o caixa do grupo, ainda não gasto
    std::vector<FNivelComprado> Niveis;
    std::vector<FHabilidadeEscolhida> Habilidades;
};

// Guarda a escolha por cima da que este jogador tinha, com este monge, neste santuário.
void GuardarHabilidade(FCaminho& Caminho, const FHabilidadeEscolhida& Escolha);

void RegistrarDestino(FCaminho& Caminho, EDestino Destino);
EFinal FinalDaHistoria(const FCaminho& Caminho);

// Pontos feitos na fase (todos os jogadores) viram experiência. Devolve quanto entrou.
long long GanharExperiencia(FCaminho& Caminho, long long PontosNaFase);

int NivelDaMelhoria(const FCaminho& Caminho, const std::string& Monge, const std::string& Melhoria);
// Custo do próximo nível; -1 se já está no máximo.
int CustoDoProximoNivel(const FMelhoria& Melhoria, int NivelAtual);
// Gasta a experiência e sobe um nível. Falso se não existe, está no máximo ou falta experiência.
bool ComprarMelhoria(FCaminho& Caminho, const std::vector<FMelhoria>& Todas, const std::string& Monge, const std::string& Id);

struct FBonusDoMonge
{
    float VidaExtra = 0;
    int ChiExtraPorAcerto = 0;
    float FuriaExtra = 0;           // s
    float MultiplicadorDeDano = 1;
};

FBonusDoMonge BonusDoMonge(const FCaminho& Caminho, const std::vector<FMelhoria>& Todas, const std::string& Monge);

// Lê e escreve as linhas do caminho no progresso ("finalizados=", "poupados=", "experiencia=",
// "melhoria.<monge>.<id>=<nível>", "habilidade.<jogador>.<monge>.<santuario>=<id>"). Falso se a chave não é do caminho.
bool LerLinhaDoCaminho(FCaminho& Caminho, const std::string& Chave, const std::string& Valor);
std::string EscreverCaminho(const FCaminho& Caminho);

} // namespace Regras
} // namespace PDS
