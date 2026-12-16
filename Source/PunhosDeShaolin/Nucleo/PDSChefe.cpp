// PUNHOS DE SHAOLIN — a luta de cada chefe. Ver PDSChefe.h.
#include "PDSChefe.h"
#include "PDSIds.h"

#include <algorithm>
#include <cmath>
#include <sstream>

namespace PDS
{
namespace Regras
{

namespace
{
bool LerFim(const std::string& Texto, EFimDoChefe& Saida)
{
    if (Texto == "morre") Saida = EFimDoChefe::Morre;
    else if (Texto == "foge") Saida = EFimDoChefe::Foge;
    else if (Texto == "rende") Saida = EFimDoChefe::Rende;
    else if (Texto == "renasce") Saida = EFimDoChefe::Renasce;
    else return false;
    return true;
}

std::vector<std::string> Palavras(const std::string& Texto)
{
    std::vector<std::string> Saida;
    std::istringstream Fluxo(Texto);
    std::string Palavra;
    while (Fluxo >> Palavra)
    {
        Saida.push_back(Palavra);
    }
    return Saida;
}

bool EhDaFuria(const FChefe& Chefe, const std::string& Id)
{
    return std::find(Chefe.GolpesDaFuria.begin(), Chefe.GolpesDaFuria.end(), Id) != Chefe.GolpesDaFuria.end();
}

// A última etapa: a segunda vida de quem renasce, ou a única dos outros.
bool NaUltimaEtapa(const FChefe& Chefe, const FEstadoDoChefe& Estado)
{
    return Chefe.Fim != EFimDoChefe::Renasce || Estado.SegundaEtapa;
}

void Mudar(FEstadoDoChefe& Estado, EEtapaDoChefe Etapa)
{
    Estado.Etapa = Etapa;
    Estado.Tempo = 0;
}
} // namespace

std::vector<FChefe> LerChefes(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FChefe> Todos;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FChefe C;
        bool Ok = true;
        std::string Problema;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            if (Coluna == "Name") C.Lutador = V;
            else if (Coluna == "FuriaEm") Ok = LerNumeroDoCsv(V, C.FuriaEm) && Ok;
            else if (Coluna == "Grito") Ok = LerNumeroDoCsv(V, C.Grito) && Ok;
            else if (Coluna == "RaioDoGrito") Ok = LerNumeroDoCsv(V, C.RaioDoGrito) && Ok;
            else if (Coluna == "EmpurraoDoGrito") Ok = LerNumeroDoCsv(V, C.EmpurraoDoGrito) && Ok;
            else if (Coluna == "RapidezNaFuria") Ok = LerNumeroDoCsv(V, C.RapidezNaFuria) && Ok;
            else if (Coluna == "InvesteNaFuria") Ok = LerNumeroDoCsv(V, C.InvesteNaFuria) && Ok;
            else if (Coluna == "ArremessaNaFuria") Ok = LerNumeroDoCsv(V, C.ArremessaNaFuria) && Ok;
            else if (Coluna == "GolpesDaFuria") C.GolpesDaFuria = Palavras(V);
            else if (Coluna == "Corpo") { if (!LerCorpo(V, C.Corpo)) { Ok = false; Problema = "corpo desconhecido: " + V; } }
            else if (Coluna == "Fim") { if (!LerFim(V, C.Fim)) { Ok = false; Problema = "fim desconhecido: " + V; } }
            else if (Coluna == "Fuga") Ok = LerNumeroDoCsv(V, C.Fuga) && Ok;
            else if (Coluna == "Transformacao") Ok = LerNumeroDoCsv(V, C.Transformacao) && Ok;
            else if (Coluna == "SegundaVida") Ok = LerNumeroDoCsv(V, C.SegundaVida) && Ok;
            else if (Coluna == "ProtecaoEm") Ok = LerNumeroDoCsv(V, C.ProtecaoEm) && Ok;
        }
        if (Ok && C.Lutador.empty()) { Ok = false; Problema = "sem lutador"; }
        if (Ok && (C.FuriaEm < 0.f || C.FuriaEm >= 1.f)) { Ok = false; Problema = "FuriaEm fora de 0 a 1"; }
        if (Ok && (C.ProtecaoEm < 0.f || C.ProtecaoEm >= 1.f)) { Ok = false; Problema = "ProtecaoEm fora de 0 a 1"; }
        if (Ok && C.ProtecaoEm > 0.f && C.FuriaEm > 0.f && C.ProtecaoEm >= C.FuriaEm) { Ok = false; Problema = "a proteção vem depois da fúria"; }
        if (Ok && C.RapidezNaFuria <= 0.f) { Ok = false; Problema = "RapidezNaFuria tem de ser positiva"; }
        if (Ok && C.Fim == EFimDoChefe::Renasce && (C.SegundaVida <= 0.f || C.SegundaVida > 1.f || C.Transformacao <= 0.f))
        {
            Ok = false;
            Problema = "quem renasce precisa de SegundaVida (0 a 1) e Transformacao";
        }
        if (Ok && C.Fim == EFimDoChefe::Foge && C.Fuga <= 0.f) { Ok = false; Problema = "quem foge precisa de Fuga"; }
        if (Ok && C.Grito > 0.f && (C.RaioDoGrito < 0.f || C.EmpurraoDoGrito < 0.f)) { Ok = false; Problema = "grito negativo"; }
        if (!Ok)
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + (Problema.empty() ? std::string("número ilegível") : Problema));
            continue;
        }
        Todos.push_back(C);
    }
    return Todos;
}

