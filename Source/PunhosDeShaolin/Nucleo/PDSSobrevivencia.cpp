// PUNHOS DE SHAOLIN — o modo Sobrevivência (ver PDSSobrevivencia.h).
#include "PDSSobrevivencia.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace PDS
{
namespace Regras
{

std::vector<FTipoDaSobrevivencia> LerSobrevivencia(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FTipoDaSobrevivencia> Todos;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FTipoDaSobrevivencia T;
        bool Ok = true;
        std::string Problema;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            float Numero = 0;
            if (Coluna == "Tipo") T.Tipo = V;
            else if (Coluna == "Custo") { Ok = LerNumeroDoCsv(V, Numero) && Ok; T.Custo = static_cast<int>(Numero); }
            else if (Coluna == "DesdeAOnda") { Ok = LerNumeroDoCsv(V, Numero) && Ok; T.DesdeAOnda = static_cast<int>(Numero); }
            else if (Coluna == "Chefe") Ok = LerBooleanoDoCsv(V, T.Chefe) && Ok;
        }
        if (Ok && T.Tipo.empty()) { Ok = false; Problema = "sem tipo"; }
        if (Ok && !T.Chefe && T.Custo < 1) { Ok = false; Problema = "custo menor que 1: " + T.Tipo; }
        if (Ok && T.DesdeAOnda < 1) { Ok = false; Problema = "onda menor que 1: " + T.Tipo; }
        if (!Ok)
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + (Problema.empty() ? std::string("número ilegível") : Problema));
            continue;
        }
        Todos.push_back(T);
    }
    return Todos;
}

int OrcamentoDaOnda(int Onda, int Jogadores)
{
    const int Monges = std::max(1, std::min(Jogadores, 4));
    const float Base = 3.f + 1.5f * static_cast<float>(std::max(0, Onda - 1));
    return static_cast<int>(std::floor(Base * (1.f + 0.5f * static_cast<float>(Monges - 1))));
}

float VidaDosComuns(int Onda)
{
    return std::min(VidaMaximaDosComuns, 1.f + VidaPorOnda * static_cast<float>(std::max(0, Onda - 1)));
}

FOndaDaSobrevivencia GerarOnda(const std::vector<FTipoDaSobrevivencia>& Tipos, int Onda, int Jogadores, FAleatorio& Sorteio)
{
    FOndaDaSobrevivencia O;
    O.Numero = Onda;
    O.ChaNoComeco = Onda > OndasPorChefe && (Onda - 1) % OndasPorChefe == 0;
    int Orcamento = OrcamentoDaOnda(Onda, Jogadores);

    if (Onda % OndasPorChefe == 0)
    {
        std::vector<const FTipoDaSobrevivencia*> Chefes;
        for (const FTipoDaSobrevivencia& T : Tipos)
            if (T.Chefe && T.DesdeAOnda <= Onda) Chefes.push_back(&T);
        if (!Chefes.empty())
        {
            // Rodízio: a n-ésima onda de chefe pega o n-ésimo chefe liberado; a volta deixa o chefe mais forte.
            const int Vez = Onda / OndasPorChefe - 1;
            const int Volta = Vez / static_cast<int>(Chefes.size());
            O.Chefe = Chefes[static_cast<size_t>(Vez) % Chefes.size()]->Tipo;
            O.VidaDoChefe = 1.f + VidaPorVoltaDoChefe * static_cast<float>(Volta);
            Orcamento /= 2;     // o chefe vem com menos ajuda
        }
    }

    std::vector<const FTipoDaSobrevivencia*> Comuns;
    for (const FTipoDaSobrevivencia& T : Tipos)
        if (!T.Chefe && T.DesdeAOnda <= Onda) Comuns.push_back(&T);
    while (!Comuns.empty())
    {
        std::vector<const FTipoDaSobrevivencia*> Cabem;
        for (const FTipoDaSobrevivencia* T : Comuns)
            if (T->Custo <= Orcamento) Cabem.push_back(T);
        if (Cabem.empty()) break;
        const size_t i = std::min(Cabem.size() - 1, static_cast<size_t>(Sorteio.Proximo() * static_cast<float>(Cabem.size())));
        O.Fila.push_back(Cabem[i]->Tipo);
        Orcamento -= Cabem[i]->Custo;
    }
    return O;
}

std::vector<std::string> QuemEntraAgora(FOndaDaSobrevivencia& Onda, int Vivos)
{
    std::vector<std::string> Entram;
    int Vagas = MaximoNaTela - std::max(0, Vivos);
    while (Vagas > 0 && !Onda.Fila.empty())
    {
        Entram.push_back(Onda.Fila.front());
        Onda.Fila.erase(Onda.Fila.begin());
        --Vagas;
    }
    return Entram;
}

EEventoDaSobrevivencia AvancarSobrevivencia(FSobrevivencia& S, float Dt, int InimigosVivos, bool FilaVazia)
{
    S.Tempo += Dt;
    if (S.Etapa == EEtapaDaSobrevivencia::Descanso)
    {
        if (S.Tempo < DescansoEntreOndas) return EEventoDaSobrevivencia::Nada;
        ++S.Onda;
        S.Etapa = EEtapaDaSobrevivencia::Lutando;
        S.Tempo = 0.f;
        return EEventoDaSobrevivencia::OndaComecou;
    }
    // Um quadro de folga: a ponte faz nascer no evento, e o inimigo só conta como vivo no quadro seguinte.
    if (S.Tempo <= Dt || InimigosVivos > 0 || !FilaVazia) return EEventoDaSobrevivencia::Nada;
    S.Vencidas = S.Onda;
    S.Etapa = EEtapaDaSobrevivencia::Descanso;
    S.Tempo = 0.f;
    return EEventoDaSobrevivencia::OndaVencida;
}

bool AnotarSobrevivencia(FRecordeDaSobrevivencia& Recorde, int Vencidas, long long Pontos)
{
    bool Bateu = false;
    if (Vencidas > Recorde.Onda) { Recorde.Onda = Vencidas; Bateu = true; }
    if (Pontos > Recorde.Pontos) { Recorde.Pontos = Pontos; Bateu = true; }
    return Bateu;
}

bool LerLinhaDaSobrevivencia(FRecordeDaSobrevivencia& Recorde, const std::string& Chave, const std::string& Valor)
{
    long long* Destino = nullptr;
    if (Chave == "sobrevivencia.onda") Destino = &Recorde.Onda;
    else if (Chave == "sobrevivencia.pontos") Destino = &Recorde.Pontos;
    else return false;
    char* Fim = nullptr;
    const long long Numero = std::strtoll(Valor.c_str(), &Fim, 10);
    if (!Valor.empty() && Fim && *Fim == '\0' && Numero >= 0) *Destino = Numero;
    return true;
}

std::string EscreverSobrevivencia(const FRecordeDaSobrevivencia& Recorde)
{
    return "sobrevivencia.onda=" + std::to_string(Recorde.Onda) + "\nsobrevivencia.pontos=" + std::to_string(Recorde.Pontos) + "\n";
}

} // namespace Regras
} // namespace PDS
