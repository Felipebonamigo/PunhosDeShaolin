// PUNHOS DE SHAOLIN — como o inimigo pensa. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Porta da função controlarInimigo do protótipo web (web/js/motor.js). A cada quadro a ponte conta o que o inimigo
// vê (FVisaoIa) e recebe uma decisão: esperar, aproximar, afastar, atacar com tal golpe ou defender. Onde ele pisa,
// como contorna o alvo e qual montagem toca é com a ponte; quando atacar e com o quê é daqui.
//
// O que deixa o cerco justo: só quem tem ficha de ataque bate de perto (FFichasDeAtaque, 2 por padrão), a pausa
// entre ataques e a troca de lado do cerco. Os chefes que somem e invocam ficam para o cartão dos chefes.
#pragma once

#include "PDSRegras.h"

#include <cstdint>
#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

// Sorteio próprio e previsível (xorshift), para o teste repetir e a ponte não depender do aleatório da Unreal.
class FAleatorio
{
public:
    explicit FAleatorio(uint32_t Semente = 12345u) : Estado(Semente ? Semente : 1u) {}
    float Proximo();                                    // [0, 1)
    bool Chance(float P) { return Proximo() < P; }
    float Entre(float A, float B) { return A + (B - A) * Proximo(); }

private:
    uint32_t Estado;
};

enum class EAcaoIa
{
    Nada,       // não pode agir agora (apanhando, caído, golpeando): a ponte não mexe
    Esperar,    // parado, encarando o alvo
    Aproximar,  // ir até DistanciaAlvo do alvo (a ponte escolhe a vaga do cerco de 360°, PDSCerco.h)
    Afastar,    // recuar até DistanciaAlvo (atirador)
    Atacar,     // começar o golpe Golpe
    Defender,   // segurar a defesa
};

// O que o inimigo vê neste quadro (a ponte preenche).
struct FVisaoIa
{
    bool TemAlvo = true;
    bool PodeAgir = true;               // livre (não está golpeando, apanhando nem caído)
    float Distancia = 0;                // cm até o alvo, no chão
    bool AlvoIniciandoGolpe = false;    // o alvo começou um golpe novo (a ponte avisa uma vez por golpe)
    bool FichaLivre = true;             // conseguiria uma ficha de ataque agora
};

// A memória do inimigo entre um quadro e outro.
// Quem defende e segura um golpe continua defendendo (a guarda só abre quebrando ou na pausa da IA).
struct FCerebroIa;
void ManterDefesaAoBloquear(FCerebroIa& Cerebro);

struct FCerebroIa
{
    float Pausa = 0;            // s parado antes de agir de novo
    // +1 ou -1. A ponte não usa mais (o lado é a vaga do cerco de 360°); o sorteio fica para não mudar a sequência
    // dos números aleatórios da luta.
    int LadoDoCerco = 1;
    float DefendendoPor = 0;    // s de defesa que ainda faltam
    float Recuando = 0;         // s que quem tem distância de espera ainda passa longe depois de atacar
};

struct FDecisaoIa
{
    EAcaoIa Acao = EAcaoIa::Nada;
    std::string Golpe;          // id da coluna "Golpe" (só em Atacar)
    bool PedeFicha = false;     // golpe de perto: a ponte pede a ficha antes de começar
    float DistanciaAlvo = 0;    // cm (Aproximar e Afastar)
    int LadoDoCerco = 1;
};

// Valores do protótipo, de px para cm (× 2,5).
constexpr float JanelaDeReacao = 0.05f;         // s: a IA só "vê" o golpe no comecinho
// O protótipo sorteava a defesa a cada quadro (a 60 por segundo) da janela de reação, 3 sorteios por golpe. Aqui o
// sorteio é um só por golpe, para a chance não subir com o fps; a coluna IaDefende segue a chance por quadro de lá.
constexpr int QuadrosDeReacaoNoPrototipo = 3;
constexpr float DistanciaParaDefender = 275.f;
constexpr float DuracaoDaDefesaIa = 0.55f;
constexpr float FolgaDoAlcance = 20.f;          // ataca um pouco além do alcance
constexpr float RecuoDoCerco = 15.f;            // para um pouco antes do alcance
constexpr float ArremessoMin = 550.f;           // chefe só arremessa de longe
constexpr float InvestidaMin = 350.f;
constexpr float InvestidaMax = 900.f;
constexpr float AtiradorPertoDemais = 150.f;    // atirador encurralado dá um soco
constexpr float RecuoDoBandoMin = 1.0f;         // s: quem tem distância de espera morde e recua, dando a vez a outro
constexpr float RecuoDoBandoMax = 1.7f;
constexpr float ChanceDeTrocarDeLado = 0.3f;

