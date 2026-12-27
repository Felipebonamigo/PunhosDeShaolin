// PUNHOS DE SHAOLIN — a câmera de todos e o grupo na mesma tela. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Até 4 jogadores dividem UMA câmera, alta e de lado, como no gênero. Ela olha para o meio de quem está vivo, um
// pouco adiante para onde a fase anda, e se afasta quando o grupo se espalha. Para ninguém sumir da tela, um jogador
// não se afasta do resto além de SeparacaoMaxima. Unidades: cm e s, no eixo da fase (Eixo) e de lado (Lado).
//
// Bíblia, seção 3: "nas arenas ela se afasta para mostrar o cerco" e "guiada pela fase (trilhos por trecho)". Com a
// arena trancada, a câmera recua e sobe um pouco, e enquadra também os inimigos da arena (o cerco de 360° põe
// inimigo atrás do monge). Os trechos são caixas que a fase põe no mapa: cada um soma distância, inclinação e um
// desvio de lado ao enquadramento enquanto o grupo passa por ele, misturando nas bordas, sem degrau.
//
// O passeio (pedido do Felipe, 27/12/2026): andando sem luta, a câmera chega perto, baixa e vira quase para trás do grupo,
// olhando para onde o caminho vai; na luta solta abre um pouco, e na arena é a de sempre.
//
// De dois a quatro (pedido do Felipe, 27/12/2026: "ache a melhor tela"; comparada no jogo por Tools/comparar-cameras.py), a
// câmera é outra: de três quartos e mais do alto, com o ângulo parado. O caminho sobe pela imagem até o lugar seguinte, quem
// está na frente não tapa quem está atrás, e só a distância muda com o grupo, o mínimo para todos caberem de corpo inteiro.
// (Antes ela virava para o lado quando o grupo se abria: com quatro indo e vindo, a imagem girava o tempo todo.)
#pragma once

#include "PDSFase.h"

#include <vector>

