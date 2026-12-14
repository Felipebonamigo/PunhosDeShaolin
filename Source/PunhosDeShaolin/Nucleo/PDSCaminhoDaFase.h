// PUNHOS DE SHAOLIN — o caminho da fase, com curva e desnível. Regras puras, sem Unreal (ver PDSRegras.h). Não
// confundir com o caminho do monge (PDSCaminho.h, os finais e a experiência).
//
// Plano de produção (docs/plano-de-producao.md, mudança C, "linear com respiro"): a fase deixa de ser uma reta.
// O diretor da fase continua medindo tudo por dois números, o EIXO (quanto já se andou no caminho desde a entrada,
// em cm, medido no plano) e o LADO (cm para a direita do caminho; negativo, à esquerda). As ondas, a arena, a câmera
// e as plantas das fases seguem iguais. Muda só a conta entre esses dois números e o mapa: em vez da reta, uma
// linha de pontos (a spline do mapa, amostrada pela ponte), no espaço do diretor (X para a frente, Y para a direita,
// Z para cima).
//   - SEM CAMINHO (menos de 2 pontos distintos), vale a reta de sempre: Eixo = X, Lado = Y, altura 0.
//   - PROJETAR: o ponto mais perto no caminho, só no plano (a altura não conta), com o caminho seguindo reto antes
//     da entrada e depois do fim. O Eixo é o comprimento até ali; o Lado, a distância de lado, com sinal.
//   - PONTO: a volta, com a altura do caminho naquele Eixo. O "lado" muda de rumo aos poucos ao longo de cada
//     trecho (a normal de cada ponto é a média das duas pontas), para o lado de fora de uma curva não dar saltos.
//   - DIREÇÃO: o rumo do caminho entre dois pontos a uma janela de distância, para a câmera girar macio na curva.
//   - CONFERIR: o que o mapa não pode ter. Quina (o caminho precisa ser amostrado fino), curva mais fechada que a
//     meia largura do caminho (o lado de dentro se dobraria), ladeira íngreme, o caminho passando perto de si mesmo
//     (a conta pularia de um trecho para o outro), arena torta ou em ladeira (a luta pede chão reto e a câmera de
//     lado) e caminho mais curto que a fase.
#pragma once

#include "PDSEsquiva.h"
#include "PDSModoFoto.h"    // FPonto3

#include <vector>

namespace PDS
{
namespace Regras
{

constexpr float MeiaLarguraDoCaminho = 600.f;       // cm de cada lado: meia arena (9 m de fundo) e a folga da entrada
constexpr float JanelaDaDirecao = 600.f;            // cm para trás e para a frente, ao medir o rumo
constexpr float PassoMinimoDoCaminho = 1.f;         // cm: pontos mais perto que isto são o mesmo ponto
constexpr float GiroMaximoPorPonto = 15.f;          // graus: acima disso, é quina (falta amostrar a spline)
constexpr float InclinacaoMaximaDoCaminho = 35.f;   // graus: rampa e escada andáveis
constexpr float InclinacaoMaximaNaArena = 8.f;      // graus: a luta pede chão quase reto
constexpr float GiroMaximoNaArena = 30.f;           // graus entre a entrada e a saída da arena (a câmera é de lado)
constexpr float FolgaDoComprimento = 100.f;         // cm que o caminho pode ser mais curto que a fase
constexpr float PassoDaConferencia = 100.f;         // cm entre as amostras ao conferir as arenas

struct FNoCaminho
{
    float Eixo = 0.f;
    float Lado = 0.f;
    float Altura = 0.f;     // Z do caminho nesse Eixo (o chão de verdade a ponte acha no mapa)
};

class FCaminhoDaFase
{
public:
    // Os pontos em ordem, da entrada ao fim, no espaço do diretor. Os repetidos saem. Menos de 2: a reta.
    void Definir(const std::vector<FPonto3>& Novos);
    bool TemCaminho() const { return Pontos.size() >= 2; }
    // Comprimento no plano (0 sem caminho).
    float Comprimento() const { return TemCaminho() ? Acumulado.back() : 0.f; }

    FNoCaminho Projetar(FPonto3 P) const;
    FPonto3 Ponto(float Eixo, float Lado) const;
    // Unitária, no plano.
    FPlano Direcao(float Eixo, float Janela = JanelaDaDirecao) const;
    // Graus, como o Yaw da Unreal (0 = X, 90 = Y).
    float Rumo(float Eixo, float Janela = JanelaDaDirecao) const;

    const std::vector<FPonto3>& GetPontos() const { return Pontos; }
    const std::vector<float>& GetAcumulado() const { return Acumulado; }

private:
    int TrechoDe(float Eixo) const;
    FPlano NormalEm(int Trecho, float T) const;

    std::vector<FPonto3> Pontos;
    std::vector<float> Acumulado;   // Eixo de cada ponto
    std::vector<FPlano> Normais;    // para a direita, em cada ponto (média dos dois trechos)
};

enum class EProblemaDoCaminho
{
    Quina,              // Valor: graus do giro naquele ponto
    CurvaFechada,       // Valor: raio da curva, cm
    Ladeira,            // Valor: graus de inclinação
    PertoDeSi,          // Valor: cm entre os dois trechos; Eixo: o mais adiante dos dois
    ArenaTorta,         // Valor: graus de giro dentro da arena; Eixo: onde a onda tranca
    ArenaEmLadeira,     // Valor: graus de inclinação; Eixo: onde a onda tranca
    CaminhoCurto,       // Valor: cm que faltam
};

struct FProblemaDoCaminho
{
    EProblemaDoCaminho Tipo = EProblemaDoCaminho::Quina;
    float Eixo = 0.f;
    float Valor = 0.f;
};

const char* DescreverProblemaDoCaminho(EProblemaDoCaminho Tipo);

// Sem caminho, nada a conferir (a reta sempre serve). Ondas: onde cada uma tranca (a arena fica centrada ali, com
// LarguraDaArena, sem passar das pontas da fase).
std::vector<FProblemaDoCaminho> ConferirCaminho(const FCaminhoDaFase& Caminho, float ComprimentoDaFase,
                                                const std::vector<float>& Ondas,
                                                float MeiaLargura = MeiaLarguraDoCaminho);

} // namespace Regras
} // namespace PDS
