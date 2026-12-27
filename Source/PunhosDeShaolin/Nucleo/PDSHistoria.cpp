// PUNHOS DE SHAOLIN — as cenas da história e as legendas (ver PDSHistoria.h).
#include "PDSHistoria.h"
#include "PDSIds.h"

#include <algorithm>

namespace PDS
{
namespace Regras
{

namespace
{
bool LerMomento(const std::string& Texto, EMomentoDaCena& Saida)
{
    if (Texto == "comeco") { Saida = EMomentoDaCena::Comeco; return true; }
    if (Texto == "chefe") { Saida = EMomentoDaCena::Chefe; return true; }
    if (Texto == "transformacao") { Saida = EMomentoDaCena::Transformacao; return true; }
    if (Texto == "fim") { Saida = EMomentoDaCena::Fim; return true; }
    if (Texto == "andando") { Saida = EMomentoDaCena::Andando; return true; }
    return false;
}

bool LerFinalDaCena(const std::string& Texto, EFinalDaCena& Saida)
{
    if (Texto.empty()) { Saida = EFinalDaCena::Qualquer; return true; }
    if (Texto == "disciplina") { Saida = EFinalDaCena::Disciplina; return true; }
    if (Texto == "raiva") { Saida = EFinalDaCena::Raiva; return true; }
    return false;
}

bool CenaExiste(const std::vector<FCenaDaHistoria>& Cenas, const std::string& Id)
{
    for (const FCenaDaHistoria& C : Cenas)
        if (C.Id == Id) return true;
    return false;
}
} // namespace

std::vector<FCenaDaHistoria> LerCenas(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FCenaDaHistoria> Todas;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FCenaDaHistoria C;
        bool Ok = true;
        std::string Problema;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            float Numero = 0;
            if (Coluna == "Id") C.Id = V;
            else if (Coluna == "Fase") { Ok = LerNumeroDoCsv(V, Numero) && Ok; C.Fase = static_cast<int>(Numero); }
            else if (Coluna == "Momento") { if (!LerMomento(V, C.Momento)) { Ok = false; Problema = "momento desconhecido: " + V; } }
            else if (Coluna == "Final") { if (!LerFinalDaCena(V, C.Final)) { Ok = false; Problema = "final desconhecido: " + V; } }
            else if (Coluna == "Titulo") C.Titulo = V;
            else if (Coluna == "Distancia" && !V.empty()) { Ok = LerNumeroDoCsv(V, Numero) && Ok; C.Distancia = Numero; }
        }
        if (Ok && C.Id.empty()) { Ok = false; Problema = "sem id"; }
        if (Ok && CenaExiste(Todas, C.Id)) { Ok = false; Problema = "cena repetida: " + C.Id; }
        if (!Ok)
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + (Problema.empty() ? std::string("número ilegível") : Problema));
            continue;
        }
        Todas.push_back(C);
    }
    return Todas;
}

std::vector<FFala> LerFalas(const std::string& Csv, const std::vector<FCenaDaHistoria>& Cenas, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FFala> Todas;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FFala F;
        bool Ok = true;
        std::string Problema;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            float Numero = 0;
            if (Coluna == "Cena") F.Cena = V;
            else if (Coluna == "Ordem") { Ok = LerNumeroDoCsv(V, Numero) && Ok; F.Ordem = static_cast<int>(Numero); }
            else if (Coluna == "Quem") F.Quem = V;
            else if (Coluna == "Texto") F.Texto = V;
            else if (Coluna == "Duracao") { if (!V.empty()) Ok = LerNumeroDoCsv(V, F.Duracao) && Ok; }
        }
        if (Ok && !CenaExiste(Cenas, F.Cena)) { Ok = false; Problema = "cena que não existe: " + F.Cena; }
        if (Ok && (F.Quem.empty() || F.Texto.empty())) { Ok = false; Problema = "sem quem ou sem texto"; }
        if (Ok && F.Duracao < 0.f) { Ok = false; Problema = "duração negativa"; }
        if (!Ok)
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + (Problema.empty() ? std::string("número ilegível") : Problema));
            continue;
        }
        Todas.push_back(F);
    }
    std::stable_sort(Todas.begin(), Todas.end(), [](const FFala& A, const FFala& B) {
        return A.Cena != B.Cena ? A.Cena < B.Cena : A.Ordem < B.Ordem;
    });
    return Todas;
}

std::vector<FQuemFala> LerQuemFala(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FQuemFala> Todos;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FQuemFala Q;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            if (Cabecalho[c] == "Id") Q.Id = Linha.Campos[c];
            else if (Cabecalho[c] == "Nome") Q.Nome = Linha.Campos[c];
        }
        std::string Problema;
        if (Q.Id.empty() || Q.Nome.empty()) Problema = "sem id ou sem nome";
        for (const FQuemFala& Outro : Todos)
            if (Problema.empty() && Outro.Id == Q.Id) Problema = "id repetido: " + Q.Id;
        if (!Problema.empty())
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + Problema);
            continue;
        }
        Todos.push_back(Q);
    }
    return Todos;
}

std::string NomeDeQuemFala(const std::vector<FQuemFala>& Tabela, const std::string& Id)
{
    for (const FQuemFala& Q : Tabela)
        if (MesmoId(Q.Id, Id)) return Q.Nome;
    return Id;
}

