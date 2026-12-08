// PUNHOS DE SHAOLIN — progresso e escolha. Ver PDSProgresso.h.
#include "PDSProgresso.h"

#include <algorithm>
#include <cstdlib>

namespace PDS
{
namespace Regras
{

namespace
{
bool LerInteiro(const std::string& Texto, long long& Saida)
{
    if (Texto.empty()) return false;
    char* Fim = nullptr;
    const long long Valor = std::strtoll(Texto.c_str(), &Fim, 10);
    if (*Fim != '\0') return false;
    Saida = Valor;
    return true;
}

bool LerFracao(const std::string& Texto, float& Saida)
{
    float Valor = 0;
    if (Texto.empty() || !LerNumeroDoCsv(Texto, Valor) || Valor != Valor) return false;   // NaN não passa
    Saida = std::min(1.f, std::max(0.f, Valor));
    return true;
}

void LerSimNao(const std::string& Texto, bool& Saida)
{
    if (Texto == "sim") Saida = true;
    else if (Texto == "nao") Saida = false;
}

void Contador(const std::string& Texto, long long& Saida)
{
    long long Valor = 0;
    if (LerInteiro(Texto, Valor) && Valor >= 0) Saida = Valor;
}

const char* NomeDoNivel(ENivelDeDificuldade N)
{
    switch (N)
    {
    case ENivelDeDificuldade::Facil: return "facil";
    case ENivelDeDificuldade::Dificil: return "dificil";
    case ENivelDeDificuldade::Normal: break;
    }
    return "normal";
}
} // namespace

FProgresso LerProgresso(const std::string& Texto)
{
    FProgresso P;
    size_t Inicio = 0;
    while (Inicio < Texto.size())
    {
        size_t Fim = Texto.find('\n', Inicio);
        if (Fim == std::string::npos) Fim = Texto.size();
        std::string Linha = Texto.substr(Inicio, Fim - Inicio);
        Inicio = Fim + 1;
        if (!Linha.empty() && Linha.back() == '\r') Linha.pop_back();
        const size_t Igual = Linha.find('=');
        if (Linha.empty() || Linha[0] == '#' || Igual == std::string::npos) continue;
        const std::string Chave = Linha.substr(0, Igual);
        const std::string V = Linha.substr(Igual + 1);
        long long Numero = 0;

        if (Chave == "fase") { if (LerInteiro(V, Numero)) P.FaseAlcancada = static_cast<int>(std::min<long long>(UltimaFase, std::max<long long>(1, Numero))); }
        else if (Chave == "recorde") Contador(V, P.Recorde);
        else if (Chave == "dificuldade")
        {
            if (V == "facil") P.Dificuldade = ENivelDeDificuldade::Facil;
            else if (V == "dificil") P.Dificuldade = ENivelDeDificuldade::Dificil;
            else if (V == "normal") P.Dificuldade = ENivelDeDificuldade::Normal;
        }
        else if (Chave == "musica") LerFracao(V, P.Opcoes.Musica);
        else if (Chave == "efeitos") LerFracao(V, P.Opcoes.Efeitos);
        else if (Chave == "tremor") LerSimNao(V, P.Opcoes.Tremor);
        else if (Chave == "telaCheia") LerSimNao(V, P.Opcoes.TelaCheia);
        else if (Chave == "sangue") LerSimNao(V, P.Opcoes.Sangue);
        else if (Chave == "qualidade") { if (V == "media") P.Opcoes.Qualidade = EQualidade::Media; else if (V == "alta") P.Opcoes.Qualidade = EQualidade::Alta; }
        else if (Chave == "inimigos") Contador(V, P.Estatisticas.Inimigos);
        else if (Chave == "finalizacoes") Contador(V, P.Estatisticas.Finalizacoes);
        else if (Chave == "maiorCombo") Contador(V, P.Estatisticas.MaiorCombo);
        else if (Chave == "itens") Contador(V, P.Estatisticas.Itens);
        else if (Chave == "mortes") Contador(V, P.Estatisticas.Mortes);
        else if (Chave == "tempoJogado") Contador(V, P.Estatisticas.TempoJogado);
        else if (Chave == "fasesConcluidas") Contador(V, P.Estatisticas.FasesConcluidas);
        else if (Chave == "vitorias") Contador(V, P.Estatisticas.Vitorias);
        else if (Chave == "partidas") Contador(V, P.Estatisticas.Partidas);
    }
    P.Versao = VersaoDoProgresso;
    return P;
}

std::string EscreverProgresso(const FProgresso& P)
{
    auto SimNao = [](bool B) { return std::string(B ? "sim" : "nao"); };
    auto Fracao = [](float F) { return std::to_string(static_cast<int>(F * 100.f + 0.5f) / 100.0).substr(0, 4); };
    std::string T = "# Punhos de Shaolin: progresso. Pode editar; o que estiver errado volta ao padrão.\n";
    T += "versao=" + std::to_string(P.Versao) + "\n";
    T += "fase=" + std::to_string(P.FaseAlcancada) + "\n";
    T += "recorde=" + std::to_string(P.Recorde) + "\n";
    T += std::string("dificuldade=") + NomeDoNivel(P.Dificuldade) + "\n";
    T += "musica=" + Fracao(P.Opcoes.Musica) + "\n";
    T += "efeitos=" + Fracao(P.Opcoes.Efeitos) + "\n";
    T += "tremor=" + SimNao(P.Opcoes.Tremor) + "\n";
    T += "telaCheia=" + SimNao(P.Opcoes.TelaCheia) + "\n";
    T += "sangue=" + SimNao(P.Opcoes.Sangue) + "\n";
    T += std::string("qualidade=") + (P.Opcoes.Qualidade == EQualidade::Media ? "media" : "alta") + "\n";
    const FEstatisticas& E = P.Estatisticas;
    T += "inimigos=" + std::to_string(E.Inimigos) + "\n";
    T += "finalizacoes=" + std::to_string(E.Finalizacoes) + "\n";
    T += "maiorCombo=" + std::to_string(E.MaiorCombo) + "\n";
    T += "itens=" + std::to_string(E.Itens) + "\n";
    T += "mortes=" + std::to_string(E.Mortes) + "\n";
    T += "tempoJogado=" + std::to_string(E.TempoJogado) + "\n";
    T += "fasesConcluidas=" + std::to_string(E.FasesConcluidas) + "\n";
    T += "vitorias=" + std::to_string(E.Vitorias) + "\n";
    T += "partidas=" + std::to_string(E.Partidas) + "\n";
    return T;
}

void RegistrarFaseAlcancada(FProgresso& Progresso, int Fase)
{
    Progresso.FaseAlcancada = std::max(Progresso.FaseAlcancada, std::min(UltimaFase, Fase));
}

bool RegistrarRecorde(FProgresso& Progresso, long long Pontos)
{
    if (Pontos <= Progresso.Recorde) return false;
    Progresso.Recorde = Pontos;
    return true;
}

void ApagarProgresso(FProgresso& Progresso)
{
    const FOpcoes Opcoes = Progresso.Opcoes;
    Progresso = FProgresso();
    Progresso.Opcoes = Opcoes;
}

FDificuldade DificuldadeDoNivel(ENivelDeDificuldade Nivel)
{
    switch (Nivel)
    {
    case ENivelDeDificuldade::Facil: return FDificuldade::Facil();
    case ENivelDeDificuldade::Dificil: return FDificuldade::Dificil();
    case ENivelDeDificuldade::Normal: break;
    }
    return FDificuldade::Normal();
}

std::vector<EItemDoMenu> ItensDoMenu(const FProgresso& Progresso)
{
    std::vector<EItemDoMenu> Itens = { EItemDoMenu::NovoJogo };
    if (Progresso.FaseAlcancada > 1) Itens.push_back(EItemDoMenu::Continuar);
    Itens.push_back(EItemDoMenu::Opcoes);
    Itens.push_back(EItemDoMenu::Sair);
    return Itens;
}

void MudarMonge(FEscolha& Escolha, int Jogador, int Passo)
{
    const int Total = static_cast<int>(Escolha.Monges.size());
    if (Total == 0) return;
    int& Atual = Jogador == 1 ? Escolha.Jogador1 : Escolha.Jogador2;
    const bool Travado = Jogador == 1 ? Escolha.Jogador1Confirmou : (!Escolha.Jogador2Entrou || Escolha.Jogador2Confirmou);
    if (Travado) return;
    Atual = ((Atual + Passo) % Total + Total) % Total;
}

void ConfirmarMonge(FEscolha& Escolha, int Jogador)
{
    if (Jogador == 1) Escolha.Jogador1Confirmou = true;
    else if (Escolha.Jogador2Entrou) Escolha.Jogador2Confirmou = true;
}

void EntrarJogador2(FEscolha& Escolha)
{
    if (Escolha.Jogador2Entrou) return;
    Escolha.Jogador2Entrou = true;
    Escolha.Jogador2Confirmou = false;
    const int Total = static_cast<int>(Escolha.Monges.size());
    Escolha.Jogador2 = Total > 1 ? (Escolha.Jogador1 + 1) % Total : 0;
}

bool VoltarNaEscolha(FEscolha& Escolha)
{
    if (Escolha.Jogador2Confirmou) { Escolha.Jogador2Confirmou = false; return true; }
    if (Escolha.Jogador2Entrou) { Escolha.Jogador2Entrou = false; return true; }
    if (Escolha.Jogador1Confirmou) { Escolha.Jogador1Confirmou = false; return true; }
    return false;
}

bool EscolhaPronta(const FEscolha& Escolha)
{
    return Escolha.Jogador1Confirmou && (!Escolha.Jogador2Entrou || Escolha.Jogador2Confirmou);
}

std::vector<std::string> MongesEscolhidos(const FEscolha& Escolha)
{
    std::vector<std::string> Lista;
    if (Escolha.Monges.empty()) return Lista;
    Lista.push_back(Escolha.Monges[static_cast<size_t>(Escolha.Jogador1)]);
    if (Escolha.Jogador2Entrou) Lista.push_back(Escolha.Monges[static_cast<size_t>(Escolha.Jogador2)]);
    return Lista;
}

float VidaAoEntrarNaFase(const FJogadorSalvo& Salvo, float VidaMax)
{
    return std::max(VidaMax * VidaMinimaNaProximaFase, std::min(VidaMax, Salvo.Vida));
}

} // namespace Regras
} // namespace PDS
