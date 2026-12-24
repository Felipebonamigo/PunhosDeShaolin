// PUNHOS DE SHAOLIN — a árvore de habilidades. Ver PDSHabilidades.h.
#include "PDSHabilidades.h"

#include "PDSFase.h"
#include "PDSIds.h"

namespace PDS
{
namespace Regras
{

std::vector<FHabilidade> LerHabilidades(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FHabilidade> Todas;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FHabilidade H;
        std::string Problema;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            float Numero = 0;
            if (Coluna == "Name") H.Id = V;
            else if (Coluna == "Lutador") H.Lutador = V;
            else if (Coluna == "Lado") H.Lado = V;
            else if (Coluna == "Nome") H.Nome = V;
            else if (Coluna == "Descricao") H.Descricao = V;
            else if (Coluna == "Santuario")
            {
                if (LerNumeroDoCsv(V, Numero)) H.Santuario = static_cast<int>(Numero);
                else Problema = "número ilegível";
            }
        }
        if (Problema.empty() && (H.Id.empty() || H.Lutador.empty() || H.Lado.empty())) Problema = "faltam o id, o lutador ou o lado";
        if (Problema.empty() && (H.Santuario < 1 || H.Santuario > NumeroDeSantuarios)) Problema = "santuário que não existe";
        if (Problema.empty() && AcharHabilidade(Todas, H.Id)) Problema = "id repetido: " + H.Id;
        for (const FHabilidade& Outra : Todas)
        {
            if (Problema.empty() && Outra.Santuario == H.Santuario && MesmoId(Outra.Lutador, H.Lutador) && MesmoId(Outra.Lado, H.Lado))
            {
                Problema = "o lado " + H.Lado + " já tem habilidade neste santuário";
            }
        }
        if (!Problema.empty())
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + Problema);
            continue;
        }
        Todas.push_back(H);
    }
    return Todas;
}

const FHabilidade* AcharHabilidade(const std::vector<FHabilidade>& Todas, const std::string& Id)
{
    for (const FHabilidade& H : Todas)
    {
        if (MesmoId(H.Id, Id)) return &H;
    }
    return nullptr;
}

std::vector<const FHabilidade*> HabilidadesDoSantuario(const std::vector<FHabilidade>& Todas, const std::string& Monge,
    int Santuario)
{
    std::vector<const FHabilidade*> Opcoes;
    for (const FHabilidade& H : Todas)
    {
        if (H.Santuario == Santuario && MesmoId(H.Lutador, Monge)) Opcoes.push_back(&H);
    }
    return Opcoes;
}

const FHabilidade* HabilidadeEscolhida(const FCaminho& Caminho, const std::vector<FHabilidade>& Todas, int Jogador,
    const std::string& Monge, int Santuario)
{
    for (const FHabilidadeEscolhida& E : Caminho.Habilidades)
    {
        if (E.Jogador != Jogador || E.Santuario != Santuario || !MesmoId(E.Monge, Monge)) continue;
        // O arquivo pode ser de uma versão com outra tabela: só vale a que ainda é deste monge e deste santuário.
        const FHabilidade* H = AcharHabilidade(Todas, E.Habilidade);
        return H && H->Santuario == Santuario && MesmoId(H->Lutador, Monge) ? H : nullptr;
    }
    return nullptr;
}

bool EscolherHabilidade(FCaminho& Caminho, const std::vector<FHabilidade>& Todas, int Jogador, const std::string& Id,
    int SantuariosAbertos)
{
    const FHabilidade* H = AcharHabilidade(Todas, Id);
    if (!H || Jogador < 1 || Jogador > MaximoDeJogadores || H->Santuario > SantuariosAbertos) return false;
    FHabilidadeEscolhida Nova;
    Nova.Jogador = Jogador;
    Nova.Monge = H->Lutador;
    Nova.Santuario = H->Santuario;
    Nova.Habilidade = H->Id;
    GuardarHabilidade(Caminho, Nova);
    return true;
}

bool TemHabilidade(const FCaminho& Caminho, const std::vector<FHabilidade>& Todas, int Jogador, const std::string& Monge,
    const std::string& Id, int Fase)
{
    const FHabilidade* H = AcharHabilidade(Todas, Id);
    // Fase 0: a sala de treino. Depois da última fase da história só há arenas (a Sobrevivência é a 10).
    const bool bAbriu = H && (Fase == 0 || (Fase > H->Santuario && Fase <= NumeroDeSantuarios + 1));
    return bAbriu && HabilidadeEscolhida(Caminho, Todas, Jogador, Monge, H->Santuario) == H;
}

} // namespace Regras
} // namespace PDS
