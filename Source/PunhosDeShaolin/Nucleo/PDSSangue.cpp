// PUNHOS DE SHAOLIN — sangue e desmembramento. Ver PDSSangue.h.
#include "PDSSangue.h"

#include <algorithm>
#include <vector>

namespace PDS
{
namespace Regras
{

FSangue SangueDoAcerto(const FAcertoEntrada& Entrada, EReacao Reacao, bool SangueLigado)
{
    FSangue S;
    if (!SangueLigado || Reacao == EReacao::Bloqueou || Entrada.Dano <= 0.f) return S;
    const bool Morreu = Reacao == EReacao::Morto;
    if (Entrada.Natureza == ENatureza::Fogo)
    {
        S.Queima = true;
        return S;
    }
    float I = std::max(IntensidadeMinima, std::min(1.f, Entrada.Dano / DanoDeSangueCheio));
    if (Entrada.Natureza == ENatureza::Corte) I = std::min(1.f, I * CorteSangraMais);
    if (Morreu) I = 1.f;
    S.Intensidade = I;
    S.Jatos = 1 + static_cast<int>(I * 3.f) + (Entrada.Natureza == ENatureza::Corte ? 2 : 0) + (Morreu ? 2 : 0);
    S.Jatos = std::min(JatosNoMaximo, S.Jatos);
    S.Respingo = I >= 0.3f || Morreu;
    S.Poca = Morreu;
    S.Pedacos = Morreu ? PedacosDaMorte : Entrada.Dano >= DanoDeDoisPedacos ? 2 : Entrada.Dano >= DanoDoPedaco ? 1 : 0;
    S.SujarCorpo = SujeiraPorAcerto * I * (Entrada.Natureza == ENatureza::Corte ? 2.f : 1.f);
    return S;
}

namespace
{
int Indice(EParte Parte) { return static_cast<int>(Parte) - 1; }

bool Livre(const FCorpo& Corpo, EParte Parte)
{
    return Parte != EParte::Nenhuma && !Corpo.Arrancada[Indice(Parte)];
}

EParte DoLado(bool Perna, bool Direita)
{
    if (Perna) return Direita ? EParte::PernaDireita : EParte::PernaEsquerda;
    return Direita ? EParte::BracoDireito : EParte::BracoEsquerdo;
}

FCorte Arrancar(EParte Parte, const FAcertoEntrada& E, FCorpo& Corpo, FAleatorio& Rng)
{
    Corpo.Arrancada[Indice(Parte)] = true;
    FCorte Corte;
    Corte.Parte = Parte;
    Corte.Impulso = ImpulsoBase + E.Dano * ImpulsoPorDano;
    Corte.Subida = Parte == EParte::Cabeca ? SubidaDaCabeca : SubidaDaParte;
    Corte.Giro = Rng.Entre(-720.f, 720.f);
    return Corte;
}
} // namespace

bool LerCorpo(const std::string& Texto, ECorpo& Saida)
{
    if (Texto == "carne" || Texto.empty()) Saida = ECorpo::Carne;
    else if (Texto == "pedra") Saida = ECorpo::Pedra;
    else if (Texto == "sombra") Saida = ECorpo::Sombra;
    else return false;
    return true;
}

FSangue SangueNoCorpo(FSangue Sangue, ECorpo Corpo)
{
    if (Corpo == ECorpo::Carne)
    {
        return Sangue;
    }
    Sangue.Respingo = false;
    Sangue.Poca = false;
    Sangue.SujarCorpo = 0;
    Sangue.Pedacos = 0;
    if (Corpo == ECorpo::Pedra)
    {
        Sangue.Queima = false;      // pedra não pega fogo: o fogo sai como lasca quente pelo mesmo jato
    }
    return Sangue;
}

bool CorpoPerdeParte(ECorpo Corpo)
{
    return Corpo != ECorpo::Pedra;
}

FCorte DecidirCorte(const FPedidoDeCorte& Pedido, FCorpo& Corpo, FAleatorio& Rng)
{
    FCorte Corte;
    const FAcertoEntrada& E = Pedido.Entrada;
    if (!Pedido.SangueLigado || !Pedido.Morreu || !CorpoPerdeParte(Pedido.Corpo)) return Corte;

    EParte Parte = EParte::Nenhuma;
    if (Pedido.Finalizacao)
    {
        Parte = EParte::Cabeca;
    }
    else
    {
        // Chefe só perde parte na finalização; fogo queima, não arranca.
        if (Pedido.Chefe || E.Natureza == ENatureza::Fogo) return Corte;
        float Chance = E.Natureza == ENatureza::Corte ? ChanceNoCorte
                     : E.Dano >= 14.f ? ChanceNaPancadaForte
                     : E.Dano >= 10.f ? ChanceNaPancadaMedia : ChanceNaPancadaFraca;
        if (E.Especial) Chance += ChanceAMaisNoEspecial;
        if (!Rng.Chance(std::min(1.f, Chance))) return Corte;
        const float ACabeca = E.Natureza == ENatureza::Corte ? CabecaNoCorte : E.Dano >= 14.f ? CabecaNaPancadaForte : 0.f;
        if (ACabeca > 0.f && Rng.Chance(ACabeca)) Parte = EParte::Cabeca;
        else Parte = DoLado(E.ComOPe, Pedido.GolpeDaDireita);
    }

    // Já arrancada: tenta a do outro lado; a cabeça não tem outra.
    if (!Livre(Corpo, Parte))
    {
        if (Parte == EParte::Cabeca) return Corte;
        const bool Perna = Parte == EParte::PernaEsquerda || Parte == EParte::PernaDireita;
        Parte = DoLado(Perna, !Pedido.GolpeDaDireita);
        if (!Livre(Corpo, Parte)) return Corte;
    }

    return Arrancar(Parte, E, Corpo, Rng);
}

FCorte DecidirOutroCorte(const FPedidoDeCorte& Pedido, FCorpo& Corpo, FAleatorio& Rng)
{
    const FAcertoEntrada& E = Pedido.Entrada;
    const bool Brutal = E.Natureza == ENatureza::Corte || E.Especial || E.Dano >= 14.f;
    std::vector<EParte> Sobram;
    for (EParte Parte : { EParte::Cabeca, EParte::BracoEsquerdo, EParte::BracoDireito, EParte::PernaEsquerda, EParte::PernaDireita })
    {
        if (Livre(Corpo, Parte)) Sobram.push_back(Parte);
    }
    // Inteiro: o primeiro corte não saiu (ou não podia sair: chefe, fogo, pedra, sangue desligado).
    if (!Pedido.SangueLigado || !Pedido.Morreu || Pedido.Finalizacao || !Brutal || Sobram.empty() || Sobram.size() == 5
        || !Rng.Chance(ChanceDeOutraParte)) return FCorte();
    const int Qual = std::min(static_cast<int>(Sobram.size()) - 1, static_cast<int>(Rng.Entre(0.f, static_cast<float>(Sobram.size()))));
    return Arrancar(Sobram[static_cast<size_t>(Qual)], E, Corpo, Rng);
}

float EsfriarQueimado(float Queimado, float Tempo)
{
    return std::max(std::min(Queimado, QueimadoDepoisDoFogo), Queimado - EsfriaPorSegundo * Tempo);
}

int QuantosTirar(int NoChao, int Maximo)
{
    return std::max(0, NoChao + 1 - std::max(1, Maximo));
}

} // namespace Regras
} // namespace PDS
