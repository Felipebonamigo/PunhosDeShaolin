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

bool LerTipoDeLuta(const std::string& Texto, ETipoDeLuta& Saida)
{
    if (Texto.empty() || Texto == "cerco") { Saida = ETipoDeLuta::Cerco; return true; }
    if (Texto == "ocupados") { Saida = ETipoDeLuta::Ocupados; return true; }
    if (Texto == "passagem") { Saida = ETipoDeLuta::Passagem; return true; }
    if (Texto == "emboscada") { Saida = ETipoDeLuta::Emboscada; return true; }
    if (Texto == "correndo") { Saida = ETipoDeLuta::Correndo; return true; }
    if (Texto == "fuga") { Saida = ETipoDeLuta::Fuga; return true; }
    if (Texto == "chefeMenor") { Saida = ETipoDeLuta::ChefeMenor; return true; }
    return false;
}

// "0:-60 120:70" → (0, -60), (120, 70).
bool LerLugares(const std::string& Texto, std::vector<FLugarDaLuta>& Saida)
{
    size_t Inicio = 0;
    while (Inicio < Texto.size())
    {
        size_t Fim = Texto.find(' ', Inicio);
        if (Fim == std::string::npos) Fim = Texto.size();
        const std::string Pedaco = Texto.substr(Inicio, Fim - Inicio);
        Inicio = Fim + 1;
        if (Pedaco.empty()) continue;
        const size_t Meio = Pedaco.find(':');
        FLugarDaLuta Lugar;
        if (Meio == std::string::npos || !LerNumeroDoCsv(Pedaco.substr(0, Meio), Lugar.Eixo)
            || !LerNumeroDoCsv(Pedaco.substr(Meio + 1), Lugar.Lado)) return false;
        Saida.push_back(Lugar);
    }
    return true;
}
} // namespace

bool JaEstavamAli(ETipoDeLuta Tipo)
{
    return Tipo == ETipoDeLuta::Ocupados || Tipo == ETipoDeLuta::Passagem || Tipo == ETipoDeLuta::Fuga;
}

bool Tranca(const FOnda& Onda)
{
    return !Onda.Chefe.empty() || Onda.Tipo == ETipoDeLuta::Cerco || Onda.Tipo == ETipoDeLuta::ChefeMenor;
}

bool FaseViva(const std::vector<FOnda>& OndasDaFase)
{
    return std::any_of(OndasDaFase.begin(), OndasDaFase.end(), [](const FOnda& O) { return O.Tipo != ETipoDeLuta::Cerco; });
}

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
            else if (Cabecalho[c] == "Tipo") Ok = Ok && LerTipoDeLuta(V, O.Tipo);
            else if (Cabecalho[c] == "Fazendo") { O.Fazendo = V; Ok = Ok && (V.empty() || V == "comer" || V == "conversar" || V == "vigiar"); }
            else if (Cabecalho[c] == "Lugares") Ok = Ok && LerLugares(V, O.Lugares);
            else if (Cabecalho[c] == "NomeDoChefe") O.NomeDoChefe = V;
            else if (Cabecalho[c] == "Barreira") O.Barreira = V;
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
    if (Onda.Tipo == ETipoDeLuta::Fuga) return Lista;       // um só avisa, com qualquer grupo
    // Um a mais por jogador além do primeiro, revezando os tipos da onda (onda só de chefe: Sombras).
    // O chefe menor, o primeiro da lista, é um só.
    const size_t Pula = Onda.Tipo == ETipoDeLuta::ChefeMenor && Onda.Inimigos.size() > 1 ? 1 : 0;
    for (int Extra = 0; Extra < std::min(Jogadores, MaximoDeJogadores) - 1; ++Extra)
    {
        const size_t Tipos = Onda.Inimigos.size() - Pula;
        Lista.push_back(Tipos == 0 ? std::string("sombra") : Onda.Inimigos[Pula + static_cast<size_t>(Extra) % Tipos].first);
    }
    return Lista;
}

std::vector<std::string> SemQuemFoiCalado(std::vector<std::string> Lista, const std::string& Calado)
{
    const auto Dele = std::find(Lista.begin(), Lista.end(), Calado);
    if (Dele != Lista.end()) Lista.erase(Dele);
    return Lista;
}

