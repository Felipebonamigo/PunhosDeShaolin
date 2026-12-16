// PUNHOS DE SHAOLIN — inimigos de elite (ver PDSElites.h).
#include "PDSElites.h"
#include "PDSIds.h"

#include <algorithm>
#include <cmath>

namespace PDS
{
namespace Regras
{

namespace
{
int ValorHex(char C)
{
    if (C >= '0' && C <= '9') return C - '0';
    if (C >= 'a' && C <= 'f') return C - 'a' + 10;
    if (C >= 'A' && C <= 'F') return C - 'A' + 10;
    return -1;
}

bool MultiplicadorValido(float M)
{
    return M >= 0.25f && M <= 4.f;
}
} // namespace

bool LerCorHex(const std::string& Texto, FCor& Saida)
{
    const std::string T = !Texto.empty() && Texto[0] == '#' ? Texto.substr(1) : Texto;
    if (T.size() != 6) return false;
    float Canais[3] = { 0, 0, 0 };
    for (int i = 0; i < 3; ++i)
    {
        const int Alto = ValorHex(T[static_cast<size_t>(i * 2)]);
        const int Baixo = ValorHex(T[static_cast<size_t>(i * 2 + 1)]);
        if (Alto < 0 || Baixo < 0) return false;
        Canais[i] = static_cast<float>(Alto * 16 + Baixo) / 255.f;
    }
    Saida.R = Canais[0];
    Saida.G = Canais[1];
    Saida.B = Canais[2];
    return true;
}

std::vector<FElite> LerElites(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FElite> Todas;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FElite E;
        bool Ok = true;
        std::string Problema;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            float Numero = 0;
            if (Coluna == "Id") E.Id = V;
            else if (Coluna == "Nome") E.Nome = V;
            else if (Coluna == "Vida") Ok = LerNumeroDoCsv(V, E.Vida) && Ok;
            else if (Coluna == "Dano") Ok = LerNumeroDoCsv(V, E.Dano) && Ok;
            else if (Coluna == "Velocidade") Ok = LerNumeroDoCsv(V, E.Velocidade) && Ok;
            else if (Coluna == "Pontos") Ok = LerNumeroDoCsv(V, E.Pontos) && Ok;
            else if (Coluna == "Armadura") Ok = LerBooleanoDoCsv(V, E.Armadura) && Ok;
            else if (Coluna == "Cor")
            {
                if (!LerCorHex(V, E.Cor) && Problema.empty()) Problema = "cor ilegível (use RRGGBB): " + V;
            }
            else if (Coluna == "FaseMinima") { Ok = LerNumeroDoCsv(V, Numero) && Ok; E.FaseMinima = static_cast<int>(Numero); }
            else if (Coluna == "Peso") Ok = LerNumeroDoCsv(V, E.Peso) && Ok;
        }
        if (!Ok && Problema.empty()) Problema = "número ilegível";
        if (Problema.empty() && E.Id.empty()) Problema = "sem id";
        if (Problema.empty() && E.Nome.empty()) Problema = "sem nome: " + E.Id;
        if (Problema.empty() && !(MultiplicadorValido(E.Vida) && MultiplicadorValido(E.Dano) && MultiplicadorValido(E.Velocidade) && MultiplicadorValido(E.Pontos)))
        {
            Problema = "multiplicador fora de 0,25 a 4: " + E.Id;
        }
        if (Problema.empty() && !(E.Peso > 0.f)) Problema = "peso precisa ser positivo: " + E.Id;
        if (Problema.empty() && E.FaseMinima < 1) Problema = "fase mínima precisa ser 1 ou mais: " + E.Id;
        if (Problema.empty() && AcharElite(Todas, E.Id)) Problema = "id repetido: " + E.Id;
        if (!Problema.empty())
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + Problema);
            continue;
        }
        Todas.push_back(E);
    }
    return Todas;
}

const FElite* AcharElite(const std::vector<FElite>& Elites, const std::string& Id)
{
    for (const FElite& E : Elites)
        if (MesmoId(E.Id, Id)) return &E;
    return nullptr;
}

namespace
{
float FatorDaDificuldade(int Dificuldade)
{
    return Dificuldade <= 0 ? 0.5f : (Dificuldade >= 2 ? 1.5f : 1.f);
}
} // namespace

float ChanceDeElite(int Fase, int Onda, int Dificuldade)
{
    if (Fase <= 0 || Onda < 0) return 0.f;
    if (Fase == 1 && Onda < 2) return 0.f;
    const float Base = 0.05f * static_cast<float>(Fase) + 0.02f * static_cast<float>(Onda);
    return std::min(ChanceMaximaDeElite, Base * FatorDaDificuldade(Dificuldade));
}

float ChanceDeEliteNaSobrevivencia(int Onda, int Dificuldade)
{
    if (Onda < 3) return 0.f;
    return std::min(ChanceMaximaDeElite, 0.03f * static_cast<float>(Onda) * FatorDaDificuldade(Dificuldade));
}

std::vector<std::string> SortearElites(const std::vector<FElite>& Elites, size_t Quantos, int Fase, float Chance, FAleatorio& Aleatorio)
{
    std::vector<std::string> Saida(Quantos);
    std::vector<const FElite*> Possiveis;
    float Soma = 0.f;
    for (const FElite& E : Elites)
    {
        if (E.FaseMinima <= Fase)
        {
            Possiveis.push_back(&E);
            Soma += E.Peso;
        }
    }
    if (Possiveis.empty() || Chance <= 0.f) return Saida;
    int Sorteadas = 0;
    for (size_t i = 0; i < Quantos && Sorteadas < MaximoDeElitesPorOnda; ++i)
    {
        if (!Aleatorio.Chance(Chance)) continue;
        float Ponto = Aleatorio.Proximo() * Soma;
        const FElite* Escolhida = Possiveis.back();
        for (const FElite* E : Possiveis)
        {
            if (Ponto < E->Peso)
            {
                Escolhida = E;
                break;
            }
            Ponto -= E->Peso;
        }
        Saida[i] = Escolhida->Id;
        ++Sorteadas;
    }
    return Saida;
}

FLutador AplicarElite(const FLutador& Base, const FElite& Elite)
{
    FLutador L = Base;
    L.Vida = std::round(Base.Vida * Elite.Vida);
    L.Velocidade = Base.Velocidade * Elite.Velocidade;
    L.Pontos = static_cast<int>(std::lround(static_cast<double>(Base.Pontos) * Elite.Pontos));
    L.Armadura = Base.Armadura || Elite.Armadura;
    return L;
}

} // namespace Regras
} // namespace PDS
