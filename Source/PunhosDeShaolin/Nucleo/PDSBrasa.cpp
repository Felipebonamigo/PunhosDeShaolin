// PUNHOS DE SHAOLIN — o Rastro de Brasa. Ver PDSBrasa.h.
#include "PDSBrasa.h"

#include "PDSFase.h"
#include "PDSIds.h"

#include <algorithm>
#include <cmath>

namespace PDS
{
namespace Regras
{

namespace
{

const FNumeroDaHabilidade* AcharNumero(const std::vector<FNumeroDaHabilidade>& Todos, const std::string& Habilidade,
    const std::string& Numero)
{
    for (const FNumeroDaHabilidade& N : Todos)
    {
        if (MesmoId(N.Habilidade, Habilidade) && MesmoId(N.Numero, Numero)) return &N;
    }
    return nullptr;
}

// Os pés estão no fogo do trecho entre A e B? (A igual a B: um ponto só.)
bool NoTrecho(const FPontoDeBrasa& A, const FPontoDeBrasa& B, float MeiaLargura, float X, float Y, float ZDosPes)
{
    const float DX = B.X - A.X, DY = B.Y - A.Y;
    const float Comprimento2 = DX * DX + DY * DY;
    const float T = Comprimento2 > 0.f ? std::min(1.f, std::max(0.f, ((X - A.X) * DX + (Y - A.Y) * DY) / Comprimento2)) : 0.f;
    const float PX = X - (A.X + DX * T), PY = Y - (A.Y + DY * T);
    const float Altura = ZDosPes - (A.Z + (B.Z - A.Z) * T);
    return PX * PX + PY * PY <= MeiaLargura * MeiaLargura && Altura <= BrasaAcimaDoChao && Altura >= -BrasaAbaixoDoChao;
}

} // namespace

std::vector<FNumeroDaHabilidade> LerNumerosDasHabilidades(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FNumeroDaHabilidade> Todos;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FNumeroDaHabilidade N;
        std::string Problema;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            if (Cabecalho[c] == "Habilidade") N.Habilidade = V;
            else if (Cabecalho[c] == "Numero") N.Numero = V;
            else if (Cabecalho[c] == "Valor" && !LerNumeroDoCsv(V, N.Valor)) Problema = "número ilegível";
        }
        if (Problema.empty() && (N.Habilidade.empty() || N.Numero.empty())) Problema = "faltam a habilidade ou o nome do número";
        if (Problema.empty() && AcharNumero(Todos, N.Habilidade, N.Numero)) Problema = "repetido: " + N.Habilidade + ", " + N.Numero;
        if (!Problema.empty())
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + Problema);
            continue;
        }
        Todos.push_back(N);
    }
    return Todos;
}

float NumeroDaHabilidade(const std::vector<FNumeroDaHabilidade>& Todos, const std::string& Habilidade,
    const std::string& Numero, float Padrao)
{
    const FNumeroDaHabilidade* N = AcharNumero(Todos, Habilidade, Numero);
    return N ? N->Valor : Padrao;
}

FNumerosDaBrasa NumerosDaBrasa(const std::vector<FNumeroDaHabilidade>& Todos)
{
    const std::string Id = "rastroDeBrasa";
    FNumerosDaBrasa N;
    N.Duracao = NumeroDaHabilidade(Todos, Id, "duracao", N.Duracao);
    N.MeiaLargura = NumeroDaHabilidade(Todos, Id, "meiaLargura", N.MeiaLargura);
    N.Alcance = NumeroDaHabilidade(Todos, Id, "alcance", N.Alcance);
    // Os dois que travariam o jogo se viessem zerados: pontos sem fim e uma queimadura por quadro.
    N.Entre = std::max(10.f, NumeroDaHabilidade(Todos, Id, "entre", N.Entre));
    N.Cada = std::max(0.1f, NumeroDaHabilidade(Todos, Id, "cada", N.Cada));
    N.Dano = NumeroDaHabilidade(Todos, Id, "dano", N.Dano);
    N.Descanso = NumeroDaHabilidade(Todos, Id, "descanso", N.Descanso);
    return N;
}

