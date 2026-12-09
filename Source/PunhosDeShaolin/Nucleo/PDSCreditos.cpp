// PUNHOS DE SHAOLIN — créditos (ver PDSCreditos.h).
#include "PDSCreditos.h"

#include <algorithm>

namespace PDS
{
namespace Regras
{

std::vector<FLinhaDosCreditos> LerCreditos(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FLinhaDosCreditos> Todas;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FLinhaDosCreditos L;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            if (Cabecalho[c] == "Secao") L.Secao = Linha.Campos[c];
            else if (Cabecalho[c] == "Nome") L.Nome = Linha.Campos[c];
            else if (Cabecalho[c] == "Papel") L.Papel = Linha.Campos[c];
        }
        if (L.Secao.empty() || L.Nome.empty())
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": falta seção ou nome");
            continue;
        }
        Todas.push_back(L);
    }
    return Todas;
}

std::vector<FItemDosCreditos> MontarCreditos(const std::vector<std::vector<FLinhaDosCreditos>>& Listas)
{
    // As seções na ordem em que aparecem pela primeira vez; os nomes de cada uma, na ordem.
    std::vector<std::string> Secoes;
    for (const std::vector<FLinhaDosCreditos>& Lista : Listas)
        for (const FLinhaDosCreditos& L : Lista)
            if (std::find(Secoes.begin(), Secoes.end(), L.Secao) == Secoes.end()) Secoes.push_back(L.Secao);
    std::vector<FItemDosCreditos> Itens;
    for (const std::string& Secao : Secoes)
    {
        Itens.push_back({ETipoNosCreditos::Secao, Secao, std::string()});
        for (const std::vector<FLinhaDosCreditos>& Lista : Listas)
            for (const FLinhaDosCreditos& L : Lista)
                if (L.Secao == Secao) Itens.push_back({ETipoNosCreditos::Nome, L.Nome, L.Papel});
    }
    return Itens;
}

float AlturaDosCreditos(const std::vector<FItemDosCreditos>& Itens)
{
    float Altura = 0;
    for (const FItemDosCreditos& I : Itens) Altura += I.Tipo == ETipoNosCreditos::Secao ? AlturaDaSecao : AlturaDoNome;
    return Altura;
}

bool AvancarCreditos(FRolagem& R, float Dt, bool Segurando, float AlturaDosItens, float AlturaDaTela)
{
    if (R.Acabou) return false;
    R.Subiu += std::max(Dt, 0.f) * VelocidadeDosCreditos * (Segurando ? AceleracaoSegurando : 1.f);
    // Começa com o primeiro item entrando por baixo; acaba quando o último sai por cima.
    if (R.Subiu < AlturaDosItens + AlturaDaTela) return false;
    R.Acabou = true;
    return true;
}

} // namespace Regras
} // namespace PDS
