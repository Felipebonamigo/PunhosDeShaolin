// PUNHOS DE SHAOLIN — o golpe final de cada chefe (ver PDSGolpeFinal.h).
#include "PDSGolpeFinal.h"
#include "PDSIds.h"

#include <algorithm>
#include <cstdlib>

namespace PDS
{
namespace Regras
{

bool LerBotaoDoFim(const std::string& Texto, EBotaoDoFim& Saida)
{
    if (Texto == "soco") { Saida = EBotaoDoFim::Soco; return true; }
    if (Texto == "chute") { Saida = EBotaoDoFim::Chute; return true; }
    if (Texto == "agarrar") { Saida = EBotaoDoFim::Agarrar; return true; }
    if (Texto == "defesa") { Saida = EBotaoDoFim::Defesa; return true; }
    if (Texto == "poder") { Saida = EBotaoDoFim::Poder; return true; }
    return false;
}

namespace
{
// "0.7:soco 1.3:chute"
bool LerPassos(const std::string& Texto, std::vector<FPassoDoFim>& Saida)
{
    size_t i = 0;
    while (i < Texto.size())
    {
        while (i < Texto.size() && Texto[i] == ' ') ++i;
        if (i >= Texto.size()) break;
        size_t Fim = Texto.find(' ', i);
        if (Fim == std::string::npos) Fim = Texto.size();
        const std::string Pedaco = Texto.substr(i, Fim - i);
        const size_t DoisPontos = Pedaco.find(':');
        if (DoisPontos == std::string::npos) return false;
        FPassoDoFim Passo;
        if (!LerNumeroDoCsv(Pedaco.substr(0, DoisPontos), Passo.Tempo)) return false;
        if (!LerBotaoDoFim(Pedaco.substr(DoisPontos + 1), Passo.Botao)) return false;
        Saida.push_back(Passo);
        i = Fim;
    }
    return true;
}

bool PodeTentar(const FCenaFinal& Cena, int Passo, int Monge)
{
    const int Dono = MongeDoPasso(Cena, Passo);
    if (Dono >= 0 && Dono != Monge) return false;
    return (Cena.PerdeuOPasso & (1 << Monge)) == 0;
}

bool AlguemAindaPode(const FCenaFinal& Cena, int Passo)
{
    for (int m = 0; m < Cena.Monges; ++m)
        if (PodeTentar(Cena, Passo, m)) return true;
    return false;
}
} // namespace

std::vector<FGolpeFinal> LerGolpesFinais(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FGolpeFinal> Todos;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FGolpeFinal G;
        bool Ok = true;
        std::string Problema;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            float Numero = 0;
            if (Coluna == "Chefe") G.Chefe = V;
            else if (Coluna == "Id") G.Id = V;
            else if (Coluna == "Nome") G.Nome = V;
            else if (Coluna == "Duracao") Ok = LerNumeroDoCsv(V, G.Duracao) && Ok;
            else if (Coluna == "Passos") { if (!LerPassos(V, G.Passos)) { Ok = false; Problema = "passos ilegíveis: " + V; } }
            else if (Coluna == "Janela") Ok = LerNumeroDoCsv(V, G.Janela) && Ok;
            else if (Coluna == "PontosPorPasso") { Ok = LerNumeroDoCsv(V, Numero) && Ok; G.PontosPorPasso = static_cast<int>(Numero); }
            else if (Coluna == "PontosPerfeito") { Ok = LerNumeroDoCsv(V, Numero) && Ok; G.PontosPerfeito = static_cast<int>(Numero); }
            else if (Coluna == "Alterna") Ok = LerBooleanoDoCsv(V, G.Alterna) && Ok;
        }
        if (Ok && (G.Chefe.empty() || G.Id.empty())) { Ok = false; Problema = "sem chefe ou sem id"; }
        if (Ok && G.Passos.empty()) { Ok = false; Problema = "sem passos"; }
        if (Ok && G.Janela <= 0.f) { Ok = false; Problema = "janela tem de ser positiva"; }
        if (Ok)
        {
            float Anterior = -1e9f;
            for (const FPassoDoFim& P : G.Passos)
            {
                if (P.Tempo - G.Janela < 0.f || P.Tempo - Anterior < 2.f * G.Janela - 1e-4f || P.Tempo + G.Janela > G.Duracao)
                {
                    Ok = false;
                    Problema = "passos fora de ordem, com janelas encostadas ou fora da cena";
                    break;
                }
                Anterior = P.Tempo;
            }
        }
        if (!Ok)
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + (Problema.empty() ? std::string("número ilegível") : Problema));
            continue;
        }
        Todos.push_back(G);
    }
    return Todos;
}

