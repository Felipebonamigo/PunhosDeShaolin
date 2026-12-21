// PUNHOS DE SHAOLIN — o tempo de cada fase e as medalhas (ver PDSMedalhas.h).
#include "PDSMedalhas.h"

#include <algorithm>
#include <cstdlib>

namespace PDS
{
namespace Regras
{

std::vector<FMetaDaFase> LerMedalhas(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FMetaDaFase> Todas;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FMetaDaFase M;
        bool Ok = true;
        std::string Problema;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            float Numero = 0;
            if (Coluna == "Fase") { Ok = LerNumeroDoCsv(V, Numero) && Ok; M.Fase = static_cast<int>(Numero); }
            else if (Coluna == "Ouro") Ok = LerNumeroDoCsv(V, M.Ouro) && Ok;
            else if (Coluna == "Prata") Ok = LerNumeroDoCsv(V, M.Prata) && Ok;
            else if (Coluna == "Bronze") Ok = LerNumeroDoCsv(V, M.Bronze) && Ok;
        }
        if (Ok && !(M.Ouro > 0.f && M.Ouro < M.Prata && M.Prata < M.Bronze)) { Ok = false; Problema = "precisa de 0 < ouro < prata < bronze"; }
        if (Ok && AcharMeta(Todas, M.Fase)) { Ok = false; Problema = "fase repetida: " + std::to_string(M.Fase); }
        if (!Ok)
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + (Problema.empty() ? std::string("número ilegível") : Problema));
            continue;
        }
        Todas.push_back(M);
    }
    return Todas;
}

const FMetaDaFase* AcharMeta(const std::vector<FMetaDaFase>& Metas, int Fase)
{
    for (const FMetaDaFase& M : Metas)
        if (M.Fase == Fase) return &M;
    return nullptr;
}

EMedalha MedalhaDoTempo(const FMetaDaFase& Meta, float Tempo)
{
    if (Tempo <= 0.f) return EMedalha::Nenhuma;
    if (Tempo <= Meta.Ouro) return EMedalha::Ouro;
    if (Tempo <= Meta.Prata) return EMedalha::Prata;
    if (Tempo <= Meta.Bronze) return EMedalha::Bronze;
    return EMedalha::Nenhuma;
}

const FRecordeDaFase* RecordeDaFase(const FRecordesDasFases& Recordes, int Fase)
{
    for (const FRecordeDaFase& R : Recordes.Fases)
        if (R.Fase == Fase) return &R;
    return nullptr;
}

namespace
{
FRecordeDaFase& RecordeParaMudar(FRecordesDasFases& Recordes, int Fase)
{
    for (FRecordeDaFase& R : Recordes.Fases)
        if (R.Fase == Fase) return R;
    FRecordeDaFase Novo;
    Novo.Fase = Fase;
    Recordes.Fases.push_back(Novo);
    return Recordes.Fases.back();
}
} // namespace

FFaseAnotada AnotarFase(FRecordesDasFases& Recordes, const std::vector<FMetaDaFase>& Metas, int Fase, float Tempo, long long Pontos)
{
    FFaseAnotada Saida;
    if (Tempo <= 0.f) return Saida;
    const FMetaDaFase* Meta = AcharMeta(Metas, Fase);
    Saida.Medalha = Meta ? MedalhaDoTempo(*Meta, Tempo) : EMedalha::Nenhuma;
    FRecordeDaFase& R = RecordeParaMudar(Recordes, Fase);
    if (R.MelhorTempo <= 0.f || Tempo < R.MelhorTempo)
    {
        R.MelhorTempo = Tempo;
        Saida.TempoNovo = true;
    }
    R.MelhorPontos = std::max(R.MelhorPontos, Pontos);
    if (static_cast<int>(Saida.Medalha) > static_cast<int>(R.Medalha))
    {
        R.Medalha = Saida.Medalha;
        Saida.MedalhaNova = true;
    }
    return Saida;
}

