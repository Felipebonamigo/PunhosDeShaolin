// PUNHOS DE SHAOLIN — a camada do corpo: o golpe chega ao alvo e o corpo atingido cede onde apanhou. Regras puras,
// sem Unreal (ver PDSRegras.h).
//
// Plano de produção (docs/plano-de-producao.md, seção 5, item 1): é o que mais pesa no "parece real". Três regras:
//   - AJUSTE DO GOLPE: com um alvo no cone à frente, o golpe anda o pedaço que falta para o alvo ficar no meio da
//     caixa de acerto (FracaoDoAlcance do alcance), no máximo AjusteMaximo cm, e gira para ele. A ponte entrega o
//     destino ao Motion Warping da Unreal, que espalha o ajuste pelo preparo do golpe: nada de soco no ar, nem de pé
//     escorregando. Nunca recua e nunca entra no corpo do alvo (DistanciaMinima). Investida (Avanco) e projétil só
//     giram; golpe dos dois lados (o giro do Shen) não ajusta nada.
//   - REAÇÃO DO CORPO: quem apanha cede com física na parte atingida (cabeça, peito, barriga, ou a perna do lado de
//     onde veio o golpe), com mais força quanto maior o dano, e volta para a animação em seguida. Lançado, derrubado
//     e malabarismo já voam pelo movimento: a física parcial fica de fora deles.
//   - MORTE: morto por golpe, o corpo cai solto (boneco de pano), empurrado para longe de quem bateu; o pisado no
//     chão só amolece onde está, sem voo. A ponte deixa de fora o monge (que renasce), o chefe (que tem cena) e a
//     finalização (que tem a animação em par).
#pragma once

#include "PDSEsquiva.h"
#include "PDSRegras.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

// ── Ajuste do golpe ──────────────────────────────────────────────────────────────────────
constexpr float AjusteMaximo = 150.f;           // cm que o golpe anda sozinho até o alvo
constexpr float FracaoDoAlcance = 0.6f;         // o alvo fica a esta fração do alcance: no meio da caixa, não na ponta
constexpr float DistanciaMinima = 70.f;         // cm entre os centros: dois corpos não se encaixam
constexpr float MeioConeDoAjuste = 45.f;        // graus para cada lado de onde o golpe vai
constexpr float AlcanceDaMira = 1500.f;         // cm: o projétil gira para um alvo até esta distância

struct FAjusteDoGolpe
{
    bool TemAlvo = false;
    int Alvo = -1;              // índice em Alvos
    FPlano Destino;             // onde o lutador termina o ajuste, relativo a onde está agora
    float Rumo = 0.f;           // graus, para onde ele termina olhando (0 = +X, 90 = +Y: o Yaw da Unreal)
    float Anda = 0.f;           // cm
};

// Alvos: os adversários vivos, relativos ao lutador (no chão). Frente: para onde o golpe vai (unitário). O alvo é
// escolhido como no golpe direcional (EscolherAlvoNaDirecao): perto e alinhado.
FAjusteDoGolpe AjustarGolpe(const FGolpe& Golpe, const std::vector<FPlano>& Alvos, FPlano Frente);

// ── Reação do corpo ──────────────────────────────────────────────────────────────────────
enum class EParteDoCorpo { Cabeca, Peito, Barriga, Pernas };

// A parte que o golpe atinge: a coluna Parte de Data/Golpes.csv ("cabeca", "peito", "barriga" ou "pernas") ou,
// vazia, pelo golpe (o terceiro soco e o gancho na cabeça; rasteira, pisão e onda de choque nas pernas; chute,
// joelhada e investidas na barriga; o resto no peito).
EParteDoCorpo ParteDoGolpe(const FGolpe& Golpe);

// Um texto da coluna Parte é válido (vazio vale: usa a regra pelo golpe).
bool ParteValida(const std::string& Texto);