const FGolpeFinal* AcharGolpeFinal(const std::vector<FGolpeFinal>& Todos, const std::string& Chefe)
{
    for (const FGolpeFinal& G : Todos)
        if (MesmoId(G.Chefe, Chefe)) return &G;
    return nullptr;
}

FCenaFinal ComecarCenaFinal(const FGolpeFinal& Golpe, int Monges)
{
    FCenaFinal Cena;
    Cena.Golpe = Golpe;
    Cena.Monges = std::max(1, std::min(MaximoDeMongesNoFim, Monges));
    Cena.Resultados.assign(Golpe.Passos.size(), EResultadoDoPasso::Pendente);
    Cena.Mostrado.assign(Golpe.Passos.size(), false);
    return Cena;
}

int MongeDoPasso(const FCenaFinal& Cena, int Passo)
{
    if (!Cena.Golpe.Alterna || Cena.Monges <= 1 || Passo < 0) return -1;
    return Passo % Cena.Monges;
}

int PassoAtual(const FCenaFinal& Cena)
{
    for (size_t i = 0; i < Cena.Resultados.size(); ++i)
        if (Cena.Resultados[i] == EResultadoDoPasso::Pendente) return static_cast<int>(i);
    return -1;
}

std::vector<FEventoDaCena> AvancarCenaFinal(FCenaFinal& Cena, float Dt)
{
    std::vector<FEventoDaCena> Eventos;
    if (Cena.Acabou) return Eventos;
    Cena.Tempo += Dt;
    for (size_t i = 0; i < Cena.Golpe.Passos.size(); ++i)
    {
        const FPassoDoFim& P = Cena.Golpe.Passos[i];
        const int Passo = static_cast<int>(i);
        if (!Cena.Mostrado[i] && Cena.Tempo >= P.Tempo - AvisoDoPasso)
        {
            Cena.Mostrado[i] = true;
            Eventos.push_back({EEventoDaCena::Mostrar, Passo, MongeDoPasso(Cena, Passo)});
        }
        if (Cena.Resultados[i] == EResultadoDoPasso::Pendente && Cena.Tempo > P.Tempo + Cena.Golpe.Janela)
        {
            Cena.Resultados[i] = EResultadoDoPasso::Errou;
            Cena.PerdeuOPasso = 0;
            Eventos.push_back({EEventoDaCena::Errou, Passo, -1});
        }
    }
    if (Cena.Tempo >= Cena.Golpe.Duracao)
    {
        Cena.Acabou = true;
        Eventos.push_back({EEventoDaCena::Fim, -1, -1});
    }
    return Eventos;
}

std::vector<FEventoDaCena> ApertarNaCena(FCenaFinal& Cena, int Monge, EBotaoDoFim Botao)
{
    std::vector<FEventoDaCena> Eventos;
    if (Cena.Acabou || Monge < 0 || Monge >= Cena.Monges) return Eventos;
    const int Passo = PassoAtual(Cena);
    if (Passo < 0 || !PodeTentar(Cena, Passo, Monge)) return Eventos;
    const FPassoDoFim& P = Cena.Golpe.Passos[static_cast<size_t>(Passo)];
    if (Cena.Tempo < P.Tempo - AvisoDoPasso || Cena.Tempo > P.Tempo + Cena.Golpe.Janela) return Eventos;

    const bool NaJanela = Cena.Tempo >= P.Tempo - Cena.Golpe.Janela;
    if (NaJanela && Botao == P.Botao)
    {
        Cena.Resultados[static_cast<size_t>(Passo)] = EResultadoDoPasso::Acertou;
        Cena.PerdeuOPasso = 0;
        ++Cena.Acertos;
        Eventos.push_back({EEventoDaCena::Acertou, Passo, Monge});
        return Eventos;
    }
    // Botão errado, ou o certo cedo demais (com o botão já aceso).
    Cena.PerdeuOPasso |= (1 << Monge);
    Eventos.push_back({EEventoDaCena::Vacilou, Passo, Monge});
    if (!AlguemAindaPode(Cena, Passo))
    {
        Cena.Resultados[static_cast<size_t>(Passo)] = EResultadoDoPasso::Errou;
        Cena.PerdeuOPasso = 0;
        Eventos.push_back({EEventoDaCena::Errou, Passo, Monge});
    }
    return Eventos;
}

bool CenaPerfeita(const FCenaFinal& Cena)
{
    return !Cena.Golpe.Passos.empty() && Cena.Acertos == static_cast<int>(Cena.Golpe.Passos.size());
}

int PontosDaCena(const FCenaFinal& Cena)
{
    return Cena.Acertos * Cena.Golpe.PontosPorPasso + (CenaPerfeita(Cena) ? Cena.Golpe.PontosPerfeito : 0);
}

} // namespace Regras
} // namespace PDS
