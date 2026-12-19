// PUNHOS DE SHAOLIN — a nota de estilo. Ver PDSEstilo.h.
#include "PDSEstilo.h"

#include "PDSTextosDaTela.h"

#include <algorithm>
#include <cmath>

namespace PDS
{
namespace Regras
{

float ValorDaAcao(EAcaoDeEstilo Acao)
{
    switch (Acao)
    {
    case EAcaoDeEstilo::Soco: return 3.f;
    case EAcaoDeEstilo::Chute: return 4.f;
    case EAcaoDeEstilo::Malabarismo: return 8.f;
    case EAcaoDeEstilo::Arremesso: return 10.f;
    case EAcaoDeEstilo::Armadilha: return 18.f;
    case EAcaoDeEstilo::Especial: return 10.f;
    case EAcaoDeEstilo::Finalizacao: return 25.f;
    case EAcaoDeEstilo::EsquivaPerfeita: return 15.f;
    case EAcaoDeEstilo::Contra: return 12.f;
    case EAcaoDeEstilo::Dupla: return 6.f;
    case EAcaoDeEstilo::Aparar: return 15.f;
    }
    return 0.f;
}

ENotaDeEstilo NotaDoValor(float Valor)
{
    if (Valor >= 80.f) return ENotaDeEstilo::Dragao;
    if (Valor >= 60.f) return ENotaDeEstilo::Mestre;
    if (Valor >= 40.f) return ENotaDeEstilo::Monge;
    if (Valor >= 20.f) return ENotaDeEstilo::Discipulo;
    return ENotaDeEstilo::Novico;
}

ENotaDeEstilo NotaDoMedidor(const FMedidorDeEstilo& Medidor)
{
    return NotaDoValor(Medidor.Valor);
}

const char* NomeDaNota(ENotaDeEstilo Nota)
{
    switch (Nota)
    {
    case ENotaDeEstilo::Novico: return PDS_TX("Noviço");
    case ENotaDeEstilo::Discipulo: return PDS_TX("Discípulo");
    case ENotaDeEstilo::Monge: return PDS_TX("Monge");
    case ENotaDeEstilo::Mestre: return PDS_TX("Mestre");
    case ENotaDeEstilo::Dragao: return PDS_TX("Dragão");
    }
    return "";
}

float PontosPorSegundoNaNota(ENotaDeEstilo Nota)
{
    switch (Nota)
    {
    case ENotaDeEstilo::Novico: return 0.f;
    case ENotaDeEstilo::Discipulo: return 5.f;
    case ENotaDeEstilo::Monge: return 10.f;
    case ENotaDeEstilo::Mestre: return 20.f;
    case ENotaDeEstilo::Dragao: return 40.f;
    }
    return 0.f;
}

float FracaoDentroDaNota(const FMedidorDeEstilo& Medidor)
{
    const float Faixa = MaximoDeEstilo / static_cast<float>(NumeroDeNotas);
    const float Inicio = static_cast<float>(static_cast<int>(NotaDoMedidor(Medidor))) * Faixa;
    return std::min(1.f, std::max(0.f, (Medidor.Valor - Inicio) / Faixa));
}

float RegistrarAcao(FMedidorDeEstilo& Medidor, EAcaoDeEstilo Acao)
{
    Medidor.Parado = 0.f;
    int Vezes = 0;
    if (Acao == EAcaoDeEstilo::Dupla)
    {
        Vezes = ++Medidor.DuplasSeguidas;
    }
    else
    {
        if (Medidor.TemUltima && Medidor.Ultima == Acao) ++Medidor.Seguidas;
        else { Medidor.Seguidas = 1; Medidor.DuplasSeguidas = 0; }
        Medidor.TemUltima = true;
        Medidor.Ultima = Acao;
        Vezes = Medidor.Seguidas;
    }
    const int Excesso = std::max(0, Vezes - RepeticoesSemPerda);
    const float Ganho = ValorDaAcao(Acao) / std::pow(2.f, static_cast<float>(Excesso));
    const float Antes = Medidor.Valor;
    Medidor.Valor = std::min(MaximoDeEstilo, Medidor.Valor + Ganho);
    return Medidor.Valor - Antes;
}

void PerderEstilo(FMedidorDeEstilo& Medidor)
{
    Medidor.Valor = std::max(0.f, Medidor.Valor - EstiloPerdidoAoApanhar);
    Medidor.TemUltima = false;
    Medidor.Seguidas = 0;
    Medidor.DuplasSeguidas = 0;
}

bool AvancarEstilo(FMedidorDeEstilo& Medidor, float Dt)
{
    const ENotaDeEstilo Antes = NotaDoMedidor(Medidor);
    Medidor.Bonus += PontosPorSegundoNaNota(Antes) * Dt;
    Medidor.Parado += Dt;
    if (Medidor.Parado > EstiloParadoAntesDeCair)
    {
        Medidor.Valor = std::max(0.f, Medidor.Valor - QuedaDoEstilo * Dt);
    }
    return NotaDoMedidor(Medidor) != Antes;
}

long long ColherBonusDeEstilo(FMedidorDeEstilo& Medidor)
{
    const long long Pago = static_cast<long long>(std::floor(Medidor.Bonus));
    Medidor.Bonus = 0.f;
    return Pago;
}

EAcaoDeEstilo AcaoDoAcerto(const FGolpe& Golpe, EReacao Reacao)
{
    if (Reacao == EReacao::Malabarismo) return EAcaoDeEstilo::Malabarismo;
    if (Golpe.Chi > 0) return EAcaoDeEstilo::Especial;
    if (Golpe.Id.compare(0, 5, "chute") == 0 || Golpe.Id == "pisao") return EAcaoDeEstilo::Chute;
    return EAcaoDeEstilo::Soco;
}

} // namespace Regras
} // namespace PDS