const FChefe* AcharChefe(const std::vector<FChefe>& Chefes, const std::string& Lutador)
{
    for (const FChefe& C : Chefes)
    {
        if (MesmoId(C.Lutador, Lutador)) return &C;
    }
    return nullptr;
}

float PisoDeVida(const FChefe& Chefe, const FEstadoDoChefe& Estado, float VidaMax)
{
    if (Estado.Etapa == EEtapaDoChefe::Vencido)
    {
        return 0;
    }
    if (NaUltimaEtapa(Chefe, Estado) && Chefe.ProtecaoEm > 0.f)
    {
        return Chefe.ProtecaoEm * VidaMax;
    }
    if (Chefe.Fim == EFimDoChefe::Morre || Estado.SegundaEtapa)
    {
        return 0;
    }
    return 1;   // foge, rende ou renasce: nenhum golpe mata
}

std::vector<EEventoDoChefe> AvancarChefe(const FChefe& Chefe, FEstadoDoChefe& Estado, float Vida, float VidaMax, float Dt)
{
    std::vector<EEventoDoChefe> Eventos;
    Estado.Tempo += Dt;
    const float Piso = PisoDeVida(Chefe, Estado, VidaMax);
    const bool NoPiso = Piso > 0.f && Vida <= Piso + 1e-3f;

    switch (Estado.Etapa)
    {
    case EEtapaDoChefe::Normal:
    case EEtapaDoChefe::Gritando:
    case EEtapaDoChefe::Furia:
        if (NoPiso)
        {
            if (NaUltimaEtapa(Chefe, Estado) && Chefe.ProtecaoEm > 0.f)
            {
                Mudar(Estado, EEtapaDoChefe::Protegido);
                Eventos.push_back(EEventoDoChefe::ErguerProtecao);
            }
            else if (Chefe.Fim == EFimDoChefe::Foge)
            {
                Mudar(Estado, EEtapaDoChefe::Fugindo);
                Eventos.push_back(EEventoDoChefe::Fugir);
            }
            else if (Chefe.Fim == EFimDoChefe::Rende)
            {
                Mudar(Estado, EEtapaDoChefe::Rendido);
                Eventos.push_back(EEventoDoChefe::Render);
            }
            else if (Chefe.Fim == EFimDoChefe::Renasce && !Estado.SegundaEtapa)
            {
                Mudar(Estado, EEtapaDoChefe::Transformando);
                Eventos.push_back(EEventoDoChefe::Transformar);
            }
            break;
        }
        if (Estado.Etapa == EEtapaDoChefe::Normal && Chefe.FuriaEm > 0.f && Vida <= Chefe.FuriaEm * VidaMax)
        {
            if (Chefe.Grito > 0.f)
            {
                Mudar(Estado, EEtapaDoChefe::Gritando);
                Eventos.push_back(EEventoDoChefe::Gritar);
            }
            else
            {
                Mudar(Estado, EEtapaDoChefe::Furia);
                Eventos.push_back(EEventoDoChefe::VirarFuria);
            }
        }
        else if (Estado.Etapa == EEtapaDoChefe::Gritando && Estado.Tempo >= Chefe.Grito)
        {
            Mudar(Estado, EEtapaDoChefe::Furia);
            Eventos.push_back(EEventoDoChefe::VirarFuria);
        }
        break;
    case EEtapaDoChefe::Transformando:
        if (Estado.Tempo >= Chefe.Transformacao)
        {
            Estado.SegundaEtapa = true;
            Mudar(Estado, EEtapaDoChefe::Furia);    // o liberto já luta com tudo
            Eventos.push_back(EEventoDoChefe::Libertar);
        }
        break;
    case EEtapaDoChefe::Fugindo:
        if (Estado.Tempo >= Chefe.Fuga)
        {
            Mudar(Estado, EEtapaDoChefe::Vencido);
            Eventos.push_back(EEventoDoChefe::Sumir);
        }
        break;
    case EEtapaDoChefe::Protegido:
    case EEtapaDoChefe::Rendido:
    case EEtapaDoChefe::Vencido:
        break;
    }
    return Eventos;
}

