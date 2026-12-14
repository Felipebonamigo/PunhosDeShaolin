// PUNHOS DE SHAOLIN — o caminho da fase. Ver PDSCaminhoDaFase.h.
#include "PDSCaminhoDaFase.h"

#include "PDSFase.h"    // LarguraDaArena

#include <algorithm>
#include <cmath>

namespace PDS
{
namespace Regras
{

namespace
{
// Nomes próprios: no unity build da Unreal os .cpp se juntam, e os namespaces anônimos também.
constexpr float GrausPorRadianoDoCaminho = 57.2957795f;

float CaminhoTamanho(float X, float Y)
{
    return std::sqrt(X * X + Y * Y);
}

FPlano CaminhoNormalizado(FPlano V)
{
    const float Tamanho = CaminhoTamanho(V.X, V.Y);
    return Tamanho > 1e-6f ? FPlano{ V.X / Tamanho, V.Y / Tamanho } : FPlano{ 0.f, 0.f };
}

bool CaminhoNulo(FPlano V)
{
    return V.X == 0.f && V.Y == 0.f;
}

// Para a direita de quem anda na direção D (X para a frente, Y para a direita).
FPlano CaminhoDireitaDe(FPlano D)
{
    return FPlano{ -D.Y, D.X };
}

FPlano CaminhoDirecaoDoTrecho(const std::vector<FPonto3>& Pontos, int I)
{
    return CaminhoNormalizado(FPlano{ Pontos[I + 1].X - Pontos[I].X, Pontos[I + 1].Y - Pontos[I].Y });
}

// Graus entre duas direções unitárias (0 a 180).
float GiroEntre(FPlano A, FPlano B)
{
    const float Cosseno = std::clamp(A.X * B.X + A.Y * B.Y, -1.f, 1.f);
    return std::acos(Cosseno) * GrausPorRadianoDoCaminho;
}

// Do ponto P ao trecho A-B, no plano.
float DistanciaAoTrecho(const FPonto3& P, const FPonto3& A, const FPonto3& B)
{
    const float Dx = B.X - A.X;
    const float Dy = B.Y - A.Y;
    const float Tamanho2 = Dx * Dx + Dy * Dy;
    const float T = Tamanho2 > 0.f ? std::clamp(((P.X - A.X) * Dx + (P.Y - A.Y) * Dy) / Tamanho2, 0.f, 1.f) : 0.f;
    return CaminhoTamanho(P.X - (A.X + Dx * T), P.Y - (A.Y + Dy * T));
}

// Um problema que continua no ponto seguinte não vira outro: o mesmo, com o pior valor.
void AnotarProblema(std::vector<FProblemaDoCaminho>& Problemas, int& Aberto, EProblemaDoCaminho Tipo, float Eixo,
                    float Valor, bool bPiorEhMenor)
{
    if (Aberto >= 0)
    {
        float& Antes = Problemas[Aberto].Valor;
        Antes = bPiorEhMenor ? std::min(Antes, Valor) : std::max(Antes, Valor);
        return;
    }
    Aberto = static_cast<int>(Problemas.size());
    Problemas.push_back(FProblemaDoCaminho{ Tipo, Eixo, Valor });
}
} // namespace

void FCaminhoDaFase::Definir(const std::vector<FPonto3>& Novos)
{
    Pontos.clear();
    Acumulado.clear();
    Normais.clear();
    for (const FPonto3& P : Novos)
    {
        if (!Pontos.empty() && CaminhoTamanho(P.X - Pontos.back().X, P.Y - Pontos.back().Y) < PassoMinimoDoCaminho)
        {
            continue;
        }
        Pontos.push_back(P);
    }
    if (Pontos.size() < 2)
    {
        Pontos.clear();
        return;
    }
    const int Quantos = static_cast<int>(Pontos.size());
    Acumulado.push_back(0.f);
    for (int I = 1; I < Quantos; ++I)
    {
        Acumulado.push_back(Acumulado.back() + CaminhoTamanho(Pontos[I].X - Pontos[I - 1].X, Pontos[I].Y - Pontos[I - 1].Y));
    }
    // A direita de cada ponto: a média das direções dos dois trechos que se encontram nele.
    for (int I = 0; I < Quantos; ++I)
    {
        FPlano Soma{ 0.f, 0.f };
        if (I > 0)
        {
            const FPlano D = CaminhoDirecaoDoTrecho(Pontos, I - 1);
            Soma.X += D.X;
            Soma.Y += D.Y;
        }
        if (I + 1 < Quantos)
        {
            const FPlano D = CaminhoDirecaoDoTrecho(Pontos, I);
            Soma.X += D.X;
            Soma.Y += D.Y;
        }
        FPlano Direcao = CaminhoNormalizado(Soma);
        if (CaminhoNulo(Direcao))
        {
            // Volta de 180 graus num ponto só (a conferência acusa a quina): fica a direção do trecho que chega.
            Direcao = CaminhoDirecaoDoTrecho(Pontos, I > 0 ? I - 1 : I);
        }
        Normais.push_back(CaminhoDireitaDe(Direcao));
    }
}

int FCaminhoDaFase::TrechoDe(float Eixo) const
{
    const int Ultimo = static_cast<int>(Pontos.size()) - 2;
    const int I = static_cast<int>(std::upper_bound(Acumulado.begin(), Acumulado.end(), Eixo) - Acumulado.begin()) - 1;
    return std::clamp(I, 0, Ultimo);
}

FPlano FCaminhoDaFase::NormalEm(int Trecho, float T) const
{
    const FPlano A = Normais[Trecho];
    const FPlano B = Normais[Trecho + 1];
    const FPlano N = CaminhoNormalizado(FPlano{ A.X + (B.X - A.X) * T, A.Y + (B.Y - A.Y) * T });
    return CaminhoNulo(N) ? CaminhoDireitaDe(CaminhoDirecaoDoTrecho(Pontos, Trecho)) : N;
}

FNoCaminho FCaminhoDaFase::Projetar(FPonto3 P) const
{
    if (!TemCaminho())
    {
        return FNoCaminho{ P.X, P.Y, 0.f };
    }
    const int Ultimo = static_cast<int>(Pontos.size()) - 2;
    float MelhorDistancia2 = -1.f;
    int MelhorTrecho = 0;
    float MelhorT = 0.f;
    for (int I = 0; I <= Ultimo; ++I)
    {
        const FPonto3& A = Pontos[I];
        const FPonto3& B = Pontos[I + 1];
        const float Dx = B.X - A.X;
        const float Dy = B.Y - A.Y;
        float T = ((P.X - A.X) * Dx + (P.Y - A.Y) * Dy) / (Dx * Dx + Dy * Dy);
        // Antes da entrada e depois do fim, o caminho segue reto: só os trechos das pontas passam delas.
        if (I > 0)
        {
            T = std::max(T, 0.f);
        }
        if (I < Ultimo)
        {
            T = std::min(T, 1.f);
        }
        const float Ex = P.X - (A.X + Dx * T);
        const float Ey = P.Y - (A.Y + Dy * T);
        const float Distancia2 = Ex * Ex + Ey * Ey;
        if (MelhorDistancia2 < 0.f || Distancia2 < MelhorDistancia2)
        {
            MelhorDistancia2 = Distancia2;
            MelhorTrecho = I;
            MelhorT = T;
        }
    }
    const FPonto3& A = Pontos[MelhorTrecho];
    const FPonto3& B = Pontos[MelhorTrecho + 1];
    const float TDentro = std::clamp(MelhorT, 0.f, 1.f);
    const FPlano N = NormalEm(MelhorTrecho, TDentro);
    const float Qx = A.X + (B.X - A.X) * MelhorT;
    const float Qy = A.Y + (B.Y - A.Y) * MelhorT;
    FNoCaminho No;
    No.Eixo = Acumulado[MelhorTrecho] + (Acumulado[MelhorTrecho + 1] - Acumulado[MelhorTrecho]) * MelhorT;
    No.Lado = (P.X - Qx) * N.X + (P.Y - Qy) * N.Y;
    No.Altura = A.Z + (B.Z - A.Z) * TDentro;
    return No;
}

FPonto3 FCaminhoDaFase::Ponto(float Eixo, float Lado) const
{
    if (!TemCaminho())
    {
        return FPonto3{ Eixo, Lado, 0.f };
    }
    const int I = TrechoDe(Eixo);
    const FPonto3& A = Pontos[I];
    const FPonto3& B = Pontos[I + 1];
    // Os trechos têm pelo menos PassoMinimoDoCaminho: a divisão é segura.
    const float T = (Eixo - Acumulado[I]) / (Acumulado[I + 1] - Acumulado[I]);
    const float TDentro = std::clamp(T, 0.f, 1.f);
    const FPlano N = NormalEm(I, TDentro);
    return FPonto3{ A.X + (B.X - A.X) * T + N.X * Lado, A.Y + (B.Y - A.Y) * T + N.Y * Lado,
                    A.Z + (B.Z - A.Z) * TDentro };
}

FPlano FCaminhoDaFase::Direcao(float Eixo, float Janela) const
{
    if (!TemCaminho())
    {
        return FPlano{ 1.f, 0.f };
    }
    const FPonto3 Atras = Ponto(Eixo - Janela, 0.f);
    const FPonto3 Frente = Ponto(Eixo + Janela, 0.f);
    const FPlano D = CaminhoNormalizado(FPlano{ Frente.X - Atras.X, Frente.Y - Atras.Y });
    return CaminhoNulo(D) ? CaminhoDirecaoDoTrecho(Pontos, TrechoDe(Eixo)) : D;
}

float FCaminhoDaFase::Rumo(float Eixo, float Janela) const
{
    const FPlano D = Direcao(Eixo, Janela);
    return std::atan2(D.Y, D.X) * GrausPorRadianoDoCaminho;
}

const char* DescreverProblemaDoCaminho(EProblemaDoCaminho Tipo)
{
    switch (Tipo)
    {
    case EProblemaDoCaminho::Quina: return "quina: o caminho gira demais num ponto só (amostre a spline mais fino)";
    case EProblemaDoCaminho::CurvaFechada: return "curva mais fechada que a meia largura do caminho";
    case EProblemaDoCaminho::Ladeira: return "subida ou descida íngreme demais para andar";
    case EProblemaDoCaminho::PertoDeSi: return "o caminho passa perto de si mesmo (a conta pularia de um trecho ao outro)";
    case EProblemaDoCaminho::ArenaTorta: return "a arena da onda faz curva demais para a câmera de lado";
    case EProblemaDoCaminho::ArenaEmLadeira: return "a arena da onda está em ladeira (a luta pede chão quase reto)";
    case EProblemaDoCaminho::CaminhoCurto: return "o caminho é mais curto que a fase";
    }
    return "problema no caminho";
}

std::vector<FProblemaDoCaminho> ConferirCaminho(const FCaminhoDaFase& Caminho, float ComprimentoDaFase,
                                                const std::vector<float>& Ondas, float MeiaLargura)
{
    std::vector<FProblemaDoCaminho> Problemas;
    if (!Caminho.TemCaminho())
    {
        return Problemas;
    }
    const std::vector<FPonto3>& P = Caminho.GetPontos();
    const std::vector<float>& Eixo = Caminho.GetAcumulado();
    const int Quantos = static_cast<int>(P.size());

    // Quina e curva fechada, nos pontos de dentro.
    int Quina = -1;
    int Curva = -1;
    for (int I = 1; I + 1 < Quantos; ++I)
    {
        const float Giro = GiroEntre(CaminhoDirecaoDoTrecho(P, I - 1), CaminhoDirecaoDoTrecho(P, I));
        if (Giro > GiroMaximoPorPonto)
        {
            AnotarProblema(Problemas, Quina, EProblemaDoCaminho::Quina, Eixo[I], Giro, false);
        }
        else
        {
            Quina = -1;
        }
        // O raio: o comprimento em volta do ponto pelo giro (num arco amostrado, quase o raio de verdade).
        const float Raio = Giro > 0.01f ? 0.5f * (Eixo[I + 1] - Eixo[I - 1]) / (Giro / GrausPorRadianoDoCaminho) : 1e9f;
        if (Giro <= GiroMaximoPorPonto && Raio < MeiaLargura)
        {
            AnotarProblema(Problemas, Curva, EProblemaDoCaminho::CurvaFechada, Eixo[I], Raio, true);
        }
        else
        {
            Curva = -1;
        }
    }

    // Ladeira, em cada trecho.
    int Ladeira = -1;
    for (int I = 0; I + 1 < Quantos; ++I)
    {
        const float Graus = std::atan2(std::fabs(P[I + 1].Z - P[I].Z), Eixo[I + 1] - Eixo[I]) * GrausPorRadianoDoCaminho;
        if (Graus > InclinacaoMaximaDoCaminho)
        {
            AnotarProblema(Problemas, Ladeira, EProblemaDoCaminho::Ladeira, Eixo[I], Graus, false);
        }
        else
        {
            Ladeira = -1;
        }
    }

    // Perto de si: um ponto a menos de duas meias larguras de um trecho bem atrás no caminho. Uma volta de 180
    // graus com o raio mínimo deixa os dois lados a exatamente duas meias larguras: não acusa.
    int Perto = -1;
    for (int J = 0; J < Quantos; ++J)
    {
        float Menor = -1.f;
        for (int I = 0; I + 1 < Quantos && Eixo[J] - Eixo[I + 1] > 4.f * MeiaLargura; ++I)
        {
            const float D = DistanciaAoTrecho(P[J], P[I], P[I + 1]);
            Menor = Menor < 0.f ? D : std::min(Menor, D);
        }
        if (Menor >= 0.f && Menor < 2.f * MeiaLargura)
        {
            AnotarProblema(Problemas, Perto, EProblemaDoCaminho::PertoDeSi, Eixo[J], Menor, true);
        }
        else
        {
            Perto = -1;
        }
    }

    // As arenas: centradas onde a onda tranca, sem passar das pontas da fase.
    const float Meia = LarguraDaArena * 0.5f;
    for (const float Onda : Ondas)
    {
        const float Centro = ComprimentoDaFase > LarguraDaArena ? std::clamp(Onda, Meia, ComprimentoDaFase - Meia) : Onda;
        const float Inicio = Centro - Meia;
        const FPlano Entrada = Caminho.Direcao(Inicio, PassoDaConferencia);
        float PiorGiro = 0.f;
        float PiorLadeira = 0.f;
        FPonto3 Antes = Caminho.Ponto(Inicio, 0.f);
        for (float S = Inicio + PassoDaConferencia; S <= Centro + Meia + 0.5f; S += PassoDaConferencia)
        {
            PiorGiro = std::max(PiorGiro, GiroEntre(Entrada, Caminho.Direcao(S, PassoDaConferencia)));
            const FPonto3 Agora = Caminho.Ponto(S, 0.f);
            PiorLadeira = std::max(PiorLadeira, std::atan2(std::fabs(Agora.Z - Antes.Z), PassoDaConferencia) * GrausPorRadianoDoCaminho);
            Antes = Agora;
        }
        if (PiorGiro > GiroMaximoNaArena)
        {
            Problemas.push_back(FProblemaDoCaminho{ EProblemaDoCaminho::ArenaTorta, Onda, PiorGiro });
        }
        if (PiorLadeira > InclinacaoMaximaNaArena)
        {
            Problemas.push_back(FProblemaDoCaminho{ EProblemaDoCaminho::ArenaEmLadeira, Onda, PiorLadeira });
        }
    }

    if (Caminho.Comprimento() < ComprimentoDaFase - FolgaDoComprimento)
    {
        Problemas.push_back(FProblemaDoCaminho{ EProblemaDoCaminho::CaminhoCurto, Caminho.Comprimento(),
                                                ComprimentoDaFase - Caminho.Comprimento() });
    }
    return Problemas;
}

} // namespace Regras
} // namespace PDS
