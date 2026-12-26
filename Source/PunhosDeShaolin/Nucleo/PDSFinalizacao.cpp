// PUNHOS DE SHAOLIN — as finalizações. Ver PDSFinalizacao.h.
#include "PDSFinalizacao.h"
#include "PDSIds.h"

#include <algorithm>

namespace PDS
{
namespace Regras
{

namespace
{
bool LerComando(const std::string& Texto, EComandoDeFinalizacao& Saida)
{
    if (Texto == "agarrar") Saida = EComandoDeFinalizacao::Agarrar;
    else if (Texto == "frente") Saida = EComandoDeFinalizacao::Frente;
    else if (Texto == "tras") Saida = EComandoDeFinalizacao::Tras;
    else if (Texto == "especial") Saida = EComandoDeFinalizacao::Especial;
    else return false;
    return true;
}

bool LerNatureza(const std::string& Texto, ENatureza& Saida)
{
    if (Texto == "pancada") Saida = ENatureza::Pancada;
    else if (Texto == "corte") Saida = ENatureza::Corte;
    else if (Texto == "fogo") Saida = ENatureza::Fogo;
    else return false;
    return true;
}

bool LerParte(const std::string& Texto, EParte& Saida)
{
    if (Texto == "cabeca") Saida = EParte::Cabeca;
    else if (Texto == "bracoEsquerdo") Saida = EParte::BracoEsquerdo;
    else if (Texto == "bracoDireito") Saida = EParte::BracoDireito;
    else if (Texto == "pernaEsquerda") Saida = EParte::PernaEsquerda;
    else if (Texto == "pernaDireita") Saida = EParte::PernaDireita;
    else return false;
    return true;
}

// "0.7:bracoDireito 1.9:cabeca". Vazio é válido (finalização sem corte).
bool LerCortes(const std::string& Texto, std::vector<FCorteNoRoteiro>& Saida)
{
    size_t Inicio = 0;
    while (Inicio < Texto.size())
    {
        size_t Fim = Texto.find(' ', Inicio);
        if (Fim == std::string::npos) Fim = Texto.size();
        const std::string Pedaco = Texto.substr(Inicio, Fim - Inicio);
        Inicio = Fim + 1;
        if (Pedaco.empty()) continue;
        const size_t DoisPontos = Pedaco.find(':');
        if (DoisPontos == std::string::npos) return false;
        FCorteNoRoteiro Corte;
        if (!LerNumeroDoCsv(Pedaco.substr(0, DoisPontos), Corte.Tempo)) return false;
        if (!LerParte(Pedaco.substr(DoisPontos + 1), Corte.Parte)) return false;
        Saida.push_back(Corte);
    }
    return true;
}
} // namespace

std::vector<FFinalizacao> LerFinalizacoes(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FFinalizacao> Todas;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FFinalizacao F;
        bool Ok = true;
        std::string Problema;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            float Numero = 0;
            if (Coluna == "Chave") F.Chave = V;
            else if (Coluna == "Lutador") F.Lutador = V;
            else if (Coluna == "Id") F.Id = V;
            else if (Coluna == "Nome") F.Nome = V;
            else if (Coluna == "Descricao") F.Descricao = V;
            else if (Coluna == "Comando") { if (!LerComando(V, F.Comando)) { Ok = false; Problema = "comando desconhecido: " + V; } }
            else if (Coluna == "Natureza") { if (!LerNatureza(V, F.Natureza)) { Ok = false; Problema = "natureza desconhecida: " + V; } }
            else if (Coluna == "Duracao") Ok = LerNumeroDoCsv(V, F.Duracao) && Ok;
            else if (Coluna == "Morte") Ok = LerNumeroDoCsv(V, F.Morte) && Ok;
            else if (Coluna == "Cortes") { if (!LerCortes(V, F.Cortes)) { Ok = false; Problema = "cortes ilegíveis: " + V; } }
            else if (Coluna == "Chi") { Ok = LerNumeroDoCsv(V, Numero) && Ok; F.Chi = static_cast<int>(Numero); }
            else if (Coluna == "Pontos") { Ok = LerNumeroDoCsv(V, Numero) && Ok; F.Pontos = static_cast<int>(Numero); }
            else if (Coluna == "LentaEm") Ok = LerNumeroDoCsv(V, F.LentaEm) && Ok;
            else if (Coluna == "LentaPor") Ok = LerNumeroDoCsv(V, F.LentaPor) && Ok;
            else if (Coluna == "Lugar") F.Lugar = V;
            else if (Coluna == "Chega") Ok = LerNumeroDoCsv(V, F.Chega) && Ok;
            else if (Coluna == "Solta") Ok = LerNumeroDoCsv(V, F.Solta) && Ok;
            else if (Coluna == "NoChefe") Ok = LerBooleanoDoCsv(V, F.NoChefe) && Ok;
        }
        std::stable_sort(F.Cortes.begin(), F.Cortes.end(),
                         [](const FCorteNoRoteiro& A, const FCorteNoRoteiro& B) { return A.Tempo < B.Tempo; });
        if (Ok && (F.Chave.empty() || F.Lutador.empty() || F.Id.empty())) { Ok = false; Problema = "sem chave, lutador ou id"; }
        if (Ok && (F.Duracao <= 0.f || F.Morte <= 0.f || F.Morte > F.Duracao)) { Ok = false; Problema = "a morte tem de vir antes do fim"; }
        if (Ok && !F.Cortes.empty() && F.Cortes.back().Tempo > F.Morte) { Ok = false; Problema = "corte depois da morte"; }
        if (Ok && F.LentaPor > 0.f && F.LentaEm + F.LentaPor > F.Duracao) { Ok = false; Problema = "câmera lenta passa do fim"; }
        if (Ok && (F.Comando == EComandoDeFinalizacao::Especial) != (F.Chi > 0)) { Ok = false; Problema = "só a do especial custa chi"; }
        if (Ok && !F.Lugar.empty() && (F.Chega <= 0.f || F.Solta < F.Chega || F.Morte <= F.Solta)) { Ok = false; Problema = "no lugar: chega, solta e morte, nesta ordem"; }
        if (Ok && !F.Lugar.empty() && F.Comando != EComandoDeFinalizacao::Agarrar) { Ok = false; Problema = "a do lugar é no botão de agarrar"; }
        if (!Ok)
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + (Problema.empty() ? std::string("número ilegível") : Problema));
            continue;
        }
        Todas.push_back(F);
    }
    return Todas;
}

