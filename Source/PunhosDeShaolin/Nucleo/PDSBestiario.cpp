// PUNHOS DE SHAOLIN — bestiário (ver PDSBestiario.h).
#include "PDSBestiario.h"
#include "PDSIds.h"

#include <algorithm>
#include <cstdlib>

namespace PDS
{
namespace Regras
{

std::vector<FFichaDoBestiario> LerBestiario(const std::string& Csv, const std::vector<std::string>& Lutadores,
                                            std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FFichaDoBestiario> Todas;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FFichaDoBestiario F;
        bool Ok = true;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            if (Coluna == "Id") F.Id = V;
            else if (Coluna == "Descricao") F.Descricao = V;
            else if (Coluna == "Dica") F.Dica = V;
            else if (Coluna == "DerrotasParaDica")
            {
                float Numero = 0;
                Ok = LerNumeroDoCsv(V, Numero) && Ok;
                F.DerrotasParaDica = static_cast<int>(Numero);
            }
        }
        std::string Problema;
        if (!Ok) Problema = "número ilegível";
        else if (F.Id.empty() || F.Descricao.empty() || F.Dica.empty()) Problema = "falta id, descrição ou dica";
        else if (F.DerrotasParaDica < 1 || F.DerrotasParaDica > 100) Problema = "derrotas para a dica fora de 1 a 100: " + F.Id;
        else if (!Lutadores.empty() && std::find(Lutadores.begin(), Lutadores.end(), F.Id) == Lutadores.end())
            Problema = "lutador desconhecido: " + F.Id;
        else if (AcharFicha(Todas, F.Id)) Problema = "id repetido: " + F.Id;
        if (!Problema.empty())
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + Problema);
            continue;
        }
        Todas.push_back(F);
    }
    return Todas;
}

const FFichaDoBestiario* AcharFicha(const std::vector<FFichaDoBestiario>& Fichas, const std::string& Id)
{
    for (const FFichaDoBestiario& F : Fichas)
        if (MesmoId(F.Id, Id)) return &F;
    return nullptr;
}

bool AnotarDerrota(FBestiario& Bestiario, const std::string& Id)
{
    if (Id.empty()) return false;
    for (FDerrotasDoTipo& T : Bestiario.Tipos)
    {
        if (MesmoId(T.Id, Id))
        {
            ++T.Quantas;
            return T.Quantas == 1;
        }
    }
    Bestiario.Tipos.push_back({Id, 1});
    return true;
}

long long DerrotasDe(const FBestiario& Bestiario, const std::string& Id)
{
    for (const FDerrotasDoTipo& T : Bestiario.Tipos)
        if (MesmoId(T.Id, Id)) return T.Quantas;
    return 0;
}

EEstadoDaFicha EstadoDaFicha(const FFichaDoBestiario& Ficha, const FBestiario& Bestiario)
{
    const long long Quantas = DerrotasDe(Bestiario, Ficha.Id);
    if (Quantas <= 0) return EEstadoDaFicha::Escondida;
    return Quantas >= Ficha.DerrotasParaDica ? EEstadoDaFicha::ComDica : EEstadoDaFicha::Revelada;
}

int FichasReveladas(const std::vector<FFichaDoBestiario>& Fichas, const FBestiario& Bestiario)
{
    int N = 0;
    for (const FFichaDoBestiario& F : Fichas)
        if (EstadoDaFicha(F, Bestiario) != EEstadoDaFicha::Escondida) ++N;
    return N;
}

bool DicaAcabouDeAparecer(const FFichaDoBestiario& Ficha, const FBestiario& Bestiario)
{
    return DerrotasDe(Bestiario, Ficha.Id) == Ficha.DerrotasParaDica;
}

bool LerLinhaDoBestiario(FBestiario& Bestiario, const std::string& Chave, const std::string& Valor)
{
    const std::string Prefixo = "bestiario.";
    if (Chave.compare(0, Prefixo.size(), Prefixo) != 0) return false;
    const std::string Id = Chave.substr(Prefixo.size());
    char* Fim = nullptr;
    const long long Numero = std::strtoll(Valor.c_str(), &Fim, 10);
    if (Id.empty() || Valor.empty() || !Fim || *Fim != '\0' || Numero <= 0) return true;
    for (FDerrotasDoTipo& T : Bestiario.Tipos)
    {
        if (MesmoId(T.Id, Id))
        {
            T.Quantas = Numero;
            return true;
        }
    }
    Bestiario.Tipos.push_back({Id, Numero});
    return true;
}

std::string EscreverBestiario(const FBestiario& Bestiario)
{
    std::string T;
    for (const FDerrotasDoTipo& Tipo : Bestiario.Tipos)
        if (Tipo.Quantas > 0) T += "bestiario." + Tipo.Id + "=" + std::to_string(Tipo.Quantas) + "\n";
    return T;
}

} // namespace Regras
} // namespace PDS