constexpr float PesoDoBloqueio = 0.2f;          // quanto a física manda na parte, de 0 (só animação) a 1 (só física)
constexpr float PesoDaArmadura = 0.25f;
constexpr float PesoMinimo = 0.35f;             // golpe fraco
constexpr float PesoMaximo = 0.75f;             // golpe de DanoDoPesoMaximo para cima
constexpr float DanoDoPesoMaximo = 30.f;
constexpr float DuracaoMinima = 0.25f;          // s até voltar toda para a animação
constexpr float DuracaoMaxima = 0.5f;
constexpr float ImpulsoDoCorpoPorDano = 15.f;   // cm/s no osso por ponto de dano
constexpr float ImpulsoDoCorpoMaximo = 600.f;
constexpr float ImpulsoDaMortePorDano = 25.f;   // cm/s no corpo solto, por ponto de dano
constexpr float ImpulsoDaMorteMinimo = 300.f;
constexpr float ImpulsoDaMorteMaximo = 1200.f;
constexpr float SubidaDaMorte = 0.35f;          // o corpo solto sobe esta fração do impulso

struct FPancada
{
    float Dano = 0.f;
    EReacao Reacao = EReacao::Atingido;
    EParteDoCorpo Parte = EParteDoCorpo::Peito;
    FPlano DeOnde;              // de quem apanhou para quem bateu (no chão)
    FPlano Frente;              // para onde quem apanhou olha (unitário)
    bool NoChao = false;        // já estava deitado (o pisão no caído): morto, cai solto sem voar
    bool NoVao = false;         // está caindo no vão do cenário: morto, cai reto
};

struct FReacaoDoCorpo
{
    bool Fisica = false;        // a parte cede com física, misturada com a animação
    bool BonecoDePano = false;  // o corpo inteiro solto (morto)
    EParteDoCorpo Parte = EParteDoCorpo::Peito;
    bool PelaDireita = false;   // o golpe veio do lado direito de quem apanhou (escolhe a perna)
    bool PelasCostas = false;
    float Peso = 0.f;           // 0 a 1, no começo; desce até 0 na Duracao
    float Duracao = 0.f;        // s
    FPlano Impulso;             // cm/s, para longe de quem bateu
    float Subida = 0.f;         // cm/s para cima (só o corpo solto)
    bool CaiReto = false;       // o corpo solto larga o resto do voo e só cai (no vão, senão ele passa por cima)
};

FReacaoDoCorpo ReagirNoCorpo(const FPancada& Pancada);

// ── Os mortos no chão ────────────────────────────────────────────────────────────────────
// O morto fica no chão até sair da tela: então some de uma vez, sem ninguém ver (a câmera anda pela fase e deixa os
// mortos para trás). Na tela, só sai quem passar do limite do perfil (FLimitesDeEfeitos::MortosNoChao): o mais velho
// se desfaz aos poucos. Sem isto os mortos se acumulam (na Sobrevivência, sem fim) e cada um é um personagem
// inteiro a desenhar. O monge fica de fora (renasce); o chefe, na história (a fase acaba nele).
constexpr int MortosNoChaoNoMaximo = 8;         // além dos 4 monges e 8 inimigos vivos; o PC-86 mede
constexpr float ForaDaTelaParaSumir = 1.f;      // s sem aparecer na tela
constexpr float TempoDeDesfazer = 1.5f;         // s do corpo se desfazendo até sumir

struct FMortoNoChao
{
    float ForaDaTela = 0.f;     // s desde a última vez que apareceu na tela
    bool Desfazendo = false;    // já está se desfazendo (sai sozinho no fim)
};

enum class EDestinoDoMorto { Fica, Some, Desfaz };

// Mortos: do mais velho para o mais novo. Devolve o destino de cada um, na mesma ordem. Maximo: quantos podem
// ficar, sem contar os que já se desfazem.
std::vector<EDestinoDoMorto> DestinoDosMortos(const std::vector<FMortoNoChao>& Mortos, int Maximo);

} // namespace Regras
} // namespace PDS
