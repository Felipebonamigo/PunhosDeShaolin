// PUNHOS DE SHAOLIN — a fase. Ver PDSFase.h.
#include "PDSFase.h"

#include <algorithm>
#include <cstdlib>

namespace PDS
{
namespace Regras
{

std::vector<FFase> LerFases(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FFase> Fases;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FFase F;
        bool Ok = true;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            float Numero = 0;
            if (Cabecalho[c] == "Numero") { Ok = Ok && LerNumeroDoCsv(V, Numero); F.Numero = static_cast<int>(Numero); }
            else if (Cabecalho[c] == "Nome") F.Nome = V;
            else if (Cabecalho[c] == "Cenario") F.Cenario = V;
            else if (Cabecalho[c] == "Comprimento") Ok = Ok && LerNumeroDoCsv(V, F.Comprimento);
            else if (Cabecalho[c] == "Mapa") F.Mapa = V;
        }
        if (!Ok || F.Comprimento <= 0)
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": fase inválida");
            continue;
        }
        Fases.push_back(F);
    }
    return Fases;
}

namespace
{
// "sombrax2 garrax1" → (sombra, 2), (garra, 1). Falso se algum pedaço não é "<tipo>x<quantidade>".
bool LerListaDeInimigos(const std::string& Texto, std::vector<std::pair<std::string, int>>& Saida)
{
    size_t Inicio = 0;
    while (Inicio < Texto.size())
    {
        size_t Fim = Texto.find(' ', Inicio);
        if (Fim == std::string::npos) Fim = Texto.size();
        const std::string Pedaco = Texto.substr(Inicio, Fim - Inicio);
        Inicio = Fim + 1;
        if (Pedaco.empty()) continue;
        const size_t X = Pedaco.rfind('x');
        if (X == std::string::npos || X == 0 || X + 1 >= Pedaco.size()) return false;
        char* FimDoNumero = nullptr;
        const long Quantidade = std::strtol(Pedaco.c_str() + X + 1, &FimDoNumero, 10);
        if (*FimDoNumero != '\0' || Quantidade <= 0) return false;
        Saida.emplace_back(Pedaco.substr(0, X), static_cast<int>(Quantidade));
    }
    return true;
}
} // namespace

std::vector<FOnda> LerOndas(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FOnda> Ondas;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FOnda O;
        bool Ok = true;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            float Numero = 0;
            if (Cabecalho[c] == "Fase") { Ok = Ok && LerNumeroDoCsv(V, Numero); O.Fase = static_cast<int>(Numero); }
            else if (Cabecalho[c] == "Ordem") { Ok = Ok && LerNumeroDoCsv(V, Numero); O.Ordem = static_cast<int>(Numero); }
            else if (Cabecalho[c] == "Distancia") Ok = Ok && LerNumeroDoCsv(V, O.Distancia);
            else if (Cabecalho[c] == "Inimigos") Ok = Ok && LerListaDeInimigos(V, O.Inimigos);
            else if (Cabecalho[c] == "Chefe") O.Chefe = V;
        }
        if (!Ok)
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": onda inválida");
            continue;
        }
        Ondas.push_back(O);
    }
    std::stable_sort(Ondas.begin(), Ondas.end(), [](const FOnda& A, const FOnda& B)
        { return A.Fase != B.Fase ? A.Fase < B.Fase : A.Ordem < B.Ordem; });
    return Ondas;
}

const FFase* AcharFase(const std::vector<FFase>& Fases, int Numero)
{
    for (const FFase& F : Fases)
        if (F.Numero == Numero) return &F;
    return nullptr;
}

std::vector<FOnda> OndasDaFase(const std::vector<FOnda>& Ondas, int Fase)
{
    std::vector<FOnda> Saida;
    for (const FOnda& O : Ondas)
        if (O.Fase == Fase) Saida.push_back(O);
    return Saida;
}

float LadoLivreNaEntrada(float Sorteado, const std::vector<FPlano>& Ocupados, float MeiaProfundidade)
{
    const auto Livre = [&Ocupados](float Lado)
    {
        for (const FPlano& Quem : Ocupados)
        {
            const float Longe = Lado - Quem.Y;
            if (Quem.X * Quem.X + Longe * Longe < EspacoNaEntrada * EspacoNaEntrada)
            {
                return false;
            }
        }
        return true;
    };
    constexpr float Passo = 10.f;
    for (int i = 0; static_cast<float>(i) * Passo <= 2.f * MeiaProfundidade; ++i)
    {
        for (const float Lado : { Sorteado + static_cast<float>(i) * Passo, Sorteado - static_cast<float>(i) * Passo })
        {
            if (Lado >= -MeiaProfundidade && Lado <= MeiaProfundidade && Livre(Lado))
            {
                return Lado;
            }
        }
    }
    return Sorteado;
}

