// PUNHOS DE SHAOLIN — desafios de combo na sala de treino (ver PDSDesafios.h).
#include "PDSDesafios.h"
#include "PDSIds.h"

#include <algorithm>

namespace PDS
{
namespace Regras
{

bool EhEventoDeDesafio(const std::string& Acao)
{
    return MesmoId(Acao, "agarrar") || MesmoId(Acao, "arremessar") || MesmoId(Acao, "esquiva") || MesmoId(Acao, "finalizar");
}

float JanelaDoPasso(const FDesafio& Desafio, int Passo)
{
    const bool Finalizar = Passo >= 0 && Passo < static_cast<int>(Desafio.Passos.size())
        && MesmoId(Desafio.Passos[static_cast<size_t>(Passo)], "finalizar");
    return Finalizar ? JanelaAteFinalizar : JanelaEntrePassos;
}

std::vector<FDesafio> LerDesafios(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FDesafio> Todos;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FDesafio D;
        bool Ok = true;
        std::string Problema;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            float Numero = 0;
            if (Coluna == "Id") D.Id = V;
            else if (Coluna == "Lutador") D.Lutador = V;
            else if (Coluna == "Ordem") { Ok = LerNumeroDoCsv(V, Numero) && Ok; D.Ordem = static_cast<int>(Numero); }
            else if (Coluna == "Nome") D.Nome = V;
            else if (Coluna == "Dica") D.Dica = V;
            else if (Coluna == "Passos")
            {
                size_t i = 0;
                while (i < V.size())
                {
                    while (i < V.size() && V[i] == ' ') ++i;
                    size_t Fim = i;
                    while (Fim < V.size() && V[Fim] != ' ') ++Fim;
                    if (Fim > i) D.Passos.push_back(V.substr(i, Fim - i));
                    i = Fim;
                }
            }
        }
        if (Ok && (D.Id.empty() || D.Lutador.empty() || D.Nome.empty())) { Ok = false; Problema = "sem id, lutador ou nome"; }
        if (Ok && D.Passos.empty()) { Ok = false; Problema = "sem passos: " + D.Id; }
        for (const FDesafio& Outro : Todos)
            if (Ok && MesmoId(Outro.Id, D.Id)) { Ok = false; Problema = "desafio repetido: " + D.Id; }
        if (!Ok)
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + (Problema.empty() ? std::string("número ilegível") : Problema));
            continue;
        }
        Todos.push_back(D);
    }
    std::stable_sort(Todos.begin(), Todos.end(), [](const FDesafio& A, const FDesafio& B) {
        return A.Lutador != B.Lutador ? A.Lutador < B.Lutador : A.Ordem < B.Ordem;
    });
    return Todos;
}

std::vector<FDesafio> DesafiosDoLutador(const std::vector<FDesafio>& Todos, const std::string& Lutador)
{
    std::vector<FDesafio> Dele;
    for (const FDesafio& D : Todos)
        if (MesmoId(D.Lutador, Lutador)) Dele.push_back(D);
    return Dele;
}

EResultadoDoDesafio AvisarAcaoDoDesafio(FTreinoDeDesafio& Treino, const FDesafio& Desafio, const std::string& Acao)
{
    if (Desafio.Passos.empty() || Acao.empty()) return EResultadoDoDesafio::Ignorado;
    if (MesmoId(Acao, Treino.UltimaAcao) && Treino.TempoDaUltima < EcoDoMesmoGolpe) return EResultadoDoDesafio::Ignorado;
    Treino.UltimaAcao = Acao;
    Treino.TempoDaUltima = 0.f;
    Treino.Tempo = 0.f;

    const size_t Passo = static_cast<size_t>(std::max(0, Treino.Passo));
    if (Passo < Desafio.Passos.size() && MesmoId(Desafio.Passos[Passo], Acao))
    {
        ++Treino.Passo;
        if (Treino.Passo >= static_cast<int>(Desafio.Passos.size()))
        {
            Treino = FTreinoDeDesafio();
            return EResultadoDoDesafio::Completou;
        }
        Treino.Janela = JanelaDoPasso(Desafio, Treino.Passo);
        return EResultadoDoDesafio::Avancou;
    }
    const bool Errou = Treino.Passo > 0;
    // Fora da ordem: recomeça; se for o primeiro passo, já conta.
    Treino.Passo = MesmoId(Desafio.Passos[0], Acao) ? 1 : 0;
    if (Treino.Passo == 1 && Desafio.Passos.size() == 1)
    {
        Treino = FTreinoDeDesafio();
        return EResultadoDoDesafio::Completou;
    }
    Treino.Janela = JanelaDoPasso(Desafio, Treino.Passo);
    return Errou ? EResultadoDoDesafio::Errou : (Treino.Passo == 1 ? EResultadoDoDesafio::Avancou : EResultadoDoDesafio::Ignorado);
}

bool AvancarDesafio(FTreinoDeDesafio& Treino, float Dt)
{
    Treino.TempoDaUltima += Dt;
    if (Treino.Passo == 0) return false;
    Treino.Tempo += Dt;
    if (Treino.Tempo < Treino.Janela) return false;
    Treino.Passo = 0;
    Treino.Tempo = 0.f;
    Treino.Janela = JanelaEntrePassos;
    return true;
}

bool DesafioFeito(const FDesafiosFeitos& Feitos, const std::string& Id)
{
    for (const std::string& Feito : Feitos.Ids)
        if (MesmoId(Feito, Id)) return true;
    return false;
}

bool MarcarDesafio(FDesafiosFeitos& Feitos, const std::string& Id)
{
    if (Id.empty() || DesafioFeito(Feitos, Id)) return false;
    Feitos.Ids.push_back(Id);
    return true;
}

int ProximoDesafio(const std::vector<FDesafio>& DoLutador, const FDesafiosFeitos& Feitos)
{
    for (size_t i = 0; i < DoLutador.size(); ++i)
        if (!DesafioFeito(Feitos, DoLutador[i].Id)) return static_cast<int>(i);
    return -1;
}

bool LerLinhaDosDesafios(FDesafiosFeitos& Feitos, const std::string& Chave, const std::string& Valor)
{
    const std::string Prefixo = "desafio.";
    if (Chave.compare(0, Prefixo.size(), Prefixo) != 0) return false;
    if (Valor == "sim") MarcarDesafio(Feitos, Chave.substr(Prefixo.size()));
    return true;
}

std::string EscreverDesafios(const FDesafiosFeitos& Feitos)
{
    std::string T;
    for (const std::string& Id : Feitos.Ids) T += "desafio." + Id + "=sim\n";
    return T;
}

} // namespace Regras
} // namespace PDS
