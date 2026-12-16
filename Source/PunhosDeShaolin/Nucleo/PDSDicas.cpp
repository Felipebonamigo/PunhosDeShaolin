// PUNHOS DE SHAOLIN — as dicas que ensinam jogando (ver PDSDicas.h).
#include "PDSDicas.h"
#include "PDSIds.h"

#include <algorithm>
#include <cstdlib>

namespace PDS
{
namespace Regras
{

namespace
{
bool IdValido(const std::string& Id)
{
    if (Id.empty()) return false;
    for (const char C : Id)
    {
        const bool Ok = (C >= 'a' && C <= 'z') || (C >= 'A' && C <= 'Z') || (C >= '0' && C <= '9') || C == '_';
        if (!Ok) return false;
    }
    return true;
}

int* VezesDe(FDicasVistas& Vistas, const std::string& Id)
{
    for (std::pair<std::string, int>& Par : Vistas.Vezes)
        if (MesmoId(Par.first, Id)) return &Par.second;
    Vistas.Vezes.emplace_back(Id, 0);
    return &Vistas.Vezes.back().second;
}

bool NaFilaOuNaTela(const FMostradorDeDicas& Mostrador, const std::string& Id)
{
    if (MesmoId(Mostrador.Atual, Id)) return true;
    for (const FNaFila& F : Mostrador.Fila)
        if (MesmoId(F.Id, Id)) return true;
    return false;
}
} // namespace

std::vector<FDica> LerDicas(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FDica> Todas;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FDica D;
        bool Ok = true;
        std::string Problema;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            float Numero = 0;
            if (Coluna == "Id") D.Id = V;
            else if (Coluna == "Gatilho") D.Gatilho = V;
            else if (Coluna == "Texto") D.Texto = V;
            else if (Coluna == "Vezes") { Ok = LerNumeroDoCsv(V, Numero) && Ok; D.Vezes = static_cast<int>(Numero); }
            else if (Coluna == "Prioridade") { Ok = LerNumeroDoCsv(V, Numero) && Ok; D.Prioridade = static_cast<int>(Numero); }
            else if (Coluna == "Duracao") Ok = LerNumeroDoCsv(V, D.Duracao) && Ok;
        }
        if (Ok && (!IdValido(D.Id) || !IdValido(D.Gatilho))) { Ok = false; Problema = "id ou gatilho vazios ou com espaço"; }
        if (Ok && D.Texto.empty()) { Ok = false; Problema = "sem texto"; }
        if (Ok && (D.Vezes < 1 || D.Duracao <= 0.f)) { Ok = false; Problema = "vezes e duração têm de ser positivas"; }
        if (Ok && AcharDica(Todas, D.Id)) { Ok = false; Problema = "id repetido: " + D.Id; }
        if (!Ok)
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + (Problema.empty() ? std::string("número ilegível") : Problema));
            continue;
        }
        Todas.push_back(D);
    }
    return Todas;
}

const FDica* AcharDica(const std::vector<FDica>& Todas, const std::string& Id)
{
    for (const FDica& D : Todas)
        if (MesmoId(D.Id, Id)) return &D;
    return nullptr;
}

int VezesVista(const FDicasVistas& Vistas, const std::string& Id)
{
    for (const std::pair<std::string, int>& Par : Vistas.Vezes)
        if (MesmoId(Par.first, Id)) return Par.second;
    return 0;
}

void AvisarGatilho(const std::vector<FDica>& Todas, const FDicasVistas& Vistas, FMostradorDeDicas& Mostrador,
                   const std::string& Gatilho, int Jogador, bool Urgente)
{
    for (const FDica& D : Todas)
    {
        if (!MesmoId(D.Gatilho, Gatilho) || VezesVista(Vistas, D.Id) >= D.Vezes || NaFilaOuNaTela(Mostrador, D.Id)) continue;
        FNaFila Nova;
        Nova.Id = D.Id;
        Nova.Jogador = Jogador;
        Nova.Urgente = Urgente;
        Mostrador.Fila.push_back(Nova);
    }
}

