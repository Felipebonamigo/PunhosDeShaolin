// PUNHOS DE SHAOLIN — a câmera de todos. Ver PDSCamera.h.
#include "PDSCamera.h"

#include <algorithm>
#include <cmath>

namespace PDS
{
namespace Regras
{
namespace
{
struct FVetorDaMira
{
    float Eixo, Lado, Alto;
};

float Vezes(const FVetorDaMira& A, const FVetorDaMira& B)
{
    return A.Eixo * B.Eixo + A.Lado * B.Lado + A.Alto * B.Alto;
}

// Para onde a câmera olha, a direita e o alto da imagem, contados na fase (de lado, ela olha para o Lado negativo).
struct FMira
{
    FVetorDaMira Frente, Direita, Cima;

    explicit FMira(const FEnquadramento& E)
    {
        const float G = E.Giro / 57.29578f;
        const float I = std::max(-80.f, std::min(-5.f, E.Base + E.Inclinacao)) / 57.29578f;
        Frente = { std::cos(I) * std::sin(G), -std::cos(I) * std::cos(G), std::sin(I) };
        Direita = { std::cos(G), std::sin(G), 0.f };
        Cima = { -std::sin(I) * std::sin(G), std::sin(I) * std::cos(G), std::cos(I) };
    }
};

constexpr float MeiaAlturaPorDistancia = MeiaLarguraPorDistancia / AspectoDaCamera;

// A distância em que todos cabem de corpo inteiro, com a margem, na imagem que olha para o Alvo.
float DistanciaQueCabe(const std::vector<FNoChao>& Vivos, const FEnquadramento& Alvo)
{
    const FMira Mira(Alvo);
    float Cabe = 0;
    for (const FNoChao& P : Vivos)
    {
        for (const float Alto : { 0.f, AlturaDoMonge })
        {
            const FVetorDaMira De = { P.Eixo - Alvo.Eixo, P.Lado - Alvo.Lado, Alto - AlturaDoOlhar };
            const float NaAltura = Vezes(De, Mira.Cima);
            const float Largura = (std::fabs(Vezes(De, Mira.Direita)) + MargemNaTela) / MeiaLarguraPorDistancia;
            const float Altura = std::max(NaAltura / TetoNaImagem, -NaAltura / ChaoNaImagem) / MeiaAlturaPorDistancia;
            Cabe = std::max(Cabe, std::max(Largura, Altura) - Vezes(De, Mira.Frente));
        }
    }
    return std::min(RecuoDeEmergencia, Cabe);
}

// Olha para o ponto que deixa o grupo no meio da imagem (e não no meio do chão: quem está perto da câmera ocupa mais).
void CentrarNoGrupo(const std::vector<FNoChao>& Vivos, FEnquadramento& Alvo)
{
    const FMira Mira(Alvo);
    // De cada borda da imagem, o monge que mais a empurra, com a câmera na origem da fundura.
    constexpr float Muito = 1e9f;
    const float Teto = MeiaAlturaPorDistancia * TetoNaImagem, Chao = MeiaAlturaPorDistancia * ChaoNaImagem;
    float Direita = -Muito, Esquerda = Muito, DeCima = -Muito, DeBaixo = Muito;
    for (const FNoChao& P : Vivos)
    {
        for (const float Alto : { 0.f, AlturaDoMonge })
        {
            const FVetorDaMira Onde = { P.Eixo, P.Lado, Alto };
            const float Fundura = Vezes(Onde, Mira.Frente), X = Vezes(Onde, Mira.Direita), Y = Vezes(Onde, Mira.Cima);
            Direita = std::max(Direita, X + MargemNaTela - MeiaLarguraPorDistancia * Fundura);
            Esquerda = std::min(Esquerda, X - MargemNaTela + MeiaLarguraPorDistancia * Fundura);
            DeCima = std::max(DeCima, Y - Teto * Fundura);
            DeBaixo = std::min(DeBaixo, Y + Chao * Fundura);
        }
    }
    const float Fundo = std::min((Esquerda - Direita) / (2.f * MeiaLarguraPorDistancia), (DeBaixo - DeCima) / (Teto + Chao));
    const float X = (Direita + Esquerda) * 0.5f, Y = (DeCima + Teto * Fundo + DeBaixo - Chao * Fundo) * 0.5f;
    const FVetorDaMira Camera = { Mira.Frente.Eixo * Fundo + Mira.Direita.Eixo * X + Mira.Cima.Eixo * Y,
                             Mira.Frente.Lado * Fundo + Mira.Direita.Lado * X + Mira.Cima.Lado * Y,
                             Mira.Frente.Alto * Fundo + Mira.Cima.Alto * Y };
    // O ponto olhado é onde a linha do olhar passa na altura do peito.
    const float Ate = (AlturaDoOlhar - Camera.Alto) / Mira.Frente.Alto;
    Alvo.Eixo = Camera.Eixo + Mira.Frente.Eixo * Ate;
    Alvo.Lado = Camera.Lado + Mira.Frente.Lado * Ate;
}
} // namespace

FEnquadramento EnquadrarGrupo(const std::vector<FNoChao>& Vivos, const FEstadoDaFase& Estado, float Comprimento,
                              const FEnquadramento& Atual, const std::vector<FNoChao>& Inimigos, float Passeio)
{
    if (Vivos.empty()) return Atual;
    float MinEixo = Vivos.front().Eixo, MaxEixo = MinEixo, MinLado = Vivos.front().Lado, MaxLado = MinLado;
    for (const FNoChao& P : Vivos)
    {
        MinEixo = std::min(MinEixo, P.Eixo);
        MaxEixo = std::max(MaxEixo, P.Eixo);
        MinLado = std::min(MinLado, P.Lado);
        MaxLado = std::max(MaxLado, P.Lado);
    }
    const bool Grupo = Vivos.size() > 1;
    const float Peso = Estado.Travado ? 0.f : std::max(0.f, std::min(1.f, Passeio));
    FEnquadramento Alvo;
    Alvo.Base = Atual.Base;
    float Minima = DistanciaMinimaNaArena;
    if (Grupo)
    {
        // O mesmo ângulo andando e na luta solta; a arena trancada é que o leva para o lado.
        Alvo.Giro = GiroDoGrupo * std::min(1.f, Peso / PasseioNaLutaSolta);
        Alvo.Inclinacao = InclinacaoDoGrupo - Alvo.Base;
        CentrarNoGrupo(Vivos, Alvo);
        if (!Estado.Travado) Minima = DistanciaMinimaDoGrupo;
    }
    else
    {
        Alvo.Giro = GiroNoPasseio * Peso;
        Alvo.Inclinacao = Estado.Travado ? InclinacaoNaArena : InclinacaoNoPasseio * Peso;
        Alvo.Eixo = Vivos.front().Eixo;
        Alvo.Lado = Vivos.front().Lado * 0.5f;
        if (!Estado.Travado) Minima = DistanciaMinimaDaCamera + (DistanciaNoPasseio - DistanciaMinimaDaCamera) * Peso;
    }
    float Pedida = Minima;
    if (!Estado.Travado)
    {
        // Olha adiante só o que sobra na imagem (espalhados, o olhar encolhe até zero).
        const float Sobra = Grupo ? (Minima - DistanciaQueCabe(Vivos, Alvo)) * MeiaLarguraPorDistancia : OlharAdiante;
        Alvo.Eixo = std::max(0.f, std::min(Comprimento, Alvo.Eixo + std::max(0.f, std::min(OlharAdiante, Sobra))));
    }
    else
    {
        Alvo.Eixo = std::max(Estado.CentroDaArena - FolgaNaArena, std::min(Estado.CentroDaArena + FolgaNaArena, Alvo.Eixo));
        // O cerco entra no quadro (os inimigos da arena, não os que ainda vêm de longe), com peso menor que o do grupo.
        const float Nosso = std::max(MaxEixo - MinEixo, (MaxLado - MinLado) * PesoDoLado);
        for (const FNoChao& I : Inimigos)
        {
            if (std::fabs(I.Eixo - Estado.CentroDaArena) > FolgaNaArena + InimigoAlemDaArena) continue;
            MinEixo = std::min(MinEixo, I.Eixo);
            MaxEixo = std::max(MaxEixo, I.Eixo);
            MinLado = std::min(MinLado, I.Lado);
            MaxLado = std::max(MaxLado, I.Lado);
        }
        const float ComInimigos = std::max(MaxEixo - MinEixo, (MaxLado - MinLado) * PesoDoLado);
        const float Espalhamento = Nosso + std::max(0.f, ComInimigos - Nosso) * PesoDosInimigos;
        Pedida = std::min(DistanciaMaximaNaArena, Minima + std::max(0.f, Espalhamento - EspalhamentoSemAfastar) * AfastamentoPorCm);
    }
    Alvo.Caber = DistanciaQueCabe(Vivos, Alvo);
    Alvo.Distancia = std::max(Pedida, Alvo.Caber);
    Alvo.Folga = Alvo.Distancia - Minima;
    return Alvo;
}

float PesoDoTrecho(const FTrechoDaCamera& Trecho, float Eixo)
{
    const float Inicio = std::min(Trecho.Inicio, Trecho.Fim);
    const float Fim = std::max(Trecho.Inicio, Trecho.Fim);
    // A mistura fica metade para fora e metade para dentro da borda.
    const float Meia = TransicaoDoTrecho * 0.5f;
    const float Entrando = (Eixo - (Inicio - Meia)) / TransicaoDoTrecho;
    const float Saindo = ((Fim + Meia) - Eixo) / TransicaoDoTrecho;
    return std::max(0.f, std::min(1.f, std::min(Entrando, Saindo)));
}

FEnquadramento AplicarTrechos(const FEnquadramento& Alvo, const std::vector<FTrechoDaCamera>& Trechos, bool NaArena,
                              const std::vector<FNoChao>& Vivos)
{
    float Peso = 0, Distancia = 0, Inclinacao = 0, Lado = 0, Giro = 0;
    // Quanto do passeio está valendo: cai na luta e com o grupo espalhado.
    const float NoPasseio = std::max(0.f, std::min(1.f, Alvo.Giro / GiroNoPasseio));
    for (const FTrechoDaCamera& T : Trechos)
    {
        const float P = PesoDoTrecho(T, Alvo.Eixo);
        if (P <= 0.f) continue;
        Peso += P;
        Distancia += (NaArena ? 0.f : T.DistanciaExtra) * P;
        Inclinacao += T.InclinacaoExtra * P;
        Lado += T.LadoExtra * P;
        Giro += (NaArena ? 0.f : T.GiroExtra > GiroNoPasseio ? T.GiroExtra * NoPasseio : T.GiroExtra) * P;
    }
    FEnquadramento Novo = Alvo;
    if (Peso <= 0.f) return Novo;
    // Dois trechos encostados: a média (sem somar os dois na emenda).
    const float Divisor = std::max(1.f, Peso);
    Novo.Inclinacao = Alvo.Inclinacao + Inclinacao / Divisor;
    Novo.Lado = Alvo.Lado + Lado / Divisor;
    // O passeio já vira a câmera para a frente: vale o que vira mais, sem somar.
    Novo.Giro = std::max(Alvo.Giro, Giro / Divisor);
    float AcimaDoTeto = 0;
    for (const FTrechoDaCamera& T : Trechos) AcimaDoTeto += std::max(0.f, Novo.Giro - T.GiroMaximo) * PesoDoTrecho(T, Alvo.Eixo);
    Novo.Giro -= AcimaDoTeto / Divisor;
    if (!Vivos.empty()) Novo.Caber = DistanciaQueCabe(Vivos, Novo);
    const float DoLugar = NaArena ? Alvo.Distancia : Alvo.Distancia - Alvo.Folga + Distancia / Divisor;
    Novo.Distancia = std::max(std::max(DistanciaMinimaAbsoluta, Novo.Caber), DoLugar);
    return Novo;
}

void AvancarPasseio(float& Peso, float& Espera, float Meta, float Dt)
{
    if (Meta < Peso)
    {
        Peso = std::max(Meta, Peso - RapidezDeAbrir * Dt);
        Espera = EsperaDoPasseio;
    }
    else if (Espera > 0.f)
    {
        Espera -= Dt;
    }
    else
    {
        Peso = std::min(Meta, Peso + RapidezDeFechar * Dt);
    }
}

float CampoDeVisaoNaTela(float Aspecto)
{
    if (!(Aspecto > AspectoDaCamera)) return CampoDeVisaoDaCamera;
    const float MeiaAltura = MeiaLarguraPorDistancia / AspectoDaCamera;
    return 2.f * std::atan(MeiaAltura * Aspecto) * 57.29578f;
}

FEnquadramento SuavizarCamera(const FEnquadramento& Atual, const FEnquadramento& Alvo, float Dt)
{
    const float K = 1.f - std::exp(-RapidezDaCamera * std::max(0.f, Dt));
    FEnquadramento Novo;
    Novo.Eixo = Atual.Eixo + (Alvo.Eixo - Atual.Eixo) * K;
    Novo.Lado = Atual.Lado + (Alvo.Lado - Atual.Lado) * K;
    const float DeVolta = 1.f - std::exp(-RapidezDeChegarPerto * std::max(0.f, Dt));
    Novo.Distancia = Atual.Distancia + (Alvo.Distancia - Atual.Distancia) * (Alvo.Distancia < Atual.Distancia ? DeVolta : K);
    Novo.Inclinacao = Atual.Inclinacao + (Alvo.Inclinacao - Atual.Inclinacao) * K;
    Novo.Giro = Atual.Giro + (Alvo.Giro - Atual.Giro) * K;
    Novo.Caber = Alvo.Caber;
    Novo.Folga = Alvo.Folga;
    Novo.Base = Alvo.Base;
    return Novo;
}

FFocoNoPar FocarNoPar(const FNoChao& Meio, float Linha, const std::vector<FNoChao>& Outros, float Distancia, float Inclinacao,
    float Salto)
{
    FFocoNoPar Foco;
    const float Perto = DistanciaNoPar + std::max(0.f, Salto) * AfastarNoSalto;
    if (!Outros.empty())
    {
        FEnquadramento NoMeio;
        NoMeio.Eixo = Meio.Eixo;
        NoMeio.Lado = Meio.Lado;
        NoMeio.Inclinacao = Inclinacao - NoMeio.Base;
        Foco.Distancia = std::max(Perto, DistanciaQueCabe(Outros, NoMeio));
        Foco.Inclinacao = Inclinacao;
        Foco.Vale = Foco.Distancia < Distancia;
        return Foco;
    }
    Foco.Vale = true;
    Foco.Distancia = std::min(Perto, Distancia);
    Foco.Inclinacao = InclinacaoNoPar;
    // Tanto faz quem está de que lado: a linha se dobra para -90 a 90.
    const float Dobrada = Linha - 180.f * std::floor(Linha / 180.f + 0.5f);
    if (std::fabs(Dobrada) < LinhaDoPar) Foco.Giro = Dobrada < 0.f ? Dobrada + LinhaDoPar : Dobrada - LinhaDoPar;
    return Foco;
}

void LimitesNoGrupo(const std::vector<float>& OutrosNoEixo, float& Minimo, float& Maximo)
{
    if (OutrosNoEixo.empty()) return;
    const float MaisAtras = *std::min_element(OutrosNoEixo.begin(), OutrosNoEixo.end());
    const float MaisAdiante = *std::max_element(OutrosNoEixo.begin(), OutrosNoEixo.end());
    const float NovoMinimo = std::max(Minimo, MaisAdiante - SeparacaoMaxima);
    const float NovoMaximo = std::min(Maximo, MaisAtras + SeparacaoMaxima);
    // Se os outros já estão longe demais entre si (alguém acabou de renascer), não prende ninguém num vão vazio.
    if (NovoMinimo <= NovoMaximo)
    {
        Minimo = NovoMinimo;
        Maximo = NovoMaximo;
    }
}

float AvancoNaPassagem(float EixoDoUltimo, int InimigosVivos)
{
    return InimigosVivos > 0 ? 0.f : EixoDoUltimo;
}

FEnquadramento PassarEnquadramento(const FEnquadramento& Velho, const FNoChao& Olhar, float RumoVelho, float RumoNovo,
                                   float InclinacaoVelha, float InclinacaoNova)
{
    FEnquadramento Novo = Velho;
    Novo.Eixo = Olhar.Eixo;
    Novo.Lado = Olhar.Lado;
    Novo.Inclinacao = InclinacaoVelha + Velho.Inclinacao - InclinacaoNova;
    Novo.Base = InclinacaoNova;
    const float Giro = RumoVelho + Velho.Giro - RumoNovo;
    Novo.Giro = Giro - 360.f * std::floor((Giro + 180.f) / 360.f);
    return Novo;
}

float EixoDeEntrada(const std::vector<FNoChao>& Vivos, const FEstadoDaFase& Estado, float Comprimento)
{
    float Minimo = 0, Maximo = 0;
    LimitesDoJogador(Estado, Comprimento, Minimo, Maximo);
    float Onde = Estado.Travado ? Estado.CentroDaArena : 0.f;
    if (!Vivos.empty())
    {
        float Soma = 0;
        for (const FNoChao& P : Vivos) Soma += P.Eixo;
        Onde = Soma / static_cast<float>(Vivos.size()) - EntradaAtrasDoGrupo;
    }
    return std::max(Minimo, std::min(Maximo, Onde));
}

} // namespace Regras
} // namespace PDS