EEventoDaFase AvancarFase(FEstadoDaFase& Estado, const std::vector<FOnda>& OndasDaFase, float Comprimento,
                          float Avanco, float Media, int InimigosVivos, bool Notaram)
{
    const int Total = static_cast<int>(OndasDaFase.size());
    if (Estado.Travado)
    {
        if (InimigosVivos > 0) return EEventoDaFase::Nada;
        Estado.Travado = false;
        ++Estado.Onda;
        return Estado.Onda >= Total ? EEventoDaFase::CaminhoLivre : EEventoDaFase::OndaVencida;
    }
    // O grupo chegou à luta seguinte sem vencer (ou sem ser visto por) a atual, que não trancava: ela fica para trás.
    const auto ChegouNaSeguinte = [&]()
    { return Estado.Onda + 1 < Total && Avanco >= OndasDaFase[static_cast<size_t>(Estado.Onda) + 1].Distancia; };
    if (Estado.Solta)
    {
        if (InimigosVivos <= 0)
        {
            Estado.Solta = false;
            ++Estado.Onda;
            return Estado.Onda >= Total ? EEventoDaFase::CaminhoLivre : EEventoDaFase::OndaVencida;
        }
        if (!ChegouNaSeguinte()) return EEventoDaFase::Nada;
        Estado.Solta = false;
        ++Estado.Onda;
    }
    while (Estado.Onda < Total && JaEstavamAli(OndasDaFase[static_cast<size_t>(Estado.Onda)].Tipo)
        && OndasDaFase[static_cast<size_t>(Estado.Onda)].Chefe.empty())
    {
        if (ChegouNaSeguinte()) { ++Estado.Onda; continue; }
        if (Estado.Postas > Estado.Onda && (Notaram || InimigosVivos <= 0))
        {
            Estado.Solta = true;
            return EEventoDaFase::Notaram;
        }
        return EEventoDaFase::Nada;
    }
    if (Estado.Onda < Total && Avanco >= OndasDaFase[static_cast<size_t>(Estado.Onda)].Distancia)
    {
        if (!Tranca(OndasDaFase[static_cast<size_t>(Estado.Onda)]))
        {
            Estado.Solta = true;
            return EEventoDaFase::OndaComecou;
        }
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

int QuemPorNoLugar(FEstadoDaFase& Estado, const std::vector<FOnda>& OndasDaFase, float Avanco)
{
    for (int i = std::max(Estado.Postas, Estado.Onda); i < static_cast<int>(OndasDaFase.size()); ++i)
    {
        const FOnda& O = OndasDaFase[static_cast<size_t>(i)];
        if (!JaEstavamAli(O.Tipo) || !O.Chefe.empty()) continue;
        if (Avanco < O.Distancia - AntesDeVer) return -1;
        Estado.Postas = i + 1;
        return i;
    }
    return -1;
}

bool NotaOMonge(float Distancia, float Frente)
{
    return Distancia <= (Frente > 0.25f ? DistanciaParaNotar : DistanciaDeCostas);
}

bool DesisteDoGrupo(float EixoDele, float EixoDoUltimoMonge)
{
    return EixoDoUltimoMonge - EixoDele > DistanciaParaDesistir;
}

bool FugiuDeVez(float EixoDele, float AvancoDoGrupo)
{
    return EixoDele - AvancoDoGrupo > DistanciaDaFuga;
}

bool NaCorrida(const FEstadoDaFase& Estado, const std::vector<FOnda>& OndasDaFase, float Avanco)
{
    for (size_t i = 0; i < OndasDaFase.size(); ++i)
    {
        if (OndasDaFase[i].Tipo != ETipoDeLuta::Correndo || Avanco < OndasDaFase[i].Distancia) continue;
        const int Esta = static_cast<int>(i);
        if ((Estado.Onda == Esta && Estado.Solta) || (Estado.Onda == Esta + 1 && !Estado.Travado && !Estado.Solta)) return true;
    }
    return false;
}

float VidaDoChefeMenor(int Jogadores)
{
    return 2.2f + 0.6f * static_cast<float>(std::max(0, std::min(Jogadores, MaximoDeJogadores) - 1));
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

float EixoComPortaFechada(const FEstadoDaFase& Estado, float Eixo, float Passo)
{
    if (!Estado.Travado) return Eixo;
    const float Meia = LarguraDaArena * 0.5f - FolgaDaPorta;
    const float Dentro = std::max(Estado.CentroDaArena - Meia, std::min(Estado.CentroDaArena + Meia, Eixo));
    return Eixo + std::max(-Passo, std::min(Passo, Dentro - Eixo));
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
