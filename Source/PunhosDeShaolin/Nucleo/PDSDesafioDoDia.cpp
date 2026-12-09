// PUNHOS DE SHAOLIN — o desafio do dia (ver PDSDesafioDoDia.h).
#include "PDSDesafioDoDia.h"

#include "PDSRegras.h"

#include <cstdio>
#include <cstdlib>

namespace PDS
{
namespace Regras
{

namespace
{
bool MultiplicadorValido(float M)
{
    return M >= 0.25f && M <= 4.f;
}

bool Bissexto(int Ano)
{
    return (Ano % 4 == 0 && Ano % 100 != 0) || Ano % 400 == 0;
}
} // namespace

std::vector<FModificador> LerModificadores(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FModificador> Todos;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FModificador M;
        bool Ok = true;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            if (Coluna == "Id") M.Id = V;
            else if (Coluna == "Nome") M.Nome = V;
            else if (Coluna == "Descricao") M.Descricao = V;
            else if (Coluna == "Grupo") M.Grupo = V;
            else if (Coluna == "VidaDosInimigos") Ok = LerNumeroDoCsv(V, M.VidaDosInimigos) && Ok;
            else if (Coluna == "DanoDosInimigos") Ok = LerNumeroDoCsv(V, M.DanoDosInimigos) && Ok;
            else if (Coluna == "VelocidadeDosInimigos") Ok = LerNumeroDoCsv(V, M.VelocidadeDosInimigos) && Ok;
            else if (Coluna == "ChanceDeElite") Ok = LerNumeroDoCsv(V, M.ChanceDeElite) && Ok;
            else if (Coluna == "Pontos") Ok = LerNumeroDoCsv(V, M.Pontos) && Ok;
            else if (Coluna == "SemCha") Ok = LerBooleanoDoCsv(V, M.SemCha) && Ok;
        }
        std::string Problema;
        if (!Ok) Problema = "número ilegível";
        else if (M.Id.empty() || M.Nome.empty() || M.Grupo.empty()) Problema = "falta id, nome ou grupo";
        else if (!(MultiplicadorValido(M.VidaDosInimigos) && MultiplicadorValido(M.DanoDosInimigos)
                   && MultiplicadorValido(M.VelocidadeDosInimigos) && MultiplicadorValido(M.Pontos)))
            Problema = "multiplicador fora de 0,25 a 4: " + M.Id;
        else if (M.ChanceDeElite < 0.f || M.ChanceDeElite > 1.f) Problema = "chance de elite fora de 0 a 1: " + M.Id;
        for (const FModificador& Outro : Todos)
            if (Problema.empty() && Outro.Id == M.Id) Problema = "id repetido: " + M.Id;
        if (!Problema.empty())
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + Problema);
            continue;
        }
        Todos.push_back(M);
    }
    return Todos;
}

