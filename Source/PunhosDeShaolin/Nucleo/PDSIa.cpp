// PUNHOS DE SHAOLIN — como o inimigo pensa. Ver PDSIa.h.
#include "PDSIa.h"

#include <algorithm>

namespace PDS
{
namespace Regras
{

float FAleatorio::Proximo()
{
    Estado ^= Estado << 13;
    Estado ^= Estado >> 17;
    Estado ^= Estado << 5;
    return static_cast<float>(Estado >> 8) / 16777216.f;   // 24 bits: nunca chega a 1
}

FCerebroIa CriarCerebro(FAleatorio& Rng)
{
    FCerebroIa C;
    C.Pausa = Rng.Entre(0.2f, 0.5f);
    C.LadoDoCerco = Rng.Chance(0.5f) ? 1 : -1;
    return C;
}

std::string EscolherGolpe(const std::vector<FGolpe>& GolpesDoLutador, FAleatorio& Rng)
{
    float Total = 0;
    for (const FGolpe& G : GolpesDoLutador) Total += G.PesoIa > 0 ? G.PesoIa : 0;
    if (Total <= 0) return std::string();
    float Sorteio = Rng.Proximo() * Total;
    const FGolpe* Ultimo = nullptr;
    for (const FGolpe& G : GolpesDoLutador)
    {
        if (G.PesoIa <= 0) continue;
        Ultimo = &G;
        Sorteio -= G.PesoIa;
        if (Sorteio <= 0) return G.Id;
    }
    return Ultimo ? Ultimo->Id : std::string();
}

namespace
{
const FGolpe* GolpePorId(const std::vector<FGolpe>& Golpes, const char* Id)
{
    for (const FGolpe& G : Golpes)
        if (G.Id == Id) return &G;
    return nullptr;
}

const FGolpe* PrimeiroProjetil(const std::vector<FGolpe>& Golpes)
{
    for (const FGolpe& G : Golpes)
        if (G.Tipo == ETipoGolpe::Projetil) return &G;
    return nullptr;
}

FDecisaoIa Decisao(EAcaoIa Acao, const FCerebroIa& Cerebro)
{
    FDecisaoIa D;
    D.Acao = Acao;
    D.LadoDoCerco = Cerebro.LadoDoCerco;
    return D;
}

FDecisaoIa Ataque(const std::string& Golpe, bool PedeFicha, const FCerebroIa& Cerebro)
{
    FDecisaoIa D = Decisao(EAcaoIa::Atacar, Cerebro);
    D.Golpe = Golpe;
    D.PedeFicha = PedeFicha;
    return D;
}

void RecuarDepois(const FPerfilIa& Perfil, FCerebroIa& Cerebro, FAleatorio& Rng)
{
    if (Perfil.Espera > 0) Cerebro.Recuando = Rng.Entre(RecuoDoBandoMin, RecuoDoBandoMax);
}

FDecisaoIa Pausar(const FPerfilIa& Perfil, FCerebroIa& Cerebro, FAleatorio& Rng)
{
    Cerebro.Pausa = Rng.Entre(Perfil.PausaMin, Perfil.PausaMax);
    return Decisao(EAcaoIa::Esperar, Cerebro);
}
} // namespace

int EscolherQuemAtacar(const std::vector<FMongeNaMira>& Monges)
{
    int Melhor = -1;
    float MenorConta = 0;
    for (size_t I = 0; I < Monges.size(); ++I)
    {
        const float Conta = Monges[I].Distancia + AfastaPorQuemJaMira * static_cast<float>(Monges[I].JaMiram);
        if (Melhor < 0 || Conta < MenorConta)
        {
            Melhor = static_cast<int>(I);
            MenorConta = Conta;
        }
    }
    return Melhor;
}

float ChanceDeDefenderNoGolpe(float DefendePorQuadro)
{
    const float NaoDefendeNoQuadro = 1.f - std::clamp(DefendePorQuadro, 0.f, 1.f);
    float NaoDefendeNoGolpe = 1.f;
    for (int Quadro = 0; Quadro < QuadrosDeReacaoNoPrototipo; ++Quadro)
    {
        NaoDefendeNoGolpe *= NaoDefendeNoQuadro;
    }
    return 1.f - NaoDefendeNoGolpe;
}

float DistanciaDoCerco(const FPerfilIa& Perfil, const FCerebroIa& Cerebro, bool FichaLivre)
{
    return Perfil.Espera > 0 && (!FichaLivre || Cerebro.Recuando > 0) ? Perfil.Espera : Perfil.Alcance - RecuoDoCerco;
}

FDecisaoIa PensarIa(const FPerfilIa& Perfil, const std::vector<FGolpe>& GolpesDoLutador, FCerebroIa& Cerebro,
                    const FVisaoIa& Visao, float Dt, FAleatorio& Rng)
{
    // Segurando a defesa: continua até o tempo acabar.
    if (Cerebro.DefendendoPor > 0)
    {
        Cerebro.DefendendoPor -= Dt;
        return Decisao(Cerebro.DefendendoPor > 0 ? EAcaoIa::Defender : EAcaoIa::Esperar, Cerebro);
    }
    if (!Visao.TemAlvo || !Visao.PodeAgir) return Decisao(EAcaoIa::Nada, Cerebro);

    Cerebro.Recuando = std::max(0.f, Cerebro.Recuando - Dt);
    const bool MinhaVez = Visao.FichaLivre && Cerebro.Recuando <= 0;

    // Defender quando o alvo começa um golpe de perto.
    if (Perfil.Defende > 0 && Visao.AlvoIniciandoGolpe && Visao.Distancia < DistanciaParaDefender
        && Rng.Chance(ChanceDeDefenderNoGolpe(Perfil.Defende)))
    {
        Cerebro.DefendendoPor = DuracaoDaDefesaIa;
        return Decisao(EAcaoIa::Defender, Cerebro);
    }

    if (Cerebro.Pausa > 0)
    {
        Cerebro.Pausa -= Dt;
        return Decisao(EAcaoIa::Esperar, Cerebro);
    }

    // Atirador: fica na faixa de distância e atira de lá. Atirar não pede ficha (a ficha é para o cerco de perto).
    if (Perfil.DistanciaMax > 0)
    {
        if (Visao.Distancia >= Perfil.DistanciaMin && Visao.Distancia <= Perfil.DistanciaMax)
        {
            if (Rng.Chance(Perfil.Agressividade))
            {
                const std::string Golpe = EscolherGolpe(GolpesDoLutador, Rng);
                if (!Golpe.empty()) return Ataque(Golpe, false, Cerebro);
            }
            return Pausar(Perfil, Cerebro, Rng);
        }
        if (Visao.Distancia < AtiradorPertoDemais && GolpePorId(GolpesDoLutador, "soco1") && Rng.Chance(0.5f))
        {
            return Ataque("soco1", false, Cerebro);
        }
        FDecisaoIa D = Decisao(Visao.Distancia < Perfil.DistanciaMin ? EAcaoIa::Afastar : EAcaoIa::Aproximar, Cerebro);
        D.DistanciaAlvo = 0.5f * (Perfil.DistanciaMin + Perfil.DistanciaMax);
        return D;
    }

    // Chefe que arremessa de longe.
    if (Perfil.Arremessa > 0 && Visao.Distancia > ArremessoMin)
    {
        const FGolpe* Projetil = PrimeiroProjetil(GolpesDoLutador);
        if (Projetil && Rng.Chance(Perfil.Arremessa * Dt * 4.f)) return Ataque(Projetil->Id, false, Cerebro);
    }

    // Investida de meia distância (precisa de ficha: chega batendo).
    if (Perfil.Investe > 0 && Visao.Distancia > InvestidaMin && Visao.Distancia < InvestidaMax && MinhaVez &&
        GolpePorId(GolpesDoLutador, "investida") && Rng.Chance(Perfil.Investe * Dt * 3.f))
    {
        RecuarDepois(Perfil, Cerebro, Rng);
        return Ataque("investida", true, Cerebro);
    }

    // Sem ficha, quem tem distância de espera não cola no alvo: espera de longe a vez.
    const float Cerco = DistanciaDoCerco(Perfil, Cerebro, Visao.FichaLivre);
    if (Perfil.Espera > 0 && !MinhaVez && Visao.Distancia <= Cerco + FolgaDoAlcance)
    {
        return Pausar(Perfil, Cerebro, Rng);
    }

    // Perto: ataca (se tiver ficha e vontade) ou pausa e às vezes troca de lado no cerco.
    if (Visao.Distancia <= Perfil.Alcance + FolgaDoAlcance)
    {
        if (MinhaVez && Rng.Chance(Perfil.Agressividade))
        {
            const std::string Golpe = EscolherGolpe(GolpesDoLutador, Rng);
            if (!Golpe.empty())
            {
                RecuarDepois(Perfil, Cerebro, Rng);
                return Ataque(Golpe, true, Cerebro);
            }
        }
        FDecisaoIa D = Pausar(Perfil, Cerebro, Rng);
        if (Rng.Chance(ChanceDeTrocarDeLado)) Cerebro.LadoDoCerco = -Cerebro.LadoDoCerco;
        D.LadoDoCerco = Cerebro.LadoDoCerco;
        return D;
    }

    FDecisaoIa D = Decisao(EAcaoIa::Aproximar, Cerebro);
    D.DistanciaAlvo = Cerco;
    return D;
}

// ── Chefes ───────────────────────────────────────────────────────────────────────────────
void ChefeApanhou(FMemoriaDoChefe& Memoria)
{
    ++Memoria.GolpesLevados;
}

EAcaoDoChefe PensarChefe(const FPerfilIa& Perfil, FMemoriaDoChefe& Memoria, float Vida, float VidaMax, bool PodeSumir, bool TemAlvo)
{
    if (!TemAlvo || Vida <= 0.f) return EAcaoDoChefe::Nada;
    if (Perfil.Teleporta > 0 && Memoria.GolpesLevados >= Perfil.Teleporta && PodeSumir) return EAcaoDoChefe::Teleportar;
    if (Perfil.Invoca && Memoria.Invocacoes < MarcosDeInvocacao && VidaMax > 0.f)
    {
        // Marcos aos 66% e aos 33% da vida, como no protótipo.
        static const float Marcos[MarcosDeInvocacao] = { 0.66f, 0.33f };
        if (Vida <= VidaMax * Marcos[Memoria.Invocacoes])
        {
            ++Memoria.Invocacoes;
            return EAcaoDoChefe::Invocar;
        }
    }
    return EAcaoDoChefe::Nada;
}

void Teleportou(FMemoriaDoChefe& Memoria, FCerebroIa& Cerebro)
{
    Memoria.GolpesLevados = 0;
    Cerebro.Pausa = PausaDepoisDoTeleporte;
    Cerebro.DefendendoPor = 0;
}

void ManterDefesaAoBloquear(FCerebroIa& Cerebro)
{
    Cerebro.DefendendoPor = std::max(Cerebro.DefendendoPor, DuracaoDaDefesaIa);
}

} // namespace Regras
} // namespace PDS