bool ConjuntoAcertouChefe(FEstadoDoChefe& Estado)
{
    if (Estado.Etapa != EEtapaDoChefe::Protegido)
    {
        return false;
    }
    Mudar(Estado, EEtapaDoChefe::Vencido);
    return true;
}

float VidaAoLibertar(const FChefe& Chefe, float VidaMax)
{
    return std::max(1.f, Chefe.SegundaVida * VidaMax);
}

bool ChefePodeAgir(const FEstadoDoChefe& Estado)
{
    return Estado.Etapa == EEtapaDoChefe::Normal || Estado.Etapa == EEtapaDoChefe::Furia || Estado.Etapa == EEtapaDoChefe::Protegido;
}

ECorpo CorpoNaEtapa(const FChefe& Chefe, const FEstadoDoChefe& Estado)
{
    // O Feiticeiro liberto ganha corpo inteiro: passa a sangrar.
    return Chefe.Fim == EFimDoChefe::Renasce && Estado.SegundaEtapa ? ECorpo::Carne : Chefe.Corpo;
}

bool ChefeIntocavel(const FEstadoDoChefe& Estado)
{
    switch (Estado.Etapa)
    {
    case EEtapaDoChefe::Gritando:
    case EEtapaDoChefe::Transformando:
    case EEtapaDoChefe::Fugindo:
    case EEtapaDoChefe::Rendido:
    case EEtapaDoChefe::Vencido:
        return true;
    default:
        return false;
    }
}

bool ChefeVencidoNoPiso(const FChefe& Chefe, const FEstadoDoChefe& Estado, float Vida, float VidaMax)
{
    if (Estado.Etapa != EEtapaDoChefe::Normal && Estado.Etapa != EEtapaDoChefe::Gritando
        && Estado.Etapa != EEtapaDoChefe::Furia)
    {
        return false;
    }
    const float Piso = PisoDeVida(Chefe, Estado, VidaMax);
    if (!(Piso > 0.f && Vida <= Piso + 1e-3f) || (NaUltimaEtapa(Chefe, Estado) && Chefe.ProtecaoEm > 0.f))
    {
        return false;
    }
    return Chefe.Fim == EFimDoChefe::Foge || Chefe.Fim == EFimDoChefe::Rende;
}

bool ChefeNaFuria(const FEstadoDoChefe& Estado)
{
    return Estado.Etapa == EEtapaDoChefe::Furia || Estado.Etapa == EEtapaDoChefe::Protegido;
}