bool SubirMedalhasPelasMetas(FRecordesDasFases& Recordes, const std::vector<FMetaDaFase>& Metas)
{
    bool Subiu = false;
    for (FRecordeDaFase& R : Recordes.Fases)
    {
        const FMetaDaFase* Meta = AcharMeta(Metas, R.Fase);
        if (!Meta || R.MelhorTempo <= 0.f) continue;
        const EMedalha PeloTempo = MedalhaDoTempo(*Meta, R.MelhorTempo);
        if (static_cast<int>(PeloTempo) > static_cast<int>(R.Medalha))
        {
            R.Medalha = PeloTempo;
            Subiu = true;
        }
    }
    return Subiu;
}

int MedalhasDe(const FRecordesDasFases& Recordes, EMedalha Medalha)
{
    int N = 0;
    for (const FRecordeDaFase& R : Recordes.Fases) N += R.Medalha == Medalha ? 1 : 0;
    return N;
}

const char* NomeDaMedalha(EMedalha Medalha)
{
    switch (Medalha)
    {
    case EMedalha::Ouro: return "ouro";
    case EMedalha::Prata: return "prata";
    case EMedalha::Bronze: return "bronze";
    case EMedalha::Nenhuma: break;
    }
    return "nenhuma";
}

bool LerLinhaDasMedalhas(FRecordesDasFases& Recordes, const std::string& Chave, const std::string& Valor)
{
    // "recordeDaFase.<n>.tempo|pontos|medalha"
    const std::string Prefixo = "recordeDaFase.";
    if (Chave.compare(0, Prefixo.size(), Prefixo) != 0) return false;
    const std::string Resto = Chave.substr(Prefixo.size());
    const size_t Ponto = Resto.find('.');
    if (Ponto == std::string::npos || Ponto == 0) return true;
    char* Fim = nullptr;
    // Em variável: o Fim aponta para dentro do texto, que não pode ser um temporário já destruído.
    const std::string TextoDaFase = Resto.substr(0, Ponto);
    const long Fase = std::strtol(TextoDaFase.c_str(), &Fim, 10);
    if (!Fim || *Fim != '\0' || Fase < 0 || Fase > 1000) return true;
    const std::string Campo = Resto.substr(Ponto + 1);
    FRecordeDaFase& R = RecordeParaMudar(Recordes, static_cast<int>(Fase));
    if (Campo == "tempo")
    {
        float Tempo = 0;
        if (LerNumeroDoCsv(Valor, Tempo) && Tempo > 0.f && Tempo == Tempo) R.MelhorTempo = Tempo;
    }
    else if (Campo == "pontos")
    {
        const long long Pontos = std::strtoll(Valor.c_str(), &Fim, 10);
        if (!Valor.empty() && Fim && *Fim == '\0' && Pontos >= 0) R.MelhorPontos = Pontos;
    }
    else if (Campo == "medalha")
    {
        if (Valor == "ouro") R.Medalha = EMedalha::Ouro;
        else if (Valor == "prata") R.Medalha = EMedalha::Prata;
        else if (Valor == "bronze") R.Medalha = EMedalha::Bronze;
    }
    return true;
}

std::string EscreverMedalhas(const FRecordesDasFases& Recordes)
{
    std::string T;
    for (const FRecordeDaFase& R : Recordes.Fases)
    {
        if (R.MelhorTempo <= 0.f) continue;
        const std::string Base = "recordeDaFase." + std::to_string(R.Fase) + ".";
        // Tempo com décimos, sem depender do locale: inteiro de décimos.
        const long long Decimos = static_cast<long long>(R.MelhorTempo * 10.f + 0.5f);
        T += Base + "tempo=" + std::to_string(Decimos / 10) + "." + std::to_string(Decimos % 10) + "\n";
        T += Base + "pontos=" + std::to_string(R.MelhorPontos) + "\n";
        T += Base + "medalha=" + NomeDaMedalha(R.Medalha) + "\n";
    }
    return T;
}

} // namespace Regras
} // namespace PDS
