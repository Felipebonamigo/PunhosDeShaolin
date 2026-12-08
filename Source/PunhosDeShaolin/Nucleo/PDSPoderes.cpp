// PUNHOS DE SHAOLIN — poderes e Fúria. Ver PDSPoderes.h.
#include "PDSPoderes.h"

namespace PDS
{
namespace Regras
{

namespace
{
bool LerComando(const std::string& Texto, EComandoDoPoder& Saida)
{
    if (Texto == "parado") Saida = EComandoDoPoder::Parado;
    else if (Texto == "frente") Saida = EComandoDoPoder::Frente;
    else if (Texto == "tras") Saida = EComandoDoPoder::Tras;
    else return false;
    return true;
}

const FPoder* Achar(const std::vector<FPoder>& Poderes, const std::string& Lutador, EComandoDoPoder Comando)
{
    for (const FPoder& P : Poderes)
    {
        if (P.Lutador == Lutador && P.Comando == Comando) return &P;
    }
    return nullptr;
}

constexpr float MiraMinimaDoPoder = 0.3f;
constexpr float CossenoDoPoder = 0.5f;
} // namespace

std::vector<FPoder> LerPoderes(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FPoder> Todos;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FPoder P;
        bool Ok = true;
        std::string Problema;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            float Numero = 0;
            if (Coluna == "Name") P.Chave = V;
            else if (Coluna == "Lutador") P.Lutador = V;
            else if (Coluna == "Golpe") P.Golpe = V;
            else if (Coluna == "Comando") { if (!LerComando(V, P.Comando)) { Ok = false; Problema = "comando desconhecido: " + V; } }
            else if (Coluna == "Capitulo") { Ok = LerNumeroDoCsv(V, Numero) && Ok; P.Capitulo = static_cast<int>(Numero); }
        }
        if (Ok && (P.Lutador.empty() || P.Golpe.empty())) { Ok = false; Problema = "sem lutador ou golpe"; }
        if (Ok && P.Capitulo < 1) { Ok = false; Problema = "capítulo tem de ser 1 ou mais"; }
        if (Ok && Achar(Todos, P.Lutador, P.Comando)) { Ok = false; Problema = "dois poderes no mesmo comando"; }
        if (!Ok)
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + (Problema.empty() ? std::string("número ilegível") : Problema));
            continue;
        }
        Todos.push_back(P);
    }
    return Todos;
}

EComandoDoPoder ComandoDoPoder(float MiraParaAFrente, float ForcaDaMira)
{
    if (ForcaDaMira < MiraMinimaDoPoder) return EComandoDoPoder::Parado;
    if (MiraParaAFrente >= CossenoDoPoder) return EComandoDoPoder::Frente;
    if (MiraParaAFrente <= -CossenoDoPoder) return EComandoDoPoder::Tras;
    return EComandoDoPoder::Parado;
}

bool PoderLiberado(const FPoder& Poder, int Fase)
{
    return Fase <= 0 || Poder.Capitulo <= Fase;
}

std::string EscolherPoder(const std::vector<FPoder>& Poderes, const std::string& Lutador, EComandoDoPoder Comando, int Fase)
{
    const FPoder* Pedido = Achar(Poderes, Lutador, Comando);
    if (Pedido && PoderLiberado(*Pedido, Fase)) return Pedido->Golpe;
    const FPoder* Parado = Achar(Poderes, Lutador, EComandoDoPoder::Parado);
    return Parado ? Parado->Golpe : std::string();
}

std::vector<std::string> PoderesLiberados(const std::vector<FPoder>& Poderes, const std::string& Lutador, int Fase)
{
    std::vector<std::string> Saida;
    for (EComandoDoPoder C : { EComandoDoPoder::Parado, EComandoDoPoder::Frente, EComandoDoPoder::Tras })
    {
        const FPoder* P = Achar(Poderes, Lutador, C);
        if (P && PoderLiberado(*P, Fase)) Saida.push_back(P->Golpe);
    }
    return Saida;
}

bool ComecarFuria(FFuria& Furia, FCombo& Combo, bool ChiInfinito)
{
    if (EstaNaFuria(Furia) || (!ChiInfinito && Combo.Chi < ChiMaximo))
    {
        return false;
    }
    if (!ChiInfinito)
    {
        Combo.Chi = 0;
    }
    Furia.Resta = DuracaoDaFuria;
    return true;
}

bool AvancarFuria(FFuria& Furia, float Dt)
{
    if (Furia.Resta <= 0.f)
    {
        return false;
    }
    Furia.Resta -= Dt;
    if (Furia.Resta <= 0.f)
    {
        Furia.Resta = 0.f;
        return true;
    }
    return false;
}

bool EstaNaFuria(const FFuria& Furia)
{
    return Furia.Resta > 0.f;
}

FAcertoEntrada GolpeNaFuria(FAcertoEntrada Entrada, const FFuria& Furia)
{
    if (EstaNaFuria(Furia))
    {
        Entrada.Dano *= DanoNaFuria;
    }
    return Entrada;
}

} // namespace Regras
} // namespace PDS
