// PUNHOS DE SHAOLIN — as conquistas (ver PDSConquistas.h).
#include "PDSConquistas.h"
#include "PDSIds.h"

#include <algorithm>
#include <cstdlib>

namespace PDS
{
namespace Regras
{

namespace
{
bool NomeValido(const std::string& Nome)
{
    if (Nome.empty()) return false;
    for (const char C : Nome)
    {
        const bool Ok = (C >= 'a' && C <= 'z') || (C >= 'A' && C <= 'Z') || (C >= '0' && C <= '9') || C == '.' || C == '_';
        if (!Ok) return false;
    }
    return true;
}

bool LerContagemDaConquista(const std::string& Texto, long long& Saida)
{
    if (Texto.empty() || Texto.size() > 18) return false;
    for (const char C : Texto)
        if (C < '0' || C > '9') return false;
    Saida = std::strtoll(Texto.c_str(), nullptr, 10);
    return true;
}

long long* Contador(FConquistas& Conquistas, const std::string& Medida)
{
    // Sem caixa: no jogo empacotado o FName da medida pode chegar como "EsquivasPerfeitas" (ver PDSIds.h).
    for (std::pair<std::string, long long>& Par : Conquistas.Contadores)
        if (MesmoId(Par.first, Medida)) return &Par.second;
    Conquistas.Contadores.emplace_back(Medida, 0);
    return &Conquistas.Contadores.back().second;
}
} // namespace

std::vector<FConquista> LerConquistas(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FConquista> Todas;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FConquista C;
        bool Ok = true;
        std::string Problema;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            float Numero = 0;
            if (Coluna == "Id") C.Id = V;
            else if (Coluna == "Nome") C.Nome = V;
            else if (Coluna == "Descricao") C.Descricao = V;
            else if (Coluna == "Medida") C.Medida = V;
            else if (Coluna == "Meta") { Ok = LerNumeroDoCsv(V, Numero) && Ok; C.Meta = static_cast<long long>(Numero); }
            else if (Coluna == "Oculta") Ok = LerBooleanoDoCsv(V, C.Oculta) && Ok;
            else if (Coluna == "Pontos") { Ok = LerNumeroDoCsv(V, Numero) && Ok; C.Pontos = static_cast<int>(Numero); }
            else if (Coluna == "Trofeu")
            {
                if (V.empty()) C.Trofeu = ETrofeu::Nenhum;
                else if (V == "bronze") C.Trofeu = ETrofeu::Bronze;
                else if (V == "prata") C.Trofeu = ETrofeu::Prata;
                else if (V == "ouro") C.Trofeu = ETrofeu::Ouro;
                else { Ok = false; Problema = "troféu desconhecido: " + V; }
            }
        }
        if (Ok && (!NomeValido(C.Id) || !NomeValido(C.Medida))) { Ok = false; Problema = "id ou medida vazios ou com espaço"; }
        if (Ok && C.Nome.empty()) { Ok = false; Problema = "sem nome"; }
        if (Ok && C.Meta < 1) { Ok = false; Problema = "meta tem de ser pelo menos 1"; }
        if (Ok && C.Pontos < 0) { Ok = false; Problema = "pontos negativos"; }
        if (Ok && AcharConquista(Todas, C.Id)) { Ok = false; Problema = "id repetido: " + C.Id; }
        if (!Ok)
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + (Problema.empty() ? std::string("número ilegível") : Problema));
            continue;
        }
        Todas.push_back(C);
    }
    return Todas;
}

std::vector<std::string> ConferirConquistasParaConsoles(const std::vector<FConquista>& Todas)
{
    std::vector<std::string> Problemas;
    int Soma = 0;
    for (const FConquista& C : Todas)
    {
        Soma += C.Pontos;
        if (C.Pontos < MenorPontoDeConquista || C.Pontos % 5 != 0)
        {
            Problemas.push_back(C.Id + ": pontos têm de ser múltiplo de 5, pelo menos 5");
        }
        if (C.Trofeu == ETrofeu::Nenhum)
        {
            Problemas.push_back(C.Id + ": sem troféu");
        }
    }
    if (Soma != PontosDoJogoBase)
    {
        Problemas.push_back("o jogo base soma " + std::to_string(Soma) + " pontos, e tem de somar "
                            + std::to_string(PontosDoJogoBase));
    }
    return Problemas;
}

int PontosDeTrofeuDoPlayStation(const std::vector<FConquista>& Todas)
{
    int Soma = 0;
    for (const FConquista& C : Todas)
    {
        Soma += C.Trofeu == ETrofeu::Bronze ? 15 : C.Trofeu == ETrofeu::Prata ? 30 : C.Trofeu == ETrofeu::Ouro ? 90 : 0;
    }
    return Soma;
}

