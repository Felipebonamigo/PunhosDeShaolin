// PUNHOS DE SHAOLIN — as cenas da história e as legendas. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Cada cena do roteiro (docs/roteiro.md) é uma linha de Data/Cenas.csv, que diz em que fase e em que MOMENTO ela
// toca (comeco, chefe, transformacao, fim) e, na 4.5, de qual final ela é. As falas ficam em Data/Falas.csv, em
// ordem, com quem fala e quanto tempo a legenda fica (sem duração na tabela, o tempo de ler: TempoDeLeitura). A
// animação é do Sequencer (L_Cena_1_1...); daqui saem a ordem, as legendas e os botões:
//   - qualquer botão de qualquer monge adianta a fala (depois de um mínimo na tela, para não pular sem querer);
//   - segurar o agarrar por SegurarParaPular s pula a cena inteira (o círculo enche na tela).
#pragma once

#include "PDSRegras.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

// Andando: a conversa que corre com o grupo andando ou lutando, ao passar da Distancia (docs/caminho-vivo.md).
enum class EMomentoDaCena { Comeco, Chefe, Transformacao, Fim, Andando };
enum class EFinalDaCena { Qualquer, Disciplina, Raiva };

struct FCenaDaHistoria
{
    std::string Id;             // "1.2" (o número do roteiro)
    int Fase = 0;               // 0 = prólogo
    EMomentoDaCena Momento = EMomentoDaCena::Comeco;
    EFinalDaCena Final = EFinalDaCena::Qualquer;
    std::string Titulo;
    float Distancia = 0;        // cm do começo da fase (só em Andando)
};

struct FFala
{
    std::string Cena;
    int Ordem = 0;
    std::string Quem;           // long, shen, wu, kuro, feiticeiro, almas, narrador
    std::string Texto;
    float Duracao = 0;          // s; 0 = o tempo de ler
};

std::vector<FCenaDaHistoria> LerCenas(const std::string& Csv, std::vector<std::string>& Erros);
// As falas saem por cena e por ordem; fala de cena que não existe é erro.
std::vector<FFala> LerFalas(const std::string& Csv, const std::vector<FCenaDaHistoria>& Cenas, std::vector<std::string>& Erros);

// As cenas de um momento da fase, na ordem da tabela. `Final` escolhe a 4.5 (as de Qualquer sempre entram).
// O nome de quem fala, para a legenda (bíblia: "legenda com o nome de quem fala"). Data/QuemFala.csv: Id (o Quem de
// Falas.csv), Nome. Os ids das cenas são da história (o Kuro fala como Kuro, não como "mestreSombra").
struct FQuemFala
{
    std::string Id;
    std::string Nome;
};

std::vector<FQuemFala> LerQuemFala(const std::string& Csv, std::vector<std::string>& Erros);
// O nome do Id; sem linha na tabela, o próprio Id (melhor que legenda vazia).
std::string NomeDeQuemFala(const std::vector<FQuemFala>& Tabela, const std::string& Id);

std::vector<std::string> CenasDoMomento(const std::vector<FCenaDaHistoria>& Cenas, int Fase, EMomentoDaCena Momento,
                                        EFinalDaCena Final);

// O prólogo (Festival das Lanternas, roteiro 0.1 e 0.2) está na tabela como fase 0, mas a fase 0 do jogo é a Sala de
// Treino. Ele abre o Novo jogo: as cenas da fase 0 (começo e fim) tocam antes das do começo da fase 1, e o treino
// dos controles básicos é a primeira onda do Pátio, com as dicas. Na Sala de Treino não toca cena nenhuma.
constexpr int FaseDoPrologo = 0;
std::vector<std::string> CenasParaTocar(const std::vector<FCenaDaHistoria>& Cenas, int Fase, EMomentoDaCena Momento,
                                        EFinalDaCena Final, bool ComPrologo);

// A conversa deste ponto do caminho (a última por que se passou), ou vazio se já foi ouvida ou se não há nenhuma.
std::string ConversaDaqui(const std::vector<FCenaDaHistoria>& Cenas, int Fase, float Avanco, const std::vector<std::string>& Ouvidas);

constexpr float LeituraMinima = 2.0f;       // s
constexpr float LeituraPorLetra = 0.055f;   // s por letra, além de LeituraBase
constexpr float LeituraBase = 0.9f;
constexpr float MinimoAntesDeAdiantar = 0.4f;
constexpr float SegurarParaPular = 1.0f;

float TempoDeLeitura(const std::string& Texto);    // conta letras, não bytes (acentos têm 2 bytes em UTF-8)
float DuracaoDaFala(const FFala& Fala);

// ── A cena rodando ───────────────────────────────────────────────────────────────────────
struct FTocadorDeCena
{
    std::string Cena;
    std::vector<FFala> Falas;   // só as desta cena, em ordem
    int Atual = -1;             // -1 antes da primeira
    float Tempo = 0;            // s na fala atual
    float Segurando = 0;        // s com alguém segurando o pular
    bool Acabou = false;
    bool Pulou = false;
};

enum class EEventoDaHistoria { Fala, Fim };

struct FEventoDaHistoria
{
    EEventoDaHistoria Tipo = EEventoDaHistoria::Fim;
    int Fala = -1;              // índice em Tocador.Falas
};

FTocadorDeCena ComecarCenaDaHistoria(const std::vector<FFala>& Todas, const std::string& Cena);
// Um quadro: a primeira fala sai no primeiro quadro; cada fala dura o dela; segurar o pular enche e, cheio, acaba.
std::vector<FEventoDaHistoria> AvancarCenaDaHistoria(FTocadorDeCena& Tocador, float Dt, bool AlguemSegurandoPular);
// Um botão: adianta a fala atual (se ela já está na tela há MinimoAntesDeAdiantar). Devolve true se adiantou.
bool AdiantarFala(FTocadorDeCena& Tocador);
float FracaoDoPular(const FTocadorDeCena& Tocador);

} // namespace Regras
} // namespace PDS