int PassarOFogo(FRastroDeBrasa& Rastro, const FNumerosDaBrasa& N, float X, float Y, float Z, bool TemChao)
{
    const float DX = X - Rastro.X, DY = Y - Rastro.Y, DZ = Z - Rastro.Z;
    const float Passo = Rastro.Comecou ? std::sqrt(DX * DX + DY * DY) : 0.f;
    int Novos = 0;
    const auto Cair = [&](float PX, float PY, float PZ, bool Ligado)
    {
        FPontoDeBrasa P;
        P.X = PX;
        P.Y = PY;
        P.Z = PZ;
        P.Resta = N.Duracao;
        P.LigadoAoAnterior = Ligado;
        Rastro.Pontos.push_back(P);
        ++Novos;
    };

    if (TemChao && !Rastro.TinhaChao)
    {
        // O começo, ou o outro lado de um vão: recomeça aqui, sem ligar ao que ficou para trás.
        Rastro.DesdeOUltimo = 0.f;
        if (Rastro.Percorrido + Passo <= N.Alcance) Cair(X, Y, Z, false);
    }
    else if (TemChao && Passo > 0.f)
    {
        float Ate = N.Entre - Rastro.DesdeOUltimo;
        for (; Ate <= Passo && Rastro.Percorrido + Ate <= N.Alcance; Ate += N.Entre)
        {
            const float T = Ate / Passo;
            Cair(Rastro.X + DX * T, Rastro.Y + DY * T, Rastro.Z + DZ * T, !Rastro.Pontos.empty());
        }
        Rastro.DesdeOUltimo = Passo - (Ate - N.Entre);
    }
    Rastro.X = X;
    Rastro.Y = Y;
    Rastro.Z = Z;
    Rastro.Percorrido += Passo;
    Rastro.Comecou = true;
    Rastro.TinhaChao = TemChao;
    return Novos;
}

void AvancarBrasa(FRastroDeBrasa& Rastro, float Dt)
{
    for (FPontoDeBrasa& P : Rastro.Pontos) P.Resta = std::max(0.f, P.Resta - Dt);
}

bool NaBrasa(const FRastroDeBrasa& Rastro, const FNumerosDaBrasa& N, float X, float Y, float ZDosPes)
{
    for (size_t i = 0; i < Rastro.Pontos.size(); ++i)
    {
        const FPontoDeBrasa& P = Rastro.Pontos[i];
        if (P.Resta <= 0.f) continue;
        const bool bTrecho = P.LigadoAoAnterior && i > 0 && Rastro.Pontos[i - 1].Resta > 0.f;
        if (NoTrecho(bTrecho ? Rastro.Pontos[i - 1] : P, P, N.MeiaLargura, X, Y, ZDosPes)) return true;
    }
    return false;
}

bool RastroAceso(const FRastroDeBrasa& Rastro)
{
    return std::any_of(Rastro.Pontos.begin(), Rastro.Pontos.end(), [](const FPontoDeBrasa& P) { return P.Resta > 0.f; });
}

EToqueDaBrasa PisarNaBrasa(FPeNaBrasa& Pe, const FNumerosDaBrasa& N, bool Dentro, float Dt)
{
    Pe.Proxima = std::max(0.f, Pe.Proxima - Dt);
    if (!Dentro)
    {
        Pe.Fora += Dt;
        return EToqueDaBrasa::Nada;
    }
    const bool bDescansou = Pe.Fora >= N.Descanso;
    Pe.Fora = 0.f;
    if (!bDescansou && Pe.Proxima > 0.f) return EToqueDaBrasa::Nada;
    Pe.Proxima = N.Cada;
    return bDescansou ? EToqueDaBrasa::Interrompe : EToqueDaBrasa::Queima;
}

FAcertoEntrada AcertoDaBrasa(const FNumerosDaBrasa& N, bool Interrompe)
{
    FAcertoEntrada Golpe;
    Golpe.Dano = N.Dano;
    Golpe.IgnoraDefesa = true;      // a guarda não protege os pés
    Golpe.LadoDaOrigem = ELado::Jogador;
    Golpe.Natureza = ENatureza::Fogo;
    Golpe.SoQueima = !Interrompe;
    return Golpe;
}

} // namespace Regras
} // namespace PDS
