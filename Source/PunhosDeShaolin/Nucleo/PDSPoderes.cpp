// PUNHOS DE SHAOLIN — poderes e Fúria. Ver PDSPoderes.h.
#include "PDSPoderes.h"
#include "PDSIds.h"
#include "PDSProgresso.h"

#include <algorithm>
#include <cmath>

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
        if (MesmoId(P.Lutador, Lutador) && P.Comando == Comando) return &P;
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

namespace
{
bool Normalizar(float& X, float& Y)
{
    const float Tamanho = std::sqrt(X * X + Y * Y);
    if (Tamanho < 1e-4f) return false;
    X /= Tamanho;
    Y /= Tamanho;
    return true;
}
}

void AnotarOlharDaMira(FOlharAntesDaMira& Memoria, float MiraX, float MiraY, float OlharX, float OlharY, float Dt)
{
    const bool TemOlhar = Normalizar(OlharX, OlharY);
    const float Forca = std::sqrt(MiraX * MiraX + MiraY * MiraY);
    if (Forca < MiraMinimaDoPoder || !Normalizar(MiraX, MiraY))
    {
        // Analógico solto: o olhar acompanha o monge, pronto para a próxima mira.
        Memoria.ComMira = false;
        Memoria.Idade = 0.f;
        if (TemOlhar) { Memoria.X = Memoria.UltimoX = OlharX; Memoria.Y = Memoria.UltimoY = OlharY; }
        return;
    }
    const float Cosseno = MiraX * Memoria.MiraX + MiraY * Memoria.MiraY;
    if (!Memoria.ComMira || Cosseno < CossenoDoPoder)
    {
        // A mira saltou para um lado novo: guarda o olhar do quadro anterior (neste, o monge já começou a virar).
        Memoria.Idade = 0.f;
        Memoria.ComMira = true;
        if (Memoria.UltimoX != 0.f || Memoria.UltimoY != 0.f) { Memoria.X = Memoria.UltimoX; Memoria.Y = Memoria.UltimoY; }
        else if (TemOlhar) { Memoria.X = OlharX; Memoria.Y = OlharY; }
    }
    else if (Cosseno < CossenoDaMiraParada)
    {
        // Girando: o olhar guardado fica (o de antes do giro) e a janela recomeça.
        Memoria.Idade = 0.f;
    }
    else
    {
        Memoria.Idade += Dt > 0.f ? Dt : 0.f;
        // Parada há bastante tempo: o monge já virou; o olhar guardado passa a ser o de agora.
        if (Memoria.Idade > JanelaDoOlharAntigo && TemOlhar) { Memoria.X = OlharX; Memoria.Y = OlharY; }
    }
    if (TemOlhar) { Memoria.UltimoX = OlharX; Memoria.UltimoY = OlharY; }
    Memoria.MiraX = MiraX;
    Memoria.MiraY = MiraY;
}

void OlharParaOComando(const FOlharAntesDaMira& Memoria, float OlharX, float OlharY, float& SaidaX, float& SaidaY)
{
    if (Memoria.ComMira && Memoria.Idade <= JanelaDoOlharAntigo)
    {
        SaidaX = Memoria.X;
        SaidaY = Memoria.Y;
        return;
    }
    SaidaX = OlharX;
    SaidaY = OlharY;
    if (!Normalizar(SaidaX, SaidaY)) { SaidaX = Memoria.X; SaidaY = Memoria.Y; }
}

bool PoderLiberado(const FPoder& Poder, int Fase)
{
    return Fase <= 0 || Poder.Capitulo <= Fase;
}

int FaseQueLiberaPoderes(int FaseJogada, int FaseAlcancada)
{
    if (FaseJogada <= 0) return 0;
    if (FaseJogada > UltimaFase) return std::max(1, FaseAlcancada);
    return std::max(FaseJogada, FaseAlcancada);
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

bool ComecarFuria(FFuria& Furia, FCombo& Combo, bool ChiInfinito, float Extra)
{
    if (EstaNaFuria(Furia) || (!ChiInfinito && Combo.Chi < ChiMaximo))
    {
        return false;
    }
    if (!ChiInfinito)
    {
        Combo.Chi = 0;
    }
    Furia.Duracao = DuracaoDaFuria + std::max(0.f, Extra);
    Furia.Resta = Furia.Duracao;
    Furia.ChiParado = Combo.Chi;
    return true;
}

void SegurarChiNaFuria(FCombo& Combo, FFuria& Furia)
{
    if (!EstaNaFuria(Furia))
    {
        return;
    }
    if (Combo.Chi > Furia.ChiParado)
    {
        Combo.Chi = Furia.ChiParado;
    }
    else
    {
        Furia.ChiParado = Combo.Chi;     // gastou: o que sobrou é o novo teto
    }
}

float FracaoDaFuria(const FFuria& Furia)
{
    if (!EstaNaFuria(Furia) || Furia.Duracao <= 0.f)
    {
        return 0.f;
    }
    return std::min(1.f, Furia.Resta / Furia.Duracao);
}

bool EncerrarFuria(FFuria& Furia)
{
    const bool Estava = EstaNaFuria(Furia);
    Furia = FFuria();
    return Estava;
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
