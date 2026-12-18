// PUNHOS DE SHAOLIN — a luta de cada chefe, por etapas. Regras puras, sem Unreal (ver PDSRegras.h).
//
// O cérebro comum (PDSIa.h) e o poder de sumir e chamar ajuda (PensarChefe) continuam valendo. Por cima deles, cada
// chefe tem uma linha em Data/Chefes.csv que diz:
//   - quando muda de padrão (a fúria, aos 50% da vida): grita (intocável, joga longe quem está perto), fica mais
//     rápido e com menos pausa, ganha golpes novos (Data/GolpesDosChefes.csv) e às vezes investida ou arremesso;
//   - como a luta acaba (a história manda): o Mestre Sombra foge numa bomba de fumaça, a Grão-Presa morre (e pode ser
//     finalizada), o Gigante da Cisterna se rende sem ser destruído, e o Feiticeiro se transforma no Feiticeiro liberto,
//     que ergue uma proteção no fim que só o Golpe Conjunto quebra;
//   - de que é feito o corpo (carne, pedra ou sombra; ver PDSSangue.h).
//
// O Golpe Conjunto (dois monges de chi cheio apertando o poder juntos) também mora aqui: é ele que fecha o jogo.
#pragma once

#include "PDSIa.h"
#include "PDSRegras.h"
#include "PDSSangue.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

enum class EFimDoChefe
{
    Morre,      // cai como qualquer inimigo; tonto com 10% (pode ser finalizado)
    Foge,       // a vida para em 1: some numa bomba de fumaça e conta como vencido
    Rende,      // a vida para em 1: ajoelha e abre o caminho (vencido sem morrer)
    Renasce,    // a vida para em 1: transforma-se e volta com a segunda vida (etapa 2)
};

struct FChefe
{
    std::string Lutador;
    float FuriaEm = 0.5f;           // fração da vida em que muda de padrão (0 = nunca)
    float Grito = 0;                // s intocável gritando na mudança (0 = muda sem grito)
    float RaioDoGrito = 0;          // cm (vezes a escala): quem estiver perto é jogado longe
    float EmpurraoDoGrito = 0;      // cm/s
    float RapidezNaFuria = 1;       // anda mais rápido e espera menos entre ataques
    float InvesteNaFuria = 0;       // se maior que o da tabela de lutadores, passa a valer na fúria
    float ArremessaNaFuria = 0;     // idem, para o arremesso de longe
    std::vector<std::string> GolpesDaFuria;     // ids (coluna Golpe) que só saem na fúria
    ECorpo Corpo = ECorpo::Carne;
    EFimDoChefe Fim = EFimDoChefe::Morre;
    float Fuga = 0;                 // s da fuga (Foge)
    float Transformacao = 0;        // s entre as etapas (Renasce)
    float SegundaVida = 0;          // fração da vida máxima na etapa 2 (Renasce)
    float ProtecaoEm = 0;           // fração da vida em que ergue a proteção na última etapa (0 = sem)
};

// Lê Data/Chefes.csv. GolpesDaFuria separados por espaço. Linha com erro não entra.
std::vector<FChefe> LerChefes(const std::string& Csv, std::vector<std::string>& Erros);
const FChefe* AcharChefe(const std::vector<FChefe>& Chefes, const std::string& Lutador);

// ── A luta em etapas ─────────────────────────────────────────────────────────────────────
enum class EEtapaDoChefe
{
    Normal,
    Gritando,       // mudando para a fúria: intocável, não age
    Furia,
    Transformando,  // entre as duas vidas (Renasce): intocável, não age, a cena da história
    Protegido,      // proteção erguida: golpe nenhum tira vida; só o Golpe Conjunto
    Fugindo,        // bomba de fumaça: intocável, some no fim
    Rendido,        // ajoelhado: a luta acabou
    Vencido,        // acabou (fugiu, foi destruído pelo Conjunto)
};

struct FEstadoDoChefe
{
    EEtapaDoChefe Etapa = EEtapaDoChefe::Normal;
    float Tempo = 0;                // s na etapa atual
    bool SegundaEtapa = false;      // já renasceu
};

enum class EEventoDoChefe
{
    Gritar,             // a ponte toca o grito e joga longe quem está perto
    VirarFuria,         // velocidade, pausas e golpes da fúria
    Transformar,        // começa a cena entre as etapas
    Libertar,           // volta com a segunda vida (VidaAoLibertar), na fúria; as invocações recomeçam
    ErguerProtecao,     // a ponte acende a proteção e enche o chi dos monges (as almas dos mestres ajudam)
    QuebrarProtecao,    // o Golpe Conjunto acertou: o chefe cai de vez
    Fugir,              // bomba de fumaça
    Sumir,              // a fuga acabou: tirar o chefe da arena, conta como vencido
    Render,             // ajoelha: conta como vencido
};