bool DataValida(const FData& Data)
{
    static const int DiasDoMes[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (Data.Ano < 2000 || Data.Ano > 9999 || Data.Mes < 1 || Data.Mes > 12 || Data.Dia < 1) return false;
    const int Maximo = DiasDoMes[Data.Mes - 1] + (Data.Mes == 2 && Bissexto(Data.Ano) ? 1 : 0);
    return Data.Dia <= Maximo;
}

std::string TextoDaData(const FData& Data)
{
    char Texto[16];
    std::snprintf(Texto, sizeof(Texto), "%04d-%02d-%02d", Data.Ano, Data.Mes, Data.Dia);
    return Texto;
}

bool LerData(const std::string& Texto, FData& Saida)
{
    if (Texto.size() != 10 || Texto[4] != '-' || Texto[7] != '-') return false;
    for (size_t i = 0; i < Texto.size(); ++i)
        if (i != 4 && i != 7 && (Texto[i] < '0' || Texto[i] > '9')) return false;
    FData D;
    D.Ano = std::atoi(Texto.substr(0, 4).c_str());
    D.Mes = std::atoi(Texto.substr(5, 2).c_str());
    D.Dia = std::atoi(Texto.substr(8, 2).c_str());
    if (!DataValida(D)) return false;
    Saida = D;
    return true;
}

uint32_t SementeDoDia(const FData& Data)
{
    // FNV-1a do texto da data: igual em todo PC, muda bem de um dia para o outro.
    uint32_t H = 2166136261u;
    for (char C : TextoDaData(Data))
    {
        H ^= static_cast<uint8_t>(C);
        H *= 16777619u;
    }
    return H ? H : 1u;
}

std::vector<FModificador> ModificadoresDoDia(const std::vector<FModificador>& Todos, const FData& Data)
{
    std::vector<FModificador> DoDia;
    std::vector<const FModificador*> Sobrando;
    for (const FModificador& M : Todos) Sobrando.push_back(&M);
    FAleatorio Aleatorio(SementeDoDia(Data));
    // Os primeiros números da sequência são parecidos entre sementes vizinhas: descarta alguns.
    for (int i = 0; i < 4; ++i) Aleatorio.Proximo();
    while (static_cast<int>(DoDia.size()) < ModificadoresPorDia && !Sobrando.empty())
    {
        size_t Indice = static_cast<size_t>(Aleatorio.Proximo() * static_cast<float>(Sobrando.size()));
        if (Indice >= Sobrando.size()) Indice = Sobrando.size() - 1;
        const FModificador* Escolhido = Sobrando[Indice];
        DoDia.push_back(*Escolhido);
        std::vector<const FModificador*> Resto;
        for (const FModificador* M : Sobrando)
            if (M->Grupo != Escolhido->Grupo) Resto.push_back(M);
        Sobrando = Resto;
    }
    return DoDia;
}

FEfeitoDoDia SomarModificadores(const std::vector<FModificador>& DoDia)
{
    FEfeitoDoDia E;
    for (const FModificador& M : DoDia)
    {
        E.VidaDosInimigos *= M.VidaDosInimigos;
        E.DanoDosInimigos *= M.DanoDosInimigos;
        E.VelocidadeDosInimigos *= M.VelocidadeDosInimigos;
        E.ChanceDeElite += M.ChanceDeElite;
        E.Pontos *= M.Pontos;
        E.SemCha = E.SemCha || M.SemCha;
    }
    if (E.ChanceDeElite > 1.f) E.ChanceDeElite = 1.f;
    return E;
}

FRecordeDoDia RecordeDeHoje(const FRecordeDoDia& Recorde, const FData& Hoje)
{
    FRecordeDoDia R = Recorde;
    if (R.Data != TextoDaData(Hoje))
    {
        R.Data.clear();
        R.Ondas = 0;
        R.Pontos = 0;
    }
    return R;
}

bool AnotarDesafioDoDia(FRecordeDoDia& Recorde, const FData& Hoje, long long Ondas, long long Pontos)
{
    const std::string Texto = TextoDaData(Hoje);
    if (Recorde.Data != Texto)
    {
        Recorde.Data = Texto;
        Recorde.Ondas = 0;
        Recorde.Pontos = 0;
        ++Recorde.DiasJogados;
    }
    bool Bateu = false;
    if (Ondas > Recorde.Ondas) { Recorde.Ondas = Ondas; Bateu = true; }
    if (Pontos > Recorde.Pontos) { Recorde.Pontos = Pontos; Bateu = true; }
    return Bateu;
}

bool LerLinhaDoDesafioDoDia(FRecordeDoDia& Recorde, const std::string& Chave, const std::string& Valor)
{
    const std::string Prefixo = "desafioDoDia.";
    if (Chave.compare(0, Prefixo.size(), Prefixo) != 0) return false;
    const std::string Campo = Chave.substr(Prefixo.size());
    char* Fim = nullptr;
    const long long Numero = std::strtoll(Valor.c_str(), &Fim, 10);
    const bool NumeroOk = !Valor.empty() && Fim && *Fim == '\0' && Numero >= 0;
    FData Data;
    if (Campo == "data") { if (LerData(Valor, Data)) Recorde.Data = Valor; }
    else if (Campo == "ondas") { if (NumeroOk) Recorde.Ondas = Numero; }
    else if (Campo == "pontos") { if (NumeroOk) Recorde.Pontos = Numero; }
    else if (Campo == "dias") { if (NumeroOk) Recorde.DiasJogados = Numero; }
    return true;
}

std::string EscreverDesafioDoDia(const FRecordeDoDia& Recorde)
{
    if (Recorde.DiasJogados == 0 && Recorde.Data.empty()) return std::string();
    std::string T;
    if (!Recorde.Data.empty()) T += "desafioDoDia.data=" + Recorde.Data + "\n";
    T += "desafioDoDia.ondas=" + std::to_string(Recorde.Ondas) + "\n";
    T += "desafioDoDia.pontos=" + std::to_string(Recorde.Pontos) + "\n";
    T += "desafioDoDia.dias=" + std::to_string(Recorde.DiasJogados) + "\n";
    return T;
}

} // namespace Regras
} // namespace PDS