EComandoDeFinalizacao ComandoPelaMira(float MiraParaOAlvo, float ForcaDaMira, bool Especial)
{
    if (Especial) return EComandoDeFinalizacao::Especial;
    if (ForcaDaMira < MiraMinima) return EComandoDeFinalizacao::Agarrar;
    if (MiraParaOAlvo >= CossenoDeFrente) return EComandoDeFinalizacao::Frente;
    if (MiraParaOAlvo <= -CossenoDeFrente) return EComandoDeFinalizacao::Tras;
    return EComandoDeFinalizacao::Agarrar;
}

const FFinalizacao* EscolherFinalizacao(const std::vector<FFinalizacao>& Todas, const std::string& Lutador,
                                        EComandoDeFinalizacao Comando, int Chi, bool AlvoChefe)
{
    auto Achar = [&](EComandoDeFinalizacao C) -> const FFinalizacao*
    {
        for (const FFinalizacao& F : Todas)
            if (F.Lugar.empty() && MesmoId(F.Lutador, Lutador) && F.Comando == C && (!AlvoChefe || F.NoChefe)) return &F;
        return nullptr;
    };
    if (Comando == EComandoDeFinalizacao::Especial)
    {
        const FFinalizacao* F = Achar(Comando);
        return F && Chi >= F->Chi ? F : nullptr;
    }
    if (const FFinalizacao* F = Achar(Comando)) return F;
    return Achar(EComandoDeFinalizacao::Agarrar);
}

const FFinalizacao* EscolherNoLugar(const std::vector<FFinalizacao>& Todas, const std::string& Lutador,
                                    EComandoDeFinalizacao Comando, const std::string& Lugar, bool AlvoChefe)
{
    if (Lugar.empty() || (Comando != EComandoDeFinalizacao::Agarrar && Comando != EComandoDeFinalizacao::Frente)) return nullptr;
    const FFinalizacao* DeTodos = nullptr;
    for (const FFinalizacao& F : Todas)
    {
        if (!MesmoId(F.Lugar, Lugar) || (AlvoChefe && !F.NoChefe)) continue;
        if (MesmoId(F.Lutador, Lutador)) return &F;
        if (!DeTodos && F.Lutador == "todos") DeTodos = &F;
    }
    return DeTodos;
}

