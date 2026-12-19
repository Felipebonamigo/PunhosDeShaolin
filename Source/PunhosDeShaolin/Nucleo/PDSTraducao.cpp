// PUNHOS DE SHAOLIN — o idioma dos textos (ver PDSTraducao.h).
#include "PDSTraducao.h"

#include "PDSRegras.h"

#include <algorithm>
#include <cctype>
#include <set>

namespace PDS
{
namespace Regras
{

namespace
{
std::string Minusculas(const std::string& Texto)
{
    std::string Saida = Texto;
    std::transform(Saida.begin(), Saida.end(), Saida.begin(),
                   [](unsigned char C) { return static_cast<char>(std::tolower(C)); });
    return Saida;
}
} // namespace

EIdioma IdiomaDaCultura(const std::string& Cultura)
{
    const std::string C = Minusculas(Cultura);
    const bool bPortugues = C.size() >= 2 && C.compare(0, 2, "pt") == 0 && (C.size() == 2 || C[2] == '-' || C[2] == '_');
    return bPortugues ? EIdioma::Portugues : EIdioma::Ingles;
}

const char* PastaDoIdioma(EIdioma Idioma)
{
    return Idioma == EIdioma::Ingles ? "en" : "";
}

bool LerIdioma(const std::string& Texto, EIdioma& Saida)
{
    const std::string C = Minusculas(Texto);
    if (C == "pt") { Saida = EIdioma::Portugues; return true; }
    if (C == "en") { Saida = EIdioma::Ingles; return true; }
    return false;
}

FTraducao LerTraducao(const std::string& Csv, std::vector<std::string>& Erros)
{
    FTraducao Traducao;
    std::vector<std::string> Cabecalho;
    const std::vector<FLinhaCsv> Linhas = LerCsv(Csv, Cabecalho, Erros);
    if (Cabecalho.size() != 3 || Cabecalho[0] != "Coluna" || Cabecalho[1] != "Portugues" || Cabecalho[2] != "Traducao")
    {
        if (!Csv.empty()) Erros.push_back("o cabeçalho tem de ser Coluna,Portugues,Traducao");
        return Traducao;
    }
    for (const FLinhaCsv& L : Linhas)
    {
        const std::string& Coluna = L.Campos[0];
        const std::string& Portugues = L.Campos[1];
        const std::string& Traduzido = L.Campos[2];
        if (Coluna.empty() || Portugues.empty() || Traduzido.empty()) continue;
        std::map<std::string, std::string>& DaColuna = Traducao.PorColuna[Coluna];
        const auto Ja = DaColuna.find(Portugues);
        if (Ja != DaColuna.end())
        {
            if (Ja->second != Traduzido)
                Erros.push_back("linha " + std::to_string(L.Numero) + ": \"" + Portugues + "\" já tem outra tradução em " + Coluna);
            continue;
        }
        DaColuna.emplace(Portugues, Traduzido);
    }
    return Traducao;
}

std::string CampoDoCsv(const std::string& Campo)
{
    const bool bAspas = Campo.find_first_of(",\"\n") != std::string::npos ||
                        (!Campo.empty() && (Campo.front() == ' ' || Campo.back() == ' '));
    if (!bAspas) return Campo;
    std::string Saida = "\"";
    for (const char C : Campo)
    {
        if (C == '"') Saida += '"';
        Saida += C;
    }
    Saida += '"';
    return Saida;
}

std::string MesclarTraducao(const std::string& Tabela, const FTraducao& Traducao, std::vector<std::string>& Faltas)
{
    if (Traducao.PorColuna.empty()) return Tabela;
    std::vector<std::string> Cabecalho;
    std::vector<std::string> Erros;
    std::vector<FLinhaCsv> Linhas = LerCsv(Tabela, Cabecalho, Erros);
    if (Cabecalho.empty()) return Tabela;
    // As linhas com o número errado de colunas ficam de fora da mescla: a tabela original vai inteira, e o leitor dela
    // aponta o erro como sempre.
    if (!Erros.empty()) return Tabela;

    std::set<std::string> JaFaltou;
    for (size_t c = 0; c < Cabecalho.size(); ++c)
    {
        const auto DaColuna = Traducao.PorColuna.find(Cabecalho[c]);
        if (DaColuna == Traducao.PorColuna.end()) continue;
        for (FLinhaCsv& L : Linhas)
        {
            std::string& Celula = L.Campos[c];
            if (Celula.empty()) continue;
            const auto Achou = DaColuna->second.find(Celula);
            if (Achou != DaColuna->second.end())
            {
                Celula = Achou->second;
            }
            else
            {
                const std::string Falta = Cabecalho[c] + ": " + Celula;
                if (JaFaltou.insert(Falta).second) Faltas.push_back(Falta);
            }
        }
    }

    std::string Saida;
    auto Escrever = [&Saida](const std::vector<std::string>& Campos) {
        for (size_t c = 0; c < Campos.size(); ++c)
        {
            if (c > 0) Saida += ',';
            Saida += CampoDoCsv(Campos[c]);
        }
        Saida += '\n';
    };
    Escrever(Cabecalho);
    for (const FLinhaCsv& L : Linhas) Escrever(L.Campos);
    return Saida;
}

} // namespace Regras
} // namespace PDS
