#include "PDSQuique.h"

#include <cmath>

namespace PDS
{
namespace Regras
{

void NovoVoo(FQuique& Q)
{
    Q = FQuique();
}

namespace
{
float Produto(FPlano A, FPlano B)
{
    return A.X * B.X + A.Y * B.Y;
}

FPlano Normalizada(FPlano N)
{
    const float Tamanho = std::sqrt(N.X * N.X + N.Y * N.Y);
    if (Tamanho <= 1e-4f) return FPlano{ 0.f, 0.f };
    return FPlano{ N.X / Tamanho, N.Y / Tamanho };
}
} // namespace

bool QuicaNaParede(const FQuique& Q, FPlano Velocidade, FPlano NormalDaParede)
{
    if (Q.ParedeNesteVoo) return false;
    const FPlano N = Normalizada(NormalDaParede);
    if (N.X == 0.f && N.Y == 0.f) return false;
    return -Produto(Velocidade, N) >= VelocidadeParaQuicar;
}

FPlano VelocidadeDepoisDaParede(FPlano Velocidade, FPlano NormalDaParede)
{
    const FPlano N = Normalizada(NormalDaParede);
    const float ContraAParede = Produto(Velocidade, N);   // negativo: indo para a parede
    const FPlano AoLongo{ Velocidade.X - ContraAParede * N.X, Velocidade.Y - ContraAParede * N.Y };
    const float Volta = std::fabs(ContraAParede) * RetornoDaParede;
    return FPlano{ AoLongo.X * AtritoDaParede + N.X * Volta, AoLongo.Y * AtritoDaParede + N.Y * Volta };
}

FAcertoEntrada AcertoDaParede(FQuique& Q)
{
    Q.ParedeNesteVoo = true;
    FAcertoEntrada E;
    E.Dano = DanoDaParede;
    E.Lanca = SubidaDaParede;
    E.IgnoraDefesa = true;
    E.Natureza = ENatureza::Pancada;
    return E;
}

bool CravaNoChao(const FQuique& DoAlvo, bool AtacanteNoAr, bool GolpeDerruba, bool AlvoNoAr)
{
    return AtacanteNoAr && GolpeDerruba && AlvoNoAr && !DoAlvo.ChaoNesteVoo && !DoAlvo.VaiQuicarNoChao;
}

bool QuicarAoTocarOChao(FQuique& Q)
{
    if (!Q.VaiQuicarNoChao) return false;
    Q.VaiQuicarNoChao = false;
    Q.ChaoNesteVoo = true;
    return true;
}

FAcertoEntrada AcertoDoQuiqueNoChao()
{
    FAcertoEntrada E;
    E.Dano = DanoDoQuiqueNoChao;
    E.Lanca = SubidaDoQuiqueNoChao;
    E.Recuo = 150.f;
    E.IgnoraDefesa = true;
    E.Natureza = ENatureza::Pancada;
    return E;
}

} // namespace Regras
} // namespace PDS