FPassoNoLugar PassoNoLugar(const FFinalizacao& F, float Tempo)
{
    FPassoNoLugar Passo;
    const float T = F.Chega > 0.f ? std::min(1.f, std::max(0.f, Tempo / F.Chega)) : 1.f;
    Passo.Arrasto = T * T * (3.f - 2.f * T);
    const float Voo = F.Morte > F.Solta ? (Tempo - F.Solta) / (F.Morte - F.Solta) : 1.f;
    Passo.Voo = std::min(1.f, std::max(0.f, Voo));
    Passo.Altura = 4.f * AlturaDoVooNoLugar * Passo.Voo * (1.f - Passo.Voo);
    return Passo;
}

int FinalizouCom(FCombo& Combo, int PontosDoInimigo, const FFinalizacao& Finalizacao)
{
    const int Pontos = PontosBaseDaFinalizacao + 2 * PontosDoInimigo + std::max(0, Finalizacao.Pontos);
    Combo.Pontos += Pontos;
    Combo.Chi = Finalizacao.Chi > 0 ? std::max(0, Combo.Chi - Finalizacao.Chi) : ChiMaximo;
    return Pontos;
}

FRoteiro ComecarRoteiro(const FFinalizacao& Finalizacao)
{
    FRoteiro R;
    R.Finalizacao = Finalizacao;
    return R;
}

std::vector<FEventoDaFinalizacao> AvancarRoteiro(FRoteiro& R, float Dt)
{
    std::vector<FEventoDaFinalizacao> Eventos;
    if (R.Acabou) return Eventos;
    R.Tempo += std::max(0.f, Dt);
    const FFinalizacao& F = R.Finalizacao;
    const bool TemLenta = F.LentaPor > 0.f;
    auto Evento = [&Eventos](EEventoDaFinalizacao Tipo, EParte Parte)
    {
        FEventoDaFinalizacao E;
        E.Tipo = Tipo;
        E.Parte = Parte;
        Eventos.push_back(E);
    };
    // Em ordem de tempo; no mesmo instante: lenta, cortes, morte, fim da lenta, fim.
    for (;;)
    {
        float Menor = R.Tempo + 1.f;
        int Qual = -1;
        auto Considerar = [&](bool Pendente, float Quando, int Id)
        {
            if (Pendente && Quando <= R.Tempo && Quando < Menor) { Menor = Quando; Qual = Id; }
        };
        Considerar(TemLenta && !R.LentaComecou, F.LentaEm, 0);
        Considerar(R.ProximoCorte < F.Cortes.size(), R.ProximoCorte < F.Cortes.size() ? F.Cortes[R.ProximoCorte].Tempo : 0.f, 1);
        Considerar(!R.Morreu, F.Morte, 2);
        Considerar(TemLenta && R.LentaComecou && !R.LentaTerminou, F.LentaEm + F.LentaPor, 3);
        const bool Pendente = R.ProximoCorte < F.Cortes.size() || !R.Morreu || (TemLenta && !R.LentaTerminou);
        Considerar(!Pendente, F.Duracao, 4);
        if (Qual < 0) break;
        switch (Qual)
        {
        case 0: R.LentaComecou = true; Evento(EEventoDaFinalizacao::ComecarLenta, EParte::Nenhuma); break;
        case 1: Evento(EEventoDaFinalizacao::Corte, F.Cortes[R.ProximoCorte].Parte); ++R.ProximoCorte; break;
        case 2: R.Morreu = true; Evento(EEventoDaFinalizacao::Morte, EParte::Nenhuma); break;
        case 3: R.LentaTerminou = true; Evento(EEventoDaFinalizacao::TerminarLenta, EParte::Nenhuma); break;
        default:
            // O fim só vem com nada pendente (corte, morte e lenta acontecem antes, mesmo se a tabela errar).
            R.Acabou = true;
            Evento(EEventoDaFinalizacao::Fim, EParte::Nenhuma);
            return Eventos;
        }
    }
    return Eventos;
}

} // namespace Regras
} // namespace PDS
