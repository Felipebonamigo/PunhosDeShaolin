// PUNHOS DE SHAOLIN — o aviso de golpe pelas costas (ver PDSAvisoDeGolpe.h).
#include "PDSAvisoDeGolpe.h"

#include <algorithm>
#include <cmath>

namespace PDS
{
namespace Regras
{

namespace
{
constexpr float Graus = 57.2957795f;

bool Normalizar(FPontoNoChao& P)
{
    const float Tamanho = std::sqrt(P.X * P.X + P.Y * P.Y);
    if (Tamanho < 1e-4f) return false;
    P.X /= Tamanho;
    P.Y /= Tamanho;
    return true;
}
}

bool MongeNaFaixaDoGolpe(FPontoNoChao Inimigo, FPontoNoChao FrenteDoInimigo, FPontoNoChao Monge, float Alcance,
    float Largura, bool DosDoisLados)
{
    if (!Normalizar(FrenteDoInimigo)) return false;
    const FPontoNoChao Relativo{Monge.X - Inimigo.X, Monge.Y - Inimigo.Y};
    const float AoLongo = Relativo.X * FrenteDoInimigo.X + Relativo.Y * FrenteDoInimigo.Y;
    // A direita de (x, y) é (-y, x), como na Unreal.
    const float DeLado = std::fabs(-Relativo.X * FrenteDoInimigo.Y + Relativo.Y * FrenteDoInimigo.X);
    const float Comprimento = Alcance + FolgaDoAviso;
    const float Atras = DosDoisLados ? Comprimento : RaioDoMongeNoAviso;
    return AoLongo >= -Atras && AoLongo <= Comprimento && DeLado <= Largura * 0.5f + RaioDoMongeNoAviso;
}

bool ProjetilVemNoMonge(FPontoNoChao Posicao, FPontoNoChao Velocidade, FPontoNoChao Monge, float RaioDoAcerto,
    float& Tempo)
{
    const float Rapidez2 = Velocidade.X * Velocidade.X + Velocidade.Y * Velocidade.Y;
    if (Rapidez2 < 1.f) return false;
    const FPontoNoChao Relativo{Monge.X - Posicao.X, Monge.Y - Posicao.Y};
    const float T = (Relativo.X * Velocidade.X + Relativo.Y * Velocidade.Y) / Rapidez2;
    if (T <= 0.f) return false;
    const float DX = Relativo.X - Velocidade.X * T;
    const float DY = Relativo.Y - Velocidade.Y * T;
    if (DX * DX + DY * DY > RaioDoAcerto * RaioDoAcerto) return false;
    Tempo = T;
    return true;
}

std::vector<FAvisoDeGolpe> AvisosDeGolpe(FPontoNoChao Posicao, FPontoNoChao Frente, FPontoNoChao FrenteDaCamera,
    const std::vector<FAmeaca>& Ameacas)
{
    std::vector<FAvisoDeGolpe> Avisos;
    if (!Normalizar(Frente) || !Normalizar(FrenteDaCamera)) return Avisos;
    // A direita da tela no chão: como na Unreal, olhando para +X a direita é +Y, então a direita de (x, y) é (-y, x).
    const FPontoNoChao DireitaDaCamera{-FrenteDaCamera.Y, FrenteDaCamera.X};
    const float CosDoCone = std::cos(ConeDaFrenteDoAviso / Graus);
    for (int I = 0; I < static_cast<int>(Ameacas.size()); ++I)
    {
        const FAmeaca& A = Ameacas[I];
        if (!A.ContraEsteMonge || A.PreparoRestante <= 0 || A.PreparoTotal <= 0) continue;
        FPontoNoChao Direcao{A.Posicao.X - Posicao.X, A.Posicao.Y - Posicao.Y};
        const float Distancia = std::sqrt(Direcao.X * Direcao.X + Direcao.Y * Direcao.Y);
        if (Distancia > A.Alcance + FolgaDoAviso) continue;
        if (!Normalizar(Direcao)) continue;     // em cima do monge: não há para onde apontar
        if (Direcao.X * Frente.X + Direcao.Y * Frente.Y >= CosDoCone) continue;    // na frente: ele vê
        FAvisoDeGolpe Aviso;
        Aviso.Ameaca = I;
        Aviso.Angulo = std::atan2(Direcao.X * DireitaDaCamera.X + Direcao.Y * DireitaDaCamera.Y,
            Direcao.X * FrenteDaCamera.X + Direcao.Y * FrenteDaCamera.Y) * Graus;
        Aviso.Urgencia = std::clamp(1.f - A.PreparoRestante / A.PreparoTotal, 0.f, 1.f);
        Avisos.push_back(Aviso);
    }
    std::stable_sort(Avisos.begin(), Avisos.end(),
        [](const FAvisoDeGolpe& A, const FAvisoDeGolpe& B) { return A.Urgencia > B.Urgencia; });
    if (static_cast<int>(Avisos.size()) > MaximoDeAvisos) Avisos.resize(MaximoDeAvisos);
    return Avisos;
}

} // namespace Regras
} // namespace PDS