namespace PDS
{
namespace Regras
{

struct FNoChao
{
    float Eixo = 0;
    float Lado = 0;
};

struct FEnquadramento
{
    float Eixo = 0;             // ponto que a câmera olha, no eixo da fase
    float Lado = 0;             // e de lado
    float Distancia = 0;        // da câmera até esse ponto (o "zoom")
    float Inclinacao = 0;       // graus a mais para baixo (negativo), somados à inclinação de sempre
    float Giro = 0;             // graus a mais para a frente do caminho (0: de lado, como na luta)
    float Caber = 0;            // a menor distância em que todos os jogadores cabem (os trechos não chegam mais perto)
    float Folga = 0;            // quanto da distância é recuo pelo grupo espalhado: o recuo de um trecho não se soma a ele
    float Base = -14.f;         // graus: a inclinação de sempre do mapa, a que a Inclinacao se soma (a ponte põe a do diretor)
};

struct FTrechoDaCamera
{
    float Inicio = 0;           // no eixo da fase
    float Fim = 0;
    float DistanciaExtra = 0;   // cm (negativo aproxima)
    float InclinacaoExtra = 0;  // graus (negativo olha mais de cima)
    float LadoExtra = 0;        // cm de lado: positivo leva o olhar para a frente (o lado da câmera), negativo para o fundo
    float GiroExtra = 0;        // graus: positivo vira a câmera para onde o caminho segue (não vale na arena trancada)
    float GiroMaximo = 90;      // graus: o passeio não vira mais que isto (menor, mostra a parede do fundo)
};

// O campo de visão horizontal da câmera do diretor (a ponte usa este) e a metade da largura vista a cada cm de
// distância, tan(CampoDeVisao / 2). Mudar um pede mudar o outro (o teste confere).
constexpr float CampoDeVisaoDaCamera = 55.f;         // graus
constexpr float MeiaLarguraPorDistancia = 0.52057f;
constexpr float AspectoDaCamera = 16.f / 9.f;          // a tela para a qual o campo de visão foi pensado
constexpr float AlturaDoOlhar = 100.f;               // cm acima do chão: a câmera olha o peito
constexpr float AlturaDoMonge = 180.f;
constexpr float TetoNaImagem = 0.76f;                // a cabeça mais alta para aqui (1 é a borda): em cima ficam as vidas
constexpr float ChaoNaImagem = 0.90f;                // e os pés mais baixos, aqui
constexpr float MargemNaTela = 100.f;                // cm entre o lutador mais de fora e a borda da imagem
constexpr float DistanciaMinimaDaCamera = 900.f;     // um jogador, ou todos juntos
constexpr float DistanciaMaximaDaCamera = 1700.f;    // o grupo espalhado ao máximo
constexpr float EspalhamentoSemAfastar = 600.f;      // até aqui a câmera não se afasta
constexpr float AfastamentoPorCm = 0.7f;             // cm de distância por cm de espalhamento além disso
constexpr float PesoDoLado = 1.6f;                   // a profundidade aparece menos: pesa mais no espalhamento
constexpr float OlharAdiante = 200.f;                // a câmera olha um pouco para onde a fase anda
// Arena trancada: o meio pode andar isso para cada lado. Era 400: a luta na parede ficava colada na borda da imagem, e a
// câmera recuava tanto para caber que os monges encolhiam (visto no vídeo do Pátio).
constexpr float FolgaNaArena = 600.f;
// No eixo, entre o jogador e o mais distante do grupo: o máximo que cabe na tela com a câmera no mais longe dela
// (DistanciaMaximaDaCamera × MeiaLarguraPorDistancia × 2, menos as margens).
constexpr float SeparacaoMaxima = 1400.f;
constexpr float DistanciaMinimaNaArena = 1250.f;     // arena trancada: recua para mostrar o cerco
constexpr float DistanciaMaximaNaArena = 1600.f;     // era 1900: os monges ficavam com 12% da altura da imagem
constexpr float InclinacaoNaArena = -10.f;           // e olha mais de cima
constexpr float InimigoAlemDaArena = 600.f;          // inimigo até aqui além da folga da arena (a parede) entra no quadro
constexpr float PesoDosInimigos = 0.6f;              // o espalhamento dos inimigos afasta menos que o do grupo
constexpr float TransicaoDoTrecho = 400.f;           // cm de mistura na borda de um trecho
constexpr float DistanciaMinimaAbsoluta = 400.f;     // nenhum trecho chega mais perto que isto
constexpr float RapidezDaCamera = 7.f;               // a mesma suavização do protótipo
constexpr float RapidezDeChegarPerto = 1.8f;         // recua depressa e chega perto devagar
constexpr float RecuoDeEmergencia = 2600.f;          // ninguém fica de fora por pouco; mais longe que isto, a coleira resolve
// O grupo mais espalhado que LimitesNoGrupo deixa cabe na tela com a câmera no máximo, e o cerco chega à parede.
static_assert(SeparacaoMaxima <= 2.f * (DistanciaMaximaDaCamera * MeiaLarguraPorDistancia - MargemNaTela),
              "SeparacaoMaxima não cabe na tela");
static_assert(FolgaNaArena + InimigoAlemDaArena >= LarguraDaArena * 0.5f, "o inimigo na parede da arena fica fora");
constexpr float IntocavelAoEntrar = 2.f;             // quem entra no meio da fase (o protótipo dava 2 s)
constexpr float EntradaAtrasDoGrupo = 150.f;         // e nasce um pouco atrás do meio do grupo

// O passeio, com peso 1 (0 é a câmera de sempre).
constexpr float DistanciaNoPasseio = 650.f;
constexpr float GiroNoPasseio = 55.f;                // graus para a frente do caminho (90 seria bem por trás)
constexpr float InclinacaoNoPasseio = 6.f;           // olha menos de cima
constexpr float PasseioNaLutaSolta = 0.45f;          // o peso com luta e sem arena trancada
// De dois a quatro.
constexpr float GiroDoGrupo = 35.f;                  // graus para a frente do caminho, andando e na luta solta
constexpr float InclinacaoDoGrupo = -26.f;           // graus, a de verdade (não se soma à do mapa)
constexpr float DistanciaMinimaDoGrupo = 850.f;
constexpr float RapidezDeAbrir = 1.2f;               // peso por segundo quando a luta começa
constexpr float RapidezDeFechar = 0.6f;              // e quando ela acaba
constexpr float EsperaDoPasseio = 1.5f;              // s depois da luta, antes de voltar a chegar perto

// Leva o peso do passeio até a Meta. Espera é a memória de quem chama (começa em 0).
void AvancarPasseio(float& Peso, float& Espera, float Meta, float Dt);

// Onde a câmera quer estar. Sem ninguém vivo, mantém o Atual. Os inimigos só contam com a arena trancada. A
// distância cresce até todos caberem de corpo inteiro na imagem; espalhados, o olhar adiante encolhe para o de trás não sair.
FEnquadramento EnquadrarGrupo(const std::vector<FNoChao>& Vivos, const FEstadoDaFase& Estado, float Comprimento,
                              const FEnquadramento& Atual, const std::vector<FNoChao>& Inimigos = {}, float Passeio = 0.f);

// Quanto um trecho vale no Eixo (0 fora, 1 dentro, entre os dois na borda).
float PesoDoTrecho(const FTrechoDaCamera& Trecho, float Eixo);

// Soma ao enquadramento os trechos em que o ponto olhado está (vários ao mesmo tempo: a média pelos pesos). Na arena
// trancada (NaArena), o trecho não aproxima: o recuo da arena mostra o cerco, e chegar perto cortaria os inimigos.
// Um giro maior que o do passeio vale na medida dele: na luta e com o grupo espalhado, a câmera volta para o lado.
// Com os Vivos, a distância é refeita para o giro novo: virar a câmera não tira ninguém da imagem.
FEnquadramento AplicarTrechos(const FEnquadramento& Alvo, const std::vector<FTrechoDaCamera>& Trechos,
                              bool NaArena = false, const std::vector<FNoChao>& Vivos = {});
// O campo de visão horizontal (graus) numa tela de largura/altura Aspecto: até 16:9, o de sempre; mais larga
// (ultrawide), abre o horizontal para a altura vista ser a mesma do 16:9 (senão a imagem corta cabeça e pé).
float CampoDeVisaoNaTela(float Aspecto);
// Anda do Atual para o Alvo sem tranco.
FEnquadramento SuavizarCamera(const FEnquadramento& Atual, const FEnquadramento& Alvo, float Dt);

// A câmera da finalização fecha nos dois, o monge e quem ele finaliza. Sozinho, o jogador está preso na cena: ela chega
// perto, na altura dos olhos, e gira o mínimo para ver o par de lado (na linha do olhar, um esconde o outro). Com mais
// alguém na luta ela não gira nem muda a inclinação, e só chega até onde todos ainda cabem; se nem assim fica mais perto
// do que já está, não larga o grupo.
constexpr float DistanciaNoPar = 580.f;              // cm até o meio dos dois
constexpr float InclinacaoNoPar = -10.f;             // graus
constexpr float AfastarNoSalto = 1.1f;              // cm a mais de distância por cm que o monge salta na finalização
constexpr float LinhaDoPar = 55.f;                   // graus, no mínimo, entre o olhar e a linha que liga os dois

struct FFocoNoPar
{
    bool Vale = false;
    float Distancia = 0;
    float Inclinacao = 0;
    float Giro = 0;             // graus a mais no rumo da câmera
};

// Linha: graus do rumo da câmera até a linha que vai do monge ao alvo. Outros: os outros jogadores no quadro. Distancia e
// Inclinacao: as da câmera agora. Salto: cm que o corpo do monge está acima do normal.
FFocoNoPar FocarNoPar(const FNoChao& Meio, float Linha, const std::vector<FNoChao>& Outros, float Distancia, float Inclinacao,
    float Salto = 0.f);

// Aperta os limites de um jogador (os de LimitesDoJogador) para ele não se separar dos outros vivos.
void LimitesNoGrupo(const std::vector<float>& OutrosNoEixo, float& Minimo, float& Maximo);

// A passagem entre duas fases acaba quando o último do grupo chega, sem inimigo de pé (0: ainda não).
float AvancoNaPassagem(float EixoDoUltimo, int InimigosVivos);

// O enquadramento do diretor que sai, contado no caminho do que entra (Olhar: o mesmo ponto do mundo, no eixo dele). Os
// rumos são os do caminho de cada um nesse ponto, e as inclinações, as de sempre de cada um (graus).
FEnquadramento PassarEnquadramento(const FEnquadramento& Velho, const FNoChao& Olhar, float RumoVelho, float RumoNovo,
                                   float InclinacaoVelha, float InclinacaoNova);

// Onde nasce quem entra no meio da fase (no eixo).
float EixoDeEntrada(const std::vector<FNoChao>& Vivos, const FEstadoDaFase& Estado, float Comprimento);

} // namespace Regras
} // namespace PDS
