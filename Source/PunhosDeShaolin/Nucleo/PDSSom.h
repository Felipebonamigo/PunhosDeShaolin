// PUNHOS DE SHAOLIN — a trilha que acompanha a luta e o som do golpe em camadas. Regras puras, sem Unreal.
//
// Bíblia, seção 10: golpes com camadas (impacto, pano, osso, voz) e trilha com percussão tradicional e orquestra.
//
// A TRILHA é uma peça só, gravada em camadas do mesmo tamanho que tocam juntas em laço; o jogo só mexe no volume de
// cada uma. A base (cordas e flauta) toca sempre. A percussão entra quando há luta de verdade (inimigo vivo e golpe
// recente) e fica pela metade quando a luta esfria. A tensão entra no cerco (muitos inimigos) ou com um monge quase
// morto. O chefe tem a camada dele, e a Fúria (de monge ou de chefe) a sua. Camada sobe rápido e desce devagar,
// para a música não "piscar". Na vitória, só a base.
//
// O SOM DO GOLPE é montado de camadas pelo que o golpe fez: impacto (pancada, corte ou fogo), pano, osso nos fortes,
// voz de dor ou de morte em quem apanhou; volume e tom pelo peso. O grito de quem bate (kiai) sai no especial e a
// cada GolpesPorGrito golpes comuns. A variação de cada camada é sorteada sem repetir a última.
#pragma once

#include "PDSIa.h"
#include "PDSRegras.h"

namespace PDS
{
namespace Regras
{

// ── Trilha ───────────────────────────────────────────────────────────────────────────────
enum class ECamada { Base, Percussao, Tensao, Chefe, Furia };
constexpr int NumeroDeCamadas = 5;

struct FSituacaoDaLuta
{
    int InimigosVivos = 0;
    bool ChefeNaLuta = false;
    bool ChefeNaFuria = false;
    bool AlguemNaFuria = false;     // algum monge
    float MenorVida = 1.f;          // fração da vida do monge mais machucado (vivo)
    float DesdeOUltimoGolpe = 1e9f; // s desde o último acerto de qualquer um
    bool Vitoria = false;
};

constexpr float LutaQuente = 6.f;           // s depois de um golpe em que a luta ainda está "quente"
constexpr int InimigosNoCerco = 5;
constexpr int InimigosNaPressao = 3;
constexpr float VidaNoPerigo = 0.3f;
constexpr float SubidaDaCamada = 2.f;       // volume por s (0,5 s para entrar inteira)
constexpr float DescidaDaCamada = 1.f / 3.f;// volume por s (3 s para sair)

struct FTrilha
{
    float Volume[NumeroDeCamadas] = { 0.f, 0.f, 0.f, 0.f, 0.f };
};

float AlvoDaCamada(const FSituacaoDaLuta& Situacao, ECamada Camada);
void AvancarTrilha(FTrilha& Trilha, const FSituacaoDaLuta& Situacao, float Dt);
float VolumeDaCamada(const FTrilha& Trilha, ECamada Camada);

// ── Som do golpe ─────────────────────────────────────────────────────────────────────────
struct FSomDoGolpe
{
    bool Nada = false;              // não tocou (o golpe não fez nada)
    bool Bloqueio = false;          // defendeu: só o tranco da guarda
    bool Impacto = false;           // pela natureza
    ENatureza Natureza = ENatureza::Pancada;
    bool Pano = false;
    bool Osso = false;
    bool VozDeDor = false;
    bool VozDeMorte = false;
    float Volume = 1.f;             // 0 a 1
    float Tom = 1.f;                // golpe pesado soa mais grave
};

constexpr float DanoDoOsso = 15.f;
constexpr int GolpesPorGrito = 3;

FSomDoGolpe SomDoAcerto(ENatureza Natureza, float Dano, EReacao Reacao, bool Forte);

// O kiai de quem bate: no especial sempre; nos outros, um a cada GolpesPorGrito (Contador anda a cada golpe).
bool GritaNoGolpe(bool Especial, int& Contador);

// Sorteia uma variação de 0 a Quantas-1 sem repetir a última (com uma só, sempre 0; com nenhuma, -1).
struct FSorteioSemRepetir
{
    int Ultima = -1;
};

int Sortear(FSorteioSemRepetir& Sorteio, int Quantas, FAleatorio& Aleatorio);

// ── O bando que ronda ────────────────────────────────────────────────────────────────────
// Só um rosna por vez, a cada RondaMinima a RondaMaxima; quem rosnou por último espera CedeAVez a mais, e outro toma a vez.
constexpr float RondaMinima = 3.f;          // s
constexpr float RondaMaxima = 6.f;          // s
constexpr float CedeAVez = 1.f;             // s

struct FRondaDoBando
{
    float Proxima = -1.f;                   // hora do próximo rosnado; negativa: ainda não marcada
};

bool PodeRosnar(FRondaDoBando& Ronda, float Agora, bool FoiOUltimo, FAleatorio& Aleatorio);

// O volume de cada pata, de 0 a 1: o barulho do bando inteiro cresce devagar com o número de lobos.
float VolumeDaPata(int Lobos);

// Uma pata por vez, com EntreAsPatas entre elas: oito lobos no galope dariam mais de cem sons por segundo.
constexpr float EntreAsPatas = 0.03f;       // s
bool PataSoa(float& Ultima, float Agora);

} // namespace Regras
} // namespace PDS