std::string NomeDeApiDaConquista(const std::string& Id)
{
    std::string Nome;
    for (size_t i = 0; i < Id.size(); ++i)
    {
        const char C = Id[i];
        const bool Maiuscula = C >= 'A' && C <= 'Z';
        if (Maiuscula && i > 0) Nome += '_';
        Nome += (C >= 'a' && C <= 'z') ? static_cast<char>(C - 'a' + 'A') : C;
    }
    return Nome;
}

const char* NomeDoTrofeu(ETrofeu Trofeu)
{
    switch (Trofeu)
    {
    case ETrofeu::Bronze: return "bronze";
    case ETrofeu::Prata: return "prata";
    case ETrofeu::Ouro: return "ouro";
    case ETrofeu::Nenhum: break;
    }
    return "";
}

const FConquista* AcharConquista(const std::vector<FConquista>& Todas, const std::string& Id)
{
    for (const FConquista& C : Todas)
        if (MesmoId(C.Id, Id)) return &C;
    return nullptr;
}

void SomarMedida(FConquistas& Conquistas, const std::string& Medida, long long Quanto)
{
    if (Quanto <= 0 || !NomeValido(Medida)) return;
    long long* Valor = Contador(Conquistas, Medida);
    *Valor += Quanto;
}

void AnotarMaximo(FConquistas& Conquistas, const std::string& Medida, long long Valor)
{
    if (!NomeValido(Medida)) return;
    long long* Atual = Contador(Conquistas, Medida);
    *Atual = std::max(*Atual, Valor);
}

long long ValorDoContador(const FConquistas& Conquistas, const std::string& Medida)
{
    for (const std::pair<std::string, long long>& Par : Conquistas.Contadores)
        if (MesmoId(Par.first, Medida)) return Par.second;
    return 0;
}

bool ConquistaGanha(const FConquistas& Conquistas, const std::string& Id)
{
    for (const std::string& Ganha : Conquistas.Ganhas)
        if (MesmoId(Ganha, Id)) return true;
    return false;
}

long long ValorDaMedida(const FConquistas& Conquistas, const FMedidasFixas& Fixas, const std::string& Medida)
{
    for (const std::pair<std::string, long long>& Par : Fixas)
        if (MesmoId(Par.first, Medida)) return Par.second;
    return ValorDoContador(Conquistas, Medida);
}

std::vector<std::string> ConferirConquistas(const std::vector<FConquista>& Todas, FConquistas& Conquistas,
                                            const FMedidasFixas& Fixas)
{
    std::vector<std::string> Novas;
    for (const FConquista& C : Todas)
    {
        if (ConquistaGanha(Conquistas, C.Id)) continue;
        if (ValorDaMedida(Conquistas, Fixas, C.Medida) >= C.Meta)
        {
            Conquistas.Ganhas.push_back(C.Id);
            Novas.push_back(C.Id);
        }
    }
    return Novas;
}

float FracaoDaConquista(const FConquista& Conquista, const FConquistas& Conquistas, const FMedidasFixas& Fixas)
{
    if (ConquistaGanha(Conquistas, Conquista.Id)) return 1.f;
    const long long Valor = std::min(ValorDaMedida(Conquistas, Fixas, Conquista.Medida), Conquista.Meta);
    return static_cast<float>(static_cast<double>(std::max(0LL, Valor)) / static_cast<double>(Conquista.Meta));
}

bool LerLinhaDasConquistas(FConquistas& Conquistas, const std::string& Chave, const std::string& Valor)
{
    const std::string DaMedida = "medida.";
    const std::string DaConquista = "conquista.";
    if (Chave.compare(0, DaMedida.size(), DaMedida) == 0)
    {
        const std::string Nome = Chave.substr(DaMedida.size());
        long long Numero = 0;
        if (NomeValido(Nome) && LerContagemDaConquista(Valor, Numero))
        {
            *Contador(Conquistas, Nome) = Numero;
        }
        return true;
    }
    if (Chave.compare(0, DaConquista.size(), DaConquista) == 0)
    {
        const std::string Id = Chave.substr(DaConquista.size());
        if (NomeValido(Id) && Valor == "sim" && !ConquistaGanha(Conquistas, Id))
        {
            Conquistas.Ganhas.push_back(Id);
        }
        return true;
    }
    return false;
}

std::string EscreverConquistas(const FConquistas& Conquistas)
{
    std::string T;
    for (const std::pair<std::string, long long>& Par : Conquistas.Contadores)
        T += "medida." + Par.first + "=" + std::to_string(Par.second) + "\n";
    for (const std::string& Id : Conquistas.Ganhas)
        T += "conquista." + Id + "=sim\n";
    return T;
}

} // namespace Regras
} // namespace PDS