// Um monge de pé, visto por um inimigo que escolhe a quem atacar.
struct FMongeNaMira
{
    float Distancia = 0;        // cm, no chão
    int JaMiram = 0;            // quantos inimigos vivos já estão atrás dele
};
// Cada inimigo que já mira um monge o deixa este tanto mais "longe" para o próximo: o bando se divide entre os monges,
// mas ninguém atravessa a arena para isso.
constexpr float AfastaPorQuemJaMira = 400.f;

// O índice do monge a atacar (o mais perto, com o desconto de quem já está cercado); -1 sem nenhum.
int EscolherQuemAtacar(const std::vector<FMongeNaMira>& Monges);

// A chance de defender um golpe, dada a chance por quadro do protótipo (IaDefende 0,15 dá uns 39%).
float ChanceDeDefenderNoGolpe(float DefendePorQuadro);

// Cérebro novo: começa com uma pausa curta e um lado sorteado (os inimigos não chegam todos juntos).
FCerebroIa CriarCerebro(FAleatorio& Rng);

// Sorteia o golpe de perto pelo PesoIa. Vazio se nenhum golpe tem peso.
std::string EscolherGolpe(const std::vector<FGolpe>& GolpesDoLutador, FAleatorio& Rng);

// A que distância do alvo fica a vaga de quem luta de perto: no alcance do golpe ou, para quem tem distância de espera
// e está sem ficha (ou acabou de atacar), nela. O bando cerca sem esconder o monge.
float DistanciaDoCerco(const FPerfilIa& Perfil, const FCerebroIa& Cerebro, bool FichaLivre);

// Decide o quadro. `GolpesDoLutador` são só os golpes deste lutador (coluna Lutador).
FDecisaoIa PensarIa(const FPerfilIa& Perfil, const std::vector<FGolpe>& GolpesDoLutador, FCerebroIa& Cerebro,
                    const FVisaoIa& Visao, float Dt, FAleatorio& Rng);

// ── Chefes ───────────────────────────────────────────────────────────────────────────────
// O que só chefe faz, por cima do cérebro comum: sumir e voltar atrás de quem bateu (Mestre Sombra, Feiticeiro) e
// chamar ajuda (Feiticeiro). Pancada dos dois lados, investida e arremesso já são golpes da tabela.
struct FMemoriaDoChefe
{
    int GolpesLevados = 0;      // golpes que passaram (defendido não conta) desde o último teleporte
    int Invocacoes = 0;         // quantos marcos de vida já chamaram ajuda
};

enum class EAcaoDoChefe { Nada, Teleportar, Invocar };

constexpr float DistanciaDoTeleporte = 200.f;       // cm atrás do alvo (80 px), vezes a escala do chefe
constexpr float DistanciaDoTeleporteDaInvocacao = 650.f;  // depois de invocar, volta bem atrás (260 px)
constexpr float PausaDepoisDoTeleporte = 0.25f;
constexpr int InvocadosPorVez = 2;
constexpr float DistanciaDosInvocados = 300.f;      // cm para cada lado do chefe (120 px)
constexpr int MarcosDeInvocacao = 2;                // aos 66% e aos 33% da vida

// Um golpe passou pela defesa do chefe.
void ChefeApanhou(FMemoriaDoChefe& Memoria);

// Decide o poder do chefe neste quadro. `PodeSumir`: no chão e livre ou cambaleando (o teleporte é a fuga do combo).
// Invocar marca o marco na hora, mesmo que o chefe não possa agir (como no protótipo).
EAcaoDoChefe PensarChefe(const FPerfilIa& Perfil, FMemoriaDoChefe& Memoria, float Vida, float VidaMax, bool PodeSumir, bool TemAlvo);

// Depois de sumir e voltar: zera os golpes e dá uma pausa curta antes de agir.
void Teleportou(FMemoriaDoChefe& Memoria, FCerebroIa& Cerebro);

} // namespace Regras
} // namespace PDS