std::vector<FEventoDaDica> AvancarDicas(const std::vector<FDica>& Todas, FDicasVistas& Vistas,
                                        FMostradorDeDicas& Mostrador, float Dt)
{
    std::vector<FEventoDaDica> Eventos;
    const bool TemUrgente = std::any_of(Mostrador.Fila.begin(), Mostrador.Fila.end(),
                                        [](const FNaFila& F) { return F.Urgente; });
    if (!Mostrador.Atual.empty())
    {
        Mostrador.Resta -= Dt;
        if (Mostrador.Resta <= 0.f || TemUrgente)
        {
            Eventos.push_back({EEventoDaDica::Esconder, Mostrador.Atual, Mostrador.JogadorAtual});
            Mostrador.Atual.clear();
            Mostrador.JogadorAtual = -1;
            Mostrador.Respiro = RespiroEntreDicas;
        }
    }
    else
    {
        Mostrador.Respiro = std::max(0.f, Mostrador.Respiro - Dt);
    }

    // Quem esperou demais (ou sumiu da tabela) sai da fila.
    for (FNaFila& F : Mostrador.Fila) F.Esperando += Dt;
    Mostrador.Fila.erase(std::remove_if(Mostrador.Fila.begin(), Mostrador.Fila.end(), [&Todas](const FNaFila& F) {
        return F.Esperando > EsperaMaximaNaFila || AcharDica(Todas, F.Id) == nullptr;
    }), Mostrador.Fila.end());

    const bool AindaUrgente = std::any_of(Mostrador.Fila.begin(), Mostrador.Fila.end(),
                                          [](const FNaFila& F) { return F.Urgente; });
    if (Mostrador.Atual.empty() && (Mostrador.Respiro <= 0.f || AindaUrgente) && !Mostrador.Fila.empty())
    {
        size_t Melhor = 0;
        for (size_t i = 1; i < Mostrador.Fila.size(); ++i)
        {
            const FNaFila& Esta = Mostrador.Fila[i];
            const FNaFila& DaVez = Mostrador.Fila[Melhor];
            const bool Passa = Esta.Urgente != DaVez.Urgente
                ? Esta.Urgente
                : AcharDica(Todas, Esta.Id)->Prioridade > AcharDica(Todas, DaVez.Id)->Prioridade;
            if (Passa)
            {
                Melhor = i;
            }
        }
        const FDica* D = AcharDica(Todas, Mostrador.Fila[Melhor].Id);
        Mostrador.Atual = D->Id;
        Mostrador.JogadorAtual = Mostrador.Fila[Melhor].Jogador;
        Mostrador.Resta = D->Duracao;
        Mostrador.Respiro = 0.f;
        Mostrador.Fila.erase(Mostrador.Fila.begin() + static_cast<std::ptrdiff_t>(Melhor));
        ++*VezesDe(Vistas, D->Id);
        Eventos.push_back({EEventoDaDica::Mostrar, D->Id, Mostrador.JogadorAtual});
    }
    return Eventos;
}

void LimparMostrador(FMostradorDeDicas& Mostrador)
{
    Mostrador = FMostradorDeDicas();
}

bool LerLinhaDasDicas(FDicasVistas& Vistas, const std::string& Chave, const std::string& Valor)
{
    const std::string Prefixo = "dica.";
    if (Chave.compare(0, Prefixo.size(), Prefixo) != 0) return false;
    const std::string Id = Chave.substr(Prefixo.size());
    if (!IdValido(Id) || Valor.empty() || Valor.size() > 6) return true;
    for (const char C : Valor)
        if (C < '0' || C > '9') return true;
    *VezesDe(Vistas, Id) = std::atoi(Valor.c_str());
    return true;
}

std::string EscreverDicas(const FDicasVistas& Vistas)
{
    std::string T;
    for (const std::pair<std::string, int>& Par : Vistas.Vezes)
        T += "dica." + Par.first + "=" + std::to_string(Par.second) + "\n";
    return T;
}

} // namespace Regras
} // namespace PDS