std::vector<std::string> CenasDoMomento(const std::vector<FCenaDaHistoria>& Cenas, int Fase, EMomentoDaCena Momento,
                                        EFinalDaCena Final)
{
    std::vector<std::string> Ids;
    for (const FCenaDaHistoria& C : Cenas)
    {
        if (C.Fase != Fase || C.Momento != Momento) continue;
        if (C.Final != EFinalDaCena::Qualquer && C.Final != Final) continue;
        Ids.push_back(C.Id);
    }
    return Ids;
}

std::string ConversaDaqui(const std::vector<FCenaDaHistoria>& Cenas, int Fase, float Avanco, const std::vector<std::string>& Ouvidas)
{
    const FCenaDaHistoria* Daqui = nullptr;
    for (const FCenaDaHistoria& C : Cenas)
    {
        if (C.Fase == Fase && C.Momento == EMomentoDaCena::Andando && Avanco >= C.Distancia && (!Daqui || C.Distancia >= Daqui->Distancia))
            Daqui = &C;
    }
    if (!Daqui) return std::string();
    for (const std::string& O : Ouvidas)
        if (O == Daqui->Id) return std::string();
    return Daqui->Id;
}

std::vector<std::string> CenasParaTocar(const std::vector<FCenaDaHistoria>& Cenas, int Fase, EMomentoDaCena Momento,
                                        EFinalDaCena Final, bool ComPrologo)
{
    if (Fase == FaseDoPrologo)
    {
        return {};
    }
    std::vector<std::string> Ids;
    if (ComPrologo && Fase == FaseDoPrologo + 1 && Momento == EMomentoDaCena::Comeco)
    {
        for (const EMomentoDaCena M : {EMomentoDaCena::Comeco, EMomentoDaCena::Fim})
        {
            const std::vector<std::string> DoPrologo = CenasDoMomento(Cenas, FaseDoPrologo, M, Final);
            Ids.insert(Ids.end(), DoPrologo.begin(), DoPrologo.end());
        }
    }
    const std::vector<std::string> DaFase = CenasDoMomento(Cenas, Fase, Momento, Final);
    Ids.insert(Ids.end(), DaFase.begin(), DaFase.end());
    return Ids;
}

float TempoDeLeitura(const std::string& Texto)
{
    int Letras = 0;
    for (const char C : Texto)
    {
        // Em UTF-8, só o primeiro byte de cada letra não começa com 10xxxxxx.
        if ((static_cast<unsigned char>(C) & 0xC0) != 0x80) ++Letras;
    }
    return std::max(LeituraMinima, LeituraBase + LeituraPorLetra * static_cast<float>(Letras));
}

float DuracaoDaFala(const FFala& Fala)
{
    return Fala.Duracao > 0.f ? Fala.Duracao : TempoDeLeitura(Fala.Texto);
}

FTocadorDeCena ComecarCenaDaHistoria(const std::vector<FFala>& Todas, const std::string& Cena)
{
    FTocadorDeCena T;
    T.Cena = Cena;
    for (const FFala& F : Todas)
        if (F.Cena == Cena) T.Falas.push_back(F);
    std::stable_sort(T.Falas.begin(), T.Falas.end(), [](const FFala& A, const FFala& B) { return A.Ordem < B.Ordem; });
    return T;
}

std::vector<FEventoDaHistoria> AvancarCenaDaHistoria(FTocadorDeCena& Tocador, float Dt, bool AlguemSegurandoPular)
{
    std::vector<FEventoDaHistoria> Eventos;
    if (Tocador.Acabou) return Eventos;

    Tocador.Segurando = AlguemSegurandoPular ? Tocador.Segurando + Dt : 0.f;
    if (Tocador.Segurando >= SegurarParaPular)
    {
        Tocador.Acabou = true;
        Tocador.Pulou = true;
        Eventos.push_back({EEventoDaHistoria::Fim, -1});
        return Eventos;
    }

    if (Tocador.Atual < 0)
    {
        Tocador.Atual = 0;
        Tocador.Tempo = 0.f;
        if (Tocador.Falas.empty())
        {
            Tocador.Acabou = true;
            Eventos.push_back({EEventoDaHistoria::Fim, -1});
            return Eventos;
        }
        Eventos.push_back({EEventoDaHistoria::Fala, 0});
        return Eventos;
    }

    Tocador.Tempo += Dt;
    while (!Tocador.Acabou && Tocador.Tempo >= DuracaoDaFala(Tocador.Falas[static_cast<size_t>(Tocador.Atual)]))
    {
        Tocador.Tempo -= DuracaoDaFala(Tocador.Falas[static_cast<size_t>(Tocador.Atual)]);
        ++Tocador.Atual;
        if (Tocador.Atual >= static_cast<int>(Tocador.Falas.size()))
        {
            Tocador.Acabou = true;
            Eventos.push_back({EEventoDaHistoria::Fim, -1});
        }
        else
        {
            Eventos.push_back({EEventoDaHistoria::Fala, Tocador.Atual});
        }
    }
    return Eventos;
}

bool AdiantarFala(FTocadorDeCena& Tocador)
{
    if (Tocador.Acabou || Tocador.Atual < 0 || Tocador.Tempo < MinimoAntesDeAdiantar) return false;
    // Leva o tempo até o fim da fala: o próximo quadro troca (e solta o evento na ordem certa).
    Tocador.Tempo = DuracaoDaFala(Tocador.Falas[static_cast<size_t>(Tocador.Atual)]);
    return true;
}

float FracaoDoPular(const FTocadorDeCena& Tocador)
{
    return std::min(1.f, Tocador.Segurando / SegurarParaPular);
}

} // namespace Regras
} // namespace PDS
