// PUNHOS DE SHAOLIN — armas do cenário (ver PDSArmas.h).
#include "PDSArmas.h"
#include "PDSIds.h"

#include <cstdlib>
#include <sstream>

namespace PDS
{
namespace Regras
{

std::vector<FArma> LerArmas(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FArma> Todas;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FArma A;
        bool Ok = true;
        std::string Problema;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            float Numero = 0;
            if (Coluna == "Id") A.Id = V;
            else if (Coluna == "Nome") A.Nome = V;
            else if (Coluna == "Usos") { Ok = LerNumeroDoCsv(V, Numero) && Ok; A.Usos = static_cast<int>(Numero); }
            else if (Coluna == "Dano") Ok = LerNumeroDoCsv(V, A.Dano) && Ok;
            else if (Coluna == "Alcance") Ok = LerNumeroDoCsv(V, A.Alcance) && Ok;
            else if (Coluna == "DanoDoArremesso") Ok = LerNumeroDoCsv(V, A.DanoDoArremesso) && Ok;
            else if (Coluna == "Derruba") Ok = LerBooleanoDoCsv(V, A.Derruba) && Ok;
            else if (Coluna == "QuebraAoArremessar") Ok = LerBooleanoDoCsv(V, A.QuebraAoArremessar) && Ok;
            else if (Coluna == "Natureza")
            {
                if (V == "pancada") A.Natureza = ENatureza::Pancada;
                else if (V == "corte") A.Natureza = ENatureza::Corte;
                else if (V == "fogo") A.Natureza = ENatureza::Fogo;
                else Problema = "natureza desconhecida: " + V;
            }
            else if (Coluna == "Fases")
            {
                std::istringstream Partes(V);
                std::string Parte;
                while (Partes >> Parte)
                {
                    char* Fim = nullptr;
                    const long Fase = std::strtol(Parte.c_str(), &Fim, 10);
                    if (!Fim || *Fim != '\0' || Fase < 0 || Fase > 99) { Ok = false; break; }
                    A.Fases.push_back(static_cast<int>(Fase));
                }
            }
        }
        if (Problema.empty() && !Ok) Problema = "número ilegível";
        if (Problema.empty() && (A.Id.empty() || A.Nome.empty())) Problema = "falta id ou nome";
        if (Problema.empty() && (A.Usos < 1 || A.Usos > 50)) Problema = "usos fora de 1 a 50: " + A.Id;
        if (Problema.empty() && (A.Dano <= 0.f || A.DanoDoArremesso <= 0.f)) Problema = "dano precisa ser positivo: " + A.Id;
        if (Problema.empty() && (A.Alcance < 0.f || A.Alcance > 300.f)) Problema = "alcance fora de 0 a 300: " + A.Id;
        if (Problema.empty() && A.Fases.empty()) Problema = "sem fase: " + A.Id;
        if (Problema.empty() && AcharArma(Todas, A.Id)) Problema = "id repetido: " + A.Id;
        if (!Problema.empty())
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + Problema);
            continue;
        }
        Todas.push_back(A);
    }
    return Todas;
}

const FArma* AcharArma(const std::vector<FArma>& Armas, const std::string& Id)
{
    for (const FArma& A : Armas)
        if (MesmoId(A.Id, Id)) return &A;
    return nullptr;
}

FArmaNaMao PegarArma(const FArma& Arma)
{
    FArmaNaMao Mao;
    Mao.Id = Arma.Id;
    Mao.Usos = Arma.Usos;
    return Mao;
}

bool TemArma(const FArmaNaMao& Mao)
{
    return !Mao.Id.empty() && Mao.Usos > 0;
}

bool GastarArma(FArmaNaMao& Mao)
{
    if (!TemArma(Mao)) return false;
    --Mao.Usos;
    if (Mao.Usos > 0) return false;
    Mao = FArmaNaMao();
    return true;
}

bool ArremessarArma(FArmaNaMao& Mao, const FArma& Arma)
{
    if (!TemArma(Mao)) return false;
    Mao = FArmaNaMao();
    return Arma.QuebraAoArremessar;
}

FAcertoEntrada AcertoDaArma(const FArma& Arma)
{
    FAcertoEntrada E;
    E.Dano = Arma.Dano;
    E.Recuo = RecuoDaArma;
    E.Derruba = Arma.Derruba;
    E.LadoDaOrigem = ELado::Jogador;
    E.Natureza = Arma.Natureza;
    return E;
}

FAcertoEntrada AcertoDoArremesso(const FArma& Arma)
{
    FAcertoEntrada E;
    E.Dano = Arma.DanoDoArremesso;
    E.Recuo = RecuoDoArremesso;
    E.Derruba = true;
    E.LadoDaOrigem = ELado::Jogador;
    E.Natureza = Arma.Natureza;
    return E;
}

std::vector<FArma> ArmasDaFase(const std::vector<FArma>& Armas, int Fase)
{
    std::vector<FArma> Daqui;
    for (const FArma& A : Armas)
    {
        for (int F : A.Fases)
        {
            if (F == Fase)
            {
                Daqui.push_back(A);
                break;
            }
        }
    }
    return Daqui;
}

std::string ArmaQueCai(const std::vector<FArma>& Armas, int Fase, FAleatorio& Aleatorio)
{
    const std::vector<FArma> Daqui = ArmasDaFase(Armas, Fase);
    if (Daqui.empty() || !Aleatorio.Chance(ChanceDeCairArma)) return std::string();
    size_t Indice = static_cast<size_t>(Aleatorio.Proximo() * static_cast<float>(Daqui.size()));
    if (Indice >= Daqui.size()) Indice = Daqui.size() - 1;
    return Daqui[Indice].Id;
}

} // namespace Regras
} // namespace PDS