bool ChefePodeFicarTonto(const FChefe& Chefe)
{
    return Chefe.Fim == EFimDoChefe::Morre && Chefe.ProtecaoEm <= 0.f;
}

FPerfilIa PerfilNaEtapa(const FPerfilIa& Perfil, const FChefe& Chefe, const FEstadoDoChefe& Estado)
{
    if (!ChefeNaFuria(Estado))
    {
        return Perfil;
    }
    FPerfilIa P = Perfil;
    P.PausaMin = Perfil.PausaMin / Chefe.RapidezNaFuria;
    P.PausaMax = Perfil.PausaMax / Chefe.RapidezNaFuria;
    P.Investe = std::max(Perfil.Investe, Chefe.InvesteNaFuria);
    P.Arremessa = std::max(Perfil.Arremessa, Chefe.ArremessaNaFuria);
    return P;
}

std::vector<FGolpe> GolpesNaEtapa(const std::vector<FGolpe>& Golpes, const FChefe& Chefe, const FEstadoDoChefe& Estado)
{
    std::vector<FGolpe> DaFuria;
    std::vector<FGolpe> Comuns;
    for (const FGolpe& G : Golpes)
    {
        (EhDaFuria(Chefe, G.Id) ? DaFuria : Comuns).push_back(G);
    }
    if (!ChefeNaFuria(Estado))
    {
        return Comuns;
    }
    DaFuria.insert(DaFuria.end(), Comuns.begin(), Comuns.end());
    return DaFuria;
}

float VelocidadeNaEtapa(float Velocidade, const FChefe& Chefe, const FEstadoDoChefe& Estado)
{
    return ChefeNaFuria(Estado) ? Velocidade * Chefe.RapidezNaFuria : Velocidade;
}

FConjunto TentarConjunto(const std::vector<FMongeNoConjunto>& Monges, bool ChefeProtegido)
{
    FConjunto Melhor;
    float MenorDistancia = DistanciaDoConjunto + 1.f;
    auto Pronto = [](const FMongeNoConjunto& M) { return M.Vivo && M.ChiCheioAoPedir && M.PediuHa <= JanelaDoConjunto; };
    int Vivos = 0;
    for (const FMongeNoConjunto& M : Monges)
    {
        Vivos += M.Vivo ? 1 : 0;
    }
    for (size_t i = 0; i < Monges.size(); ++i)
    {
        for (size_t j = i + 1; j < Monges.size(); ++j)
        {
            if (!Pronto(Monges[i]) || !Pronto(Monges[j])) continue;
            const float Distancia = std::hypot(Monges[i].X - Monges[j].X, Monges[i].Y - Monges[j].Y);
            if (Distancia <= DistanciaDoConjunto && Distancia < MenorDistancia)
            {
                MenorDistancia = Distancia;
                Melhor.Sai = true;
                Melhor.A = static_cast<int>(i);
                Melhor.B = static_cast<int>(j);
                Melhor.Solo = false;
            }
        }
    }
    if (Melhor.Sai || !ChefeProtegido || Vivos != 1)
    {
        return Melhor;
    }
    // Sozinho contra a proteção: o outro monge entra para o golpe final (como na história).
    for (size_t i = 0; i < Monges.size(); ++i)
    {
        if (Pronto(Monges[i]))
        {
            Melhor.Sai = true;
            Melhor.A = static_cast<int>(i);
            Melhor.B = -1;
            Melhor.Solo = true;
            break;
        }
    }
    return Melhor;
}

FAcertoEntrada AcertoDoConjunto()
{
    FAcertoEntrada E;
    E.Dano = DanoDoConjunto;
    E.Recuo = 1500.f;
    E.Lanca = 900.f;
    E.Derruba = true;
    E.IgnoraDefesa = true;
    E.LadoDaOrigem = ELado::Jogador;
    E.Natureza = ENatureza::Fogo;
    E.Especial = true;
    return E;
}

} // namespace Regras
} // namespace PDS
