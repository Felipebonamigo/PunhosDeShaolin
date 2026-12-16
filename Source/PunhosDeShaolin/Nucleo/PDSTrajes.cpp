// PUNHOS DE SHAOLIN — os trajes dos monges (ver PDSTrajes.h).
#include "PDSTrajes.h"
#include "PDSIds.h"

#include <algorithm>

namespace PDS
{
namespace Regras
{

std::vector<FTraje> LerTrajes(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FTraje> Todos;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FTraje T;
        bool Ok = true;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            float Numero = 0;
            if (Coluna == "Id") T.Id = V;
            else if (Coluna == "Monge") T.Monge = V;
            else if (Coluna == "Ordem") { Ok = LerNumeroDoCsv(V, Numero) && Ok; T.Ordem = static_cast<int>(Numero); }
            else if (Coluna == "Nome") T.Nome = V;
            else if (Coluna == "Descricao") T.Descricao = V;
            else if (Coluna == "Conquista") T.Conquista = V;
        }
        std::string Problema;
        if (!Ok) Problema = "número ilegível";
        else if (T.Id.empty() || T.Monge.empty() || T.Nome.empty()) Problema = "falta id, monge ou nome";
        else if (T.Ordem < 1) Problema = "ordem precisa ser 1 ou mais: " + T.Id;
        else if (T.Ordem == 1 && !T.Conquista.empty()) Problema = "o traje padrão (ordem 1) não pede conquista: " + T.Id;
        for (const FTraje& Outro : Todos)
        {
            if (!Problema.empty()) break;
            if (Outro.Id == T.Id) Problema = "id repetido: " + T.Id;
            else if (Outro.Monge == T.Monge && Outro.Ordem == T.Ordem) Problema = "ordem repetida no monge: " + T.Id;
        }
        if (!Problema.empty())
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + Problema);
            continue;
        }
        Todos.push_back(T);
    }
    // Todo monge com traje precisa do padrão.
    for (const FTraje& T : Todos)
    {
        bool TemPadrao = false;
        for (const FTraje& Outro : Todos) TemPadrao = TemPadrao || (Outro.Monge == T.Monge && Outro.Ordem == 1);
        if (!TemPadrao)
        {
            Erros.push_back("o monge " + T.Monge + " não tem traje padrão (ordem 1)");
            break;
        }
    }
    return Todos;
}

std::vector<FTraje> TrajesDoMonge(const std::vector<FTraje>& Trajes, const std::string& Monge)
{
    std::vector<FTraje> Dele;
    for (const FTraje& T : Trajes)
        if (MesmoId(T.Monge, Monge)) Dele.push_back(T);
    std::sort(Dele.begin(), Dele.end(), [](const FTraje& A, const FTraje& B) { return A.Ordem < B.Ordem; });
    return Dele;
}

bool TrajeLiberado(const FTraje& Traje, const std::vector<std::string>& ConquistasGanhas)
{
    return Traje.Conquista.empty() || std::find(ConquistasGanhas.begin(), ConquistasGanhas.end(), Traje.Conquista) != ConquistasGanhas.end();
}

int TrajesLiberados(const std::vector<FTraje>& Trajes, const std::string& Monge, const std::vector<std::string>& ConquistasGanhas)
{
    int N = 0;
    for (const FTraje& T : Trajes) N += MesmoId(T.Monge, Monge) && TrajeLiberado(T, ConquistasGanhas) ? 1 : 0;
    return N;
}

void MudarTraje(FEscolha& Escolha, int Jogador, int Passo, const std::vector<FTraje>& Trajes, const std::vector<std::string>& ConquistasGanhas)
{
    if (Jogador < 1 || Jogador > MaximoDeJogadores || Passo == 0) return;
    const int i = Jogador - 1;
    if (!Escolha.Entrou[i] || Escolha.Confirmou[i]) return;
    const std::vector<FTraje> Dele = TrajesDoMonge(Trajes, MongeDoJogador(Escolha, Jogador));
    const int Total = static_cast<int>(Dele.size());
    if (Total == 0) return;
    const int Sentido = Passo > 0 ? 1 : -1;
    int Indice = std::min(std::max(Escolha.Traje[i], 0), Total - 1);
    for (int Tentativa = 0; Tentativa < Total; ++Tentativa)
    {
        Indice = ((Indice + Sentido) % Total + Total) % Total;
        if (TrajeLiberado(Dele[static_cast<size_t>(Indice)], ConquistasGanhas))
        {
            Escolha.Traje[i] = Indice;
            return;
        }
    }
}

const FTraje* TrajeDoJogador(const FEscolha& Escolha, int Jogador, const std::vector<FTraje>& Trajes)
{
    if (Jogador < 1 || Jogador > MaximoDeJogadores || !Escolha.Entrou[Jogador - 1]) return nullptr;
    const std::string Monge = MongeDoJogador(Escolha, Jogador);
    // O índice é na lista em ordem; devolve o ponteiro para a tabela (a lista ordenada é uma cópia).
    const std::vector<FTraje> Dele = TrajesDoMonge(Trajes, Monge);
    const int Indice = Escolha.Traje[Jogador - 1];
    const std::string Procurado = Indice >= 0 && Indice < static_cast<int>(Dele.size()) ? Dele[static_cast<size_t>(Indice)].Id : std::string();
    const FTraje* Padrao = nullptr;
    for (const FTraje& T : Trajes)
    {
        if (!MesmoId(T.Monge, Monge)) continue;
        if (MesmoId(T.Id, Procurado)) return &T;
        if (T.Ordem == 1) Padrao = &T;
    }
    return Padrao;
}

} // namespace Regras
} // namespace PDS