// A vida abaixo da qual nenhum golpe leva o chefe agora (a ponte prende a vida nesse piso).
float PisoDeVida(const FChefe& Chefe, const FEstadoDoChefe& Estado, float VidaMax);

// Um quadro da luta. `Vida` já é a de depois dos golpes deste quadro.
std::vector<EEventoDoChefe> AvancarChefe(const FChefe& Chefe, FEstadoDoChefe& Estado, float Vida, float VidaMax, float Dt);
// O golpe que levou o chefe ao piso do fim da luta (Foge ou Rende): o próximo AvancarChefe o faz fugir ou se render.
// A ponte espera o chefe lançado tocar o chão para avançar as etapas; a queda do chefe (a câmera lenta) é no golpe.
bool ChefeVencidoNoPiso(const FChefe& Chefe, const FEstadoDoChefe& Estado, float Vida, float VidaMax);

// O Golpe Conjunto acertou o chefe: com a proteção erguida, quebra e o chefe está vencido (devolve true).
bool ConjuntoAcertouChefe(FEstadoDoChefe& Estado);

float VidaAoLibertar(const FChefe& Chefe, float VidaMax);
bool ChefePodeAgir(const FEstadoDoChefe& Estado);           // o cérebro pensa no Normal, na Fúria e protegido
bool ChefeIntocavel(const FEstadoDoChefe& Estado);          // gritando, transformando, fugindo, rendido, vencido
bool ChefeNaFuria(const FEstadoDoChefe& Estado);
bool ChefePodeFicarTonto(const FChefe& Chefe);
ECorpo CorpoNaEtapa(const FChefe& Chefe, const FEstadoDoChefe& Estado); // o Feiticeiro liberto vira carne              // só quem morre (e sem proteção) fica tonto

// O perfil da IA e os golpes valendo nesta etapa. Na fúria, os golpes da fúria vêm primeiro (o primeiro projétil da
// lista é o que a IA arremessa).
FPerfilIa PerfilNaEtapa(const FPerfilIa& Perfil, const FChefe& Chefe, const FEstadoDoChefe& Estado);
std::vector<FGolpe> GolpesNaEtapa(const std::vector<FGolpe>& Golpes, const FChefe& Chefe, const FEstadoDoChefe& Estado);
float VelocidadeNaEtapa(float Velocidade, const FChefe& Chefe, const FEstadoDoChefe& Estado);

// ── Golpe Conjunto ───────────────────────────────────────────────────────────────────────
// Dois monges vivos, de chi cheio, apertam o poder com até JanelaDoConjunto de diferença e a até DistanciaDoConjunto
// um do outro: sai o Golpe Conjunto (Dragão e Montanha), que acerta todos os inimigos da arena e gasta o chi dos
// dois. Sozinho na luta (jogo solo ou o resto caído), só sai contra a proteção do chefe: o outro monge entra.
constexpr float JanelaDoConjunto = 0.4f;        // s
constexpr float DistanciaDoConjunto = 900.f;    // cm
constexpr float DanoDoConjunto = 80.f;
constexpr float RaioDoConjunto = 2500.f;        // cm em volta dos dois: a arena inteira
constexpr float DuracaoDoConjunto = 2.0f;       // s parados e intocáveis fazendo o golpe
constexpr float AcertoDoConjuntoEm = 1.2f;      // s até a explosão acertar
// Com a proteção de pé, o chi dos monges vivos enche de novo a cada RecargaNaProtecao: quem gastou o chi (Fúria,
// poder, um Conjunto que não quebrou) ou voltou à luta não deixa a proteção sem saída.
constexpr float RecargaNaProtecao = 3.0f;       // s

struct FMongeNoConjunto
{
    bool Vivo = true;
    bool ChiCheioAoPedir = false;   // tinha o chi cheio quando apertou
    float PediuHa = 1e9f;           // s desde que apertou o poder
    float X = 0;                    // cm, no chão
    float Y = 0;
};

struct FConjunto
{
    bool Sai = false;
    int A = -1;                     // índices dos monges que soltam
    int B = -1;                     // -1 no solo: o outro monge entra pela cena
    bool Solo = false;
};

FConjunto TentarConjunto(const std::vector<FMongeNoConjunto>& Monges, bool ChefeProtegido);
FAcertoEntrada AcertoDoConjunto();

} // namespace Regras
} // namespace PDS