std::vector<std::string> QuemNasce(const FOnda& Onda, int Jogadores)
{
    std::vector<std::string> Lista;
    for (const auto& Grupo : Onda.Inimigos)
        for (int i = 0; i < Grupo.second; ++i) Lista.push_back(Grupo.first);
    // Um a mais por jogador além do primeiro, revezando os tipos da onda (onda só de chefe: Sombras).
    for (int Extra = 0; Extra < std::min(Jogadores, MaximoDeJogadores) - 1; ++Extra)
    {
        const size_t Tipos = Onda.Inimigos.size();
        Lista.push_back(Tipos == 0 ? std::string("sombra") : Onda.Inimigos[static_cast<size_t>(Extra) % Tipos].first);
    }
    return Lista;
}

EEventoDaFase AvancarFase(FEstadoDaFase& Estado, const std::vector<FOnda>& OndasDaFase, float Comprimento,
                          float Avanco, float Media, int InimigosVivos)
{
    const int Total = static_cast<int>(OndasDaFase.size());
    if (Estado.Travado)
    {
        if (InimigosVivos > 0) return EEventoDaFase::Nada;
        Estado.Travado = false;
        ++Estado.Onda;
        return Estado.Onda >= Total ? EEventoDaFase::CaminhoLivre : EEventoDaFase::OndaVencida;
    }
    if (Estado.Onda < Total && Avanco >= OndasDaFase[static_cast<size_t>(Estado.Onda)].Distancia)
    {
        Estado.Travado = true;
        // A arena fica onde o jogador está, sem passar do fim da fase.
        const float Meia = LarguraDaArena * 0.5f;
        Estado.CentroDaArena = std::min(std::max(Media, Meia), std::max(Meia, Comprimento - Meia));
        return EEventoDaFase::OndaComecou;
    }
    if (!Estado.Concluida && Estado.Onda >= Total && Avanco >= Comprimento - FolgaDoFim)
    {
        Estado.Concluida = true;
        return EEventoDaFase::FaseConcluida;
    }
    return EEventoDaFase::Nada;
}

void LimitesDoJogador(const FEstadoDaFase& Estado, float Comprimento, float& Minimo, float& Maximo)
{
    if (Estado.Travado)
    {
        // Um pouco para dentro da borda, para o jogador não sumir da câmera (24 px).
        const float Meia = LarguraDaArena * 0.5f - 60.f;
        Minimo = Estado.CentroDaArena - Meia;
        Maximo = Estado.CentroDaArena + Meia;
        return;
    }
    Minimo = 0.f;
    Maximo = Comprimento;
}

float EixoDoJogado(const FEstadoDaFase& Estado, float Antes, float Agora)
{
    if (!Estado.Travado) return Agora;
    const float Meia = LarguraDaArena * 0.5f;
    const float Minimo = std::min(Estado.CentroDaArena - Meia, Antes);
    const float Maximo = std::max(Estado.CentroDaArena + Meia, Antes);
    return std::max(Minimo, std::min(Maximo, Agora));
}

float EixoNaArena(const FEstadoDaFase& Estado, float Eixo)
{
    if (!Estado.Travado) return Eixo;
    float Minimo = 0.f, Maximo = 0.f;
    LimitesDoJogador(Estado, 0.f, Minimo, Maximo);
    return std::max(Minimo, std::min(Maximo, Eixo));
}

EDepoisDaMorte DepoisDaMorte(float TempoMorto, int Vidas)
{
    if (TempoMorto < TempoParaRenascer) return EDepoisDaMorte::Esperar;
    return Vidas > 0 ? EDepoisDaMorte::Renascer : EDepoisDaMorte::Fora;
}

bool FimDeJogo(const std::vector<FSituacaoDoJogador>& Jogadores)
{
    if (Jogadores.empty()) return false;
    for (const FSituacaoDoJogador& J : Jogadores)
        if (J.Vivo || J.Vidas > 0) return false;
    return true;
}

EItem SortearItem(bool Chefe, bool AlguemPrecisaDeVida, FAleatorio& Rng)
{
    if (Chefe || !Rng.Chance(ChanceDeItem)) return EItem::Nenhum;
    return AlguemPrecisaDeVida ? EItem::Cha : EItem::Pergaminho;
}

void PegarItem(EItem Item, float& Vida, float VidaMax, FCombo& Combo)
{
    if (Item == EItem::Nenhum) return;
    if (Item == EItem::Cha) Vida = std::min(VidaMax, Vida + VidaDoCha);
    else Combo.Chi = std::min(ChiMaximo, Combo.Chi + ChiDoPergaminho);
    Combo.Pontos += PontosDoItem;
}

} // namespace Regras
} // namespace PDS
