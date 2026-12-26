// PUNHOS DE SHAOLIN — a reação imediata ao golpe. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Pedido do Felipe (26/12/2026): quem apanha e quem acerta reagem na hora, jogador e inimigo. Medido antes: o corpo só saía do
// lugar do 3º ao 10º quadro depois do dano, porque a animação de dor entrava aos poucos, e a pausa do impacto segurava a entrada.
// Agora ela entra já no tranco (EntradaDaReacao), o corpo treme durante a pausa, e a pose de voo só vem depois dela.
#pragma once

namespace PDS
{
namespace Regras
{

enum class EReacaoDoCorpo { Leve, Forte, Costas };

constexpr float DanoDaReacaoForte = 9.f;        // do terceiro soco para cima
constexpr float EntradaDaReacao = 0.08f;        // s já corridos da animação de dor no quadro do golpe
constexpr float TremidaNoMaximo = 6.f;          // cm

EReacaoDoCorpo QualReacao(float Dano, bool GolpeVemDeFrente);

// Qual das `Quantas` animações tocar depois da `Ultima` (-1: nenhuma ainda). -1 se não há nenhuma.
int ProximaReacao(int Ultima, int Quantas);

// Quanto (cm, com sinal) o corpo sai do lugar neste quadro da pausa do impacto, no rumo do golpe. `Quadro` conta desde o golpe.
float TremidaDoImpacto(int Quadro, float Resta, float Pausa, float Dano);

// ── O aperto do bando ────────────────────────────────────────────────────────────────────
// Medido em 26/12/2026: dois lobos se revezando davam 52 golpes seguidos num monge que nunca voltava a agir. O golpe que fecha a conta
// derruba (caído não se apanha), e quem levanta tem um respiro intocável. Só vale para os monges: o inimigo preso no combo é o jogo.
constexpr int GolpesQueDerrubam = 4;
constexpr float JanelaDoAperto = 0.6f;          // s sem apanhar que zeram a conta (o tranco dura 0,3)
constexpr float RespiroNaQueda = 0.9f;          // s: no ar, até o chão, ninguém o rebate
constexpr float RespiroAoLevantar = 0.6f;       // s

struct FAperto
{
    int Golpes = 0;
    float SemApanhar = 0;
};

// Conta um golpe que fez cambalear. true: é o que derruba (e a conta recomeça).
bool ApanhouNoAperto(FAperto& Aperto);
void AvancarAperto(FAperto& Aperto, float Dt);

} // namespace Regras
} // namespace PDS
