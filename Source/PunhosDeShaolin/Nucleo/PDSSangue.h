// PUNHOS DE SHAOLIN — sangue e desmembramento. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Decisão do Felipe: violência forte, com bastante sangue e membros e cabeça arrancados, desligável no menu (padrão
// ligado). Quanto sangue sai de cada acerto, quando um golpe que mata arranca uma parte do corpo, e qual. Arrancar
// é só de quem morre (vivo não perde membro) e a finalização sempre arranca a cabeça. Fogo queima em vez de sangrar.
// Bloqueio não sangra (sai faísca de defesa, que é outro efeito).
#pragma once

#include "PDSIa.h"
#include "PDSRegras.h"

namespace PDS
{
namespace Regras
{

// ── Sangue de cada acerto ────────────────────────────────────────────────────────────────
struct FSangue
{
    float Intensidade = 0;      // 0 a 1: tamanho e força dos jatos
    int Jatos = 0;              // quantos jatos saem do ponto do acerto
    bool Respingo = false;      // mancha no chão embaixo do alvo
    bool Poca = false;          // poça grande que cresce embaixo do corpo (morte)
    float SujarCorpo = 0;       // quanto a roupa e a pele do alvo escurecem de sangue (soma, até 1)
    bool Queima = false;        // fogo: brasa e carvão no corpo em vez de sangue
    int Pedacos = 0;            // pedaços de carne que voam do ponto do acerto, vivo ou morto
};

constexpr float DanoDeSangueCheio = 20.f;       // dano que já dá o jato mais forte
constexpr float IntensidadeMinima = 0.2f;       // até o soco mais fraco espirra
constexpr float CorteSangraMais = 1.5f;
constexpr int JatosNoMaximo = 7;
constexpr float SujeiraPorAcerto = 0.08f;       // por acerto de intensidade 1
constexpr float DanoDoPedaco = 10.f;            // daqui para cima, o golpe arranca um pedaço de quem segue vivo
constexpr float DanoDeDoisPedacos = 14.f;
constexpr int PedacosDaMorte = 4;

FSangue SangueDoAcerto(const FAcertoEntrada& Entrada, EReacao Reacao, bool SangueLigado);

// ── O corpo de quem apanha ───────────────────────────────────────────────────────────────
// Carne sangra. Pedra (o Gigante da Cisterna, guardião de pedra e osso) solta lascas e poeira pelo mesmo jato: sem
// mancha, sem poça, sem sujar e nunca perde parte. Sombra (o Feiticeiro preso ao ritual) solta fumaça escura pelo
// jato: sem mancha e sem poça, e a roupa não suja. O efeito de cada corpo é escolhido na ponte.
enum class ECorpo { Carne, Pedra, Sombra };

bool LerCorpo(const std::string& Texto, ECorpo& Saida);
FSangue SangueNoCorpo(FSangue Sangue, ECorpo Corpo);
bool CorpoPerdeParte(ECorpo Corpo);

// ── Desmembramento ───────────────────────────────────────────────────────────────────────
enum class EParte
{
    Nenhuma,
    Cabeca,
    BracoEsquerdo,
    BracoDireito,
    PernaEsquerda,
    PernaDireita,
};

// Partes já arrancadas de um corpo (para não arrancar duas vezes a mesma).
struct FCorpo
{
    bool Arrancada[6] = { false, false, false, false, false, false };
};

struct FPedidoDeCorte
{
    FAcertoEntrada Entrada;
    bool Morreu = false;
    bool Finalizacao = false;
    bool Chefe = false;
    bool GolpeDaDireita = false;    // o golpe veio do lado direito do alvo: arranca a parte direita
    bool SangueLigado = true;
    ECorpo Corpo = ECorpo::Carne;   // pedra nunca perde parte
};

struct FCorte
{
    EParte Parte = EParte::Nenhuma;
    float Impulso = 0;          // cm/s, no sentido do golpe: a parte voa
    float Subida = 0;           // cm/s, para cima
    float Giro = 0;             // graus/s
};

// Chance de um golpe que mata arrancar algo. Subiu em 26/12/2026: o Felipe quer o jogo bem sangrento e violento (era 0,7,
// 0,55, 0,35 e 0,15, só braço ou perna na pancada, e uma parte por morte).
constexpr float ChanceNoCorte = 0.9f;
constexpr float ChanceNaPancadaForte = 0.85f;   // dano 14 ou mais
constexpr float ChanceNaPancadaMedia = 0.65f;   // dano 10 ou mais
constexpr float ChanceNaPancadaFraca = 0.35f;
constexpr float CabecaNaPancadaForte = 0.2f;
constexpr float ChanceDeOutraParte = 0.5f;      // no corte, no especial e na pancada forte
constexpr float ChanceAMaisNoEspecial = 0.3f;
constexpr float CabecaNoCorte = 0.25f;          // um corte que arranca leva a cabeça 1 vez em 4
constexpr float ImpulsoBase = 600.f;
constexpr float ImpulsoPorDano = 40.f;
constexpr float SubidaDaParte = 450.f;
constexpr float SubidaDaCabeca = 700.f;         // a cabeça voa mais alto (é a cena da finalização)

FCorte DecidirCorte(const FPedidoDeCorte& Pedido, FCorpo& Corpo, FAleatorio& Rng);
// Depois do primeiro corte: o golpe brutal pode levar mais uma parte, qualquer das que sobraram.
FCorte DecidirOutroCorte(const FPedidoDeCorte& Pedido, FCorpo& Corpo, FAleatorio& Rng);

// ── Limites de desempenho ────────────────────────────────────────────────────────────────
// 60 fps com até 8 inimigos e 4 jogadores: partes e manchas antigas somem primeiro.
constexpr int PartesNoChaoNoMaximo = 24;
constexpr int ManchasNoMaximo = 60;
constexpr int PedacosNoMaximo = 30;
constexpr float TempoDosPedacos = 12.f;         // s
constexpr float TempoDasPartes = 30.f;          // s até a parte sumir (afundando no chão)
constexpr float TempoDasManchas = 90.f;         // s até a mancha sumir

// O corpo queimado de quem sobreviveu (de 0 a 1): a brasa apaga com o tempo (s) e sobra o chamuscado.
constexpr float QueimadoDepoisDoFogo = 0.15f;
constexpr float EsfriaPorSegundo = 0.4f;
float EsfriarQueimado(float Queimado, float Tempo);

// Quantos dos mais antigos tirar para caber mais um.
int QuantosTirar(int NoChao, int Maximo);

} // namespace Regras
} // namespace PDS
