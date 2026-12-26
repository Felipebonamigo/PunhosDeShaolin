// PUNHOS DE SHAOLIN — as finalizações de cada monge. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Cada monge tem 4 finalizações em Data/Finalizacoes.csv, escolhidas pelo comando no inimigo tonto: agarrar parado
// (a de sempre), agarrar segurando para a frente, agarrar segurando para trás, e o especial (gasta chi). Cada uma é
// um roteiro no tempo: quando cada parte sai, quando ele morre, quando a câmera fica lenta. Nomes e formas são nossos
// (regra de originalidade em CLAUDE.md).
//
// Usando o cenário (pedido do Felipe, 26/12/2026): com o tonto perto de uma armadilha que tenha linha com `Lugar`, o
// mesmo botão, parado ou para a frente, o arrasta até ela e o joga nela. Para trás e a de chi seguem as do monge.
#pragma once

#include "PDSRegras.h"
#include "PDSSangue.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

enum class EComandoDeFinalizacao { Agarrar, Frente, Tras, Especial };

struct FCorteNoRoteiro
{
    float Tempo = 0;            // s desde o começo da finalização
    EParte Parte = EParte::Nenhuma;
};

struct FFinalizacao
{
    std::string Chave;          // "<lutador>.<id>"
    std::string Lutador;
    std::string Id;
    std::string Nome;
    EComandoDeFinalizacao Comando = EComandoDeFinalizacao::Agarrar;
    ENatureza Natureza = ENatureza::Pancada;
    float Duracao = 1.4f;       // s até quem finaliza ficar livre
    float Morte = 1.0f;         // s até o alvo morrer
    std::vector<FCorteNoRoteiro> Cortes;    // em ordem de tempo
    int Chi = 0;                // custo (só a do especial)
    int Pontos = 0;             // além dos 500 + 2× o inimigo
    float LentaEm = 0;          // câmera lenta: começa em
    float LentaPor = 0;         // e dura (0 = sem)
    bool NoChefe = false;       // pode ser feita num chefe
    std::string Descricao;      // a linha da lista de golpes da pausa
    std::string Lugar;          // a armadilha (Data/Armadilhas.csv) que ela usa; vazio: não usa o cenário
    float Chega = 0;            // no lugar: s até os dois chegarem perto dele
    float Solta = 0;            // no lugar: s até ele sair da mão; cai no lugar na hora da Morte
};

// Lê Data/Finalizacoes.csv. Cortes: "0.7:bracoDireito 1.9:cabeca". Linha com erro não entra.
std::vector<FFinalizacao> LerFinalizacoes(const std::string& Csv, std::vector<std::string>& Erros);

// O comando pela mira (o analógico) em relação ao alvo: MiraParaOAlvo é o cosseno entre a mira e a direção do alvo,
// ForcaDaMira o tamanho da mira (0 a 1).
constexpr float MiraMinima = 0.3f;
constexpr float CossenoDeFrente = 0.5f;
EComandoDeFinalizacao ComandoPelaMira(float MiraParaOAlvo, float ForcaDaMira, bool Especial);

// Qual finalização sai. Frente e trás sem uma própria caem na de agarrar; num chefe, só as que podem (senão a de
// agarrar). Especial sem chi bastante (ou sem finalização de especial) devolve nulo: é o especial comum.
const FFinalizacao* EscolherFinalizacao(const std::vector<FFinalizacao>& Todas, const std::string& Lutador,
                                        EComandoDeFinalizacao Comando, int Chi, bool AlvoChefe);

// A que usa o cenário: a linha deste Lugar, do lutador ou de "todos". Nulo: vale a do monge (EscolherFinalizacao).
constexpr float AlcanceDoLugar = 330.f;     // cm do tonto até a beira da armadilha
const FFinalizacao* EscolherNoLugar(const std::vector<FFinalizacao>& Todas, const std::string& Lutador,
                                    EComandoDeFinalizacao Comando, const std::string& Lugar, bool AlvoChefe);

// Onde os dois estão a esta altura da finalização no cenário.
struct FPassoNoLugar
{
    float Arrasto = 0;          // de 0 (onde começou) a 1 (junto da armadilha), macio
    float Voo = 0;              // do que é jogado: de 0 (na mão) a 1 (no lugar)
    float Altura = 0;           // cm a mais no meio do voo
};
constexpr float AlturaDoVooNoLugar = 55.f;
FPassoNoLugar PassoNoLugar(const FFinalizacao& Finalizacao, float Tempo);

// Pontos e chi: 500 + 2× o inimigo + os da finalização. A de chi gasta o custo e não devolve chi; as outras enchem
// o chi como antes.
int FinalizouCom(FCombo& Combo, int PontosDoInimigo, const FFinalizacao& Finalizacao);

// ── O roteiro rodando ────────────────────────────────────────────────────────────────────
enum class EEventoDaFinalizacao { Corte, Morte, ComecarLenta, TerminarLenta, Fim };

struct FEventoDaFinalizacao
{
    EEventoDaFinalizacao Tipo = EEventoDaFinalizacao::Fim;
    EParte Parte = EParte::Nenhuma;
};

struct FRoteiro
{
    FFinalizacao Finalizacao;
    float Tempo = 0;
    size_t ProximoCorte = 0;
    bool Morreu = false;
    bool LentaComecou = false;
    bool LentaTerminou = false;
    bool Acabou = false;
};

FRoteiro ComecarRoteiro(const FFinalizacao& Finalizacao);
// Passa o tempo e devolve, em ordem, o que aconteceu neste quadro.
std::vector<FEventoDaFinalizacao> AvancarRoteiro(FRoteiro& Roteiro, float Dt);

} // namespace Regras
} // namespace PDS
