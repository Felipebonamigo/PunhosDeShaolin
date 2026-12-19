// PUNHOS DE SHAOLIN — a parte do combate que as armadilhas do cenário (APDSArmadilhaDoCenario) e o caminho do monge
// usam. As regras estão no núcleo (Nucleo/PDSArmadilha.h e Nucleo/PDSCaminho.h).
#include "PDSComponenteCombate.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSSubsistemaLuta.h"
#include "PDSTabelas.h"
#include "Engine/World.h"

#include "Animation/AnimMontage.h"
#include "GameFramework/CharacterMovementComponent.h"

using namespace PDS::Regras;

namespace
{
// Quem não pode ficar tonto (o chefe) só cambaleia com o sino, no máximo isto.
constexpr float DuracaoAtingidoDoSino = 0.6f;

bool EstaDePe(EPDSEstado E)
{
    return E == EPDSEstado::Livre || E == EPDSEstado::Atacando || E == EPDSEstado::Defendendo
        || E == EPDSEstado::Atingido || E == EPDSEstado::Tonto || E == EPDSEstado::Provocando;
}
} // namespace

EComoChegou UPDSComponenteCombate::ComoEstaChegando() const
{
    if (Estado == EPDSEstado::Arremessado)
    {
        return EComoChegou::Arremessado;
    }
    if (Estado == EPDSEstado::Lancado)
    {
        return EComoChegou::Lancado;
    }
    if (Estado == EPDSEstado::Caido)
    {
        return EComoChegou::Caido;
    }
    return EComoChegou::Andando;
}

UPDSComponenteCombate* UPDSComponenteCombate::GetQuemMeJogou() const
{
    if (Estado == EPDSEstado::Arremessado && Arremessador.IsValid())
    {
        return Arremessador.Get();
    }
    return QuemMeLancou.Get();
}

UPDSComponenteCombate* UPDSComponenteCombate::GetQuemMeEmpurrou() const
{
    const UWorld* Mundo = GetWorld();
    if (!Mundo || !QuemMeEmpurrou.IsValid())
    {
        return nullptr;
    }
    return EmpurraoAindaConta(static_cast<float>(Mundo->GetTimeSeconds() - EmpurradoEm)) ? QuemMeEmpurrou.Get() : nullptr;
}

void UPDSComponenteCombate::LembrarEmpurrao(UPDSComponenteCombate* Quem)
{
    const UWorld* Mundo = GetWorld();
    if (!Quem || Quem == this || Quem->Lado == Lado || !Mundo)
    {
        return;
    }
    QuemMeEmpurrou = Quem;
    EmpurradoEm = Mundo->GetTimeSeconds();
}

void UPDSComponenteCombate::Atordoar(float Segundos)
{
    if (!EstaVivo() || !EstaDePe(Estado) || Segundos <= 0.f)
    {
        return;
    }
    InterromperGolpe();
    SoltarPreso();
    // Chefe nenhum fica tonto com o sino, nem a Grão-Presa (que fica tonta no fim da luta, para a cena final): tonto,
    // ele poderia ser finalizado de vida cheia.
    const bool bTonto = bPodeFicarTonto && !bChefe;
    // O tonto do sino não é a chance de poupar (ContarInimigo): quem o grupo matar depois não conta como poupado.
    const bool bJaFicouTonto = bFicouTonto;
    MudarEstado(bTonto ? EPDSEstado::Tonto : EPDSEstado::Atingido);
    bFicouTonto = bJaFicouTonto;
    DuracaoForcada = bTonto ? Segundos : FMath::Min(Segundos, DuracaoAtingidoDoSino);
    if (MontagemAtingido)
    {
        TocarMontagem(MontagemAtingido, MontagemAtingido->GetPlayLength());
    }
}

void UPDSComponenteCombate::Prender(float Segundos)
{
    if (!EstaVivo() || !EstaDePe(Estado) || Segundos <= 0.f)
    {
        return;
    }
    InterromperGolpe();
    MudarEstado(EPDSEstado::Atingido);
    DuracaoForcada = Segundos;
    if (UCharacterMovementComponent* Movimento = GetMovimento())
    {
        Movimento->StopMovementImmediately();
    }
}

void UPDSComponenteCombate::Enroscar(float Segundos)
{
    // Chega voando (Lancado, Arremessado) ou o golpe do cenário já o pôs em Atingido.
    const bool bVoando = Estado == EPDSEstado::Lancado || Estado == EPDSEstado::Arremessado;
    if (!EstaVivo() || Segundos <= 0.f || EstaIntocavelOuProtegido() || !(bVoando || EstaDePe(Estado)))
    {
        return;
    }
    InterromperGolpe();
    SoltarPreso();
    // O inimigo enroscado fica tonto (pode ser finalizado); o chefe (nenhum, nem a Grão-Presa) e o monge só ficam presos.
    // Como no sino, o tonto das correntes não conta como chance de poupar.
    const bool bJaFicouTonto = bFicouTonto;
    MudarEstado(Lado == EPDSLado::Inimigo && bPodeFicarTonto && !bChefe ? EPDSEstado::Tonto : EPDSEstado::Atingido);
    bFicouTonto = bJaFicouTonto;
    DuracaoForcada = Segundos;
    if (UCharacterMovementComponent* Movimento = GetMovimento())
    {
        // Para no ar e cai ali: sem o lançamento pendente do golpe e com a gravidade de quem está de pé.
        Movimento->GravityScale = GravidadeNormal;
        Movimento->ClearAccumulatedForces();
        Movimento->StopMovementImmediately();
    }
    // A de enroscado, se o Blueprint pôs; senão, a de atingido.
    if (UAnimMontage* Montagem = MontagemEnroscado ? MontagemEnroscado.Get() : MontagemAtingido.Get())
    {
        TocarMontagem(Montagem, Montagem->GetPlayLength());
    }
}

int32 UPDSComponenteCombate::GanharEstilo(const FArmadilha& Armadilha, bool bContaNasConquistas)
{
    RegistrarEstilo(EAcaoDeEstilo::Armadilha);
    if (Lado == EPDSLado::Jogador && bContaNasConquistas)
    {
        UPDSInstanciaDoJogo::MedirPor(this, TEXT("armadilhas"));
        ++Ficha.Armadilhas;
    }
    return EstiloDaArmadilha(Combo, Armadilha);
}

// ── Nota de estilo ───────────────────────────────────────────────────────────────────────

EPDSNotaDeEstilo UPDSComponenteCombate::GetNotaDeEstilo() const
{
    return static_cast<EPDSNotaDeEstilo>(static_cast<uint8>(NotaDoMedidor(Estilo)));
}

FText UPDSComponenteCombate::GetNomeDaNotaDeEstilo() const
{
    return FText::FromString(PDSTextoDaTela(NomeDaNota(NotaDoMedidor(Estilo))));
}

void UPDSComponenteCombate::RegistrarEstilo(EAcaoDeEstilo Acao)
{
    if (Lado != EPDSLado::Jogador)
    {
        return;
    }
    const ENotaDeEstilo Antes = NotaDoMedidor(Estilo);
    RegistrarAcao(Estilo, Acao);
    AvisarSeANotaMudou(Antes);
}

void UPDSComponenteCombate::AvisarSeANotaMudou(ENotaDeEstilo Antes)
{
    if (NotaDoMedidor(Estilo) != Antes)
    {
        AoMudarNota.Broadcast(GetNotaDeEstilo());
        if (Lado == EPDSLado::Jogador)
        {
            // A nota tirada no boneco da sala de treino não vale a conquista do Dragão (a ficha guarda do mesmo jeito).
            if (!NaSalaDeTreino())
            {
                UPDSInstanciaDoJogo::AnotarMaximoPor(this, TEXT("notaMaxima"), static_cast<int64>(NotaDoMedidor(Estilo)));
            }
            Ficha.NotaMaxima = FMath::Max(Ficha.NotaMaxima, static_cast<int32>(NotaDoMedidor(Estilo)));
            if (static_cast<int32>(NotaDoMedidor(Estilo)) > static_cast<int32>(Antes))
            {
                UPDSInstanciaDoJogo::AvisarDicaPor(this, TEXT("notaSubiu"));
            }
        }
    }
}

int32 UPDSComponenteCombate::ColherBonusDeEstilo()
{
    return static_cast<int32>(FMath::Min<long long>(PDS::Regras::ColherBonusDeEstilo(Estilo), MAX_int32));
}

int32 UPDSComponenteCombate::PagarBonusDeEstilo()
{
    const int32 Bonus = ColherBonusDeEstilo();
    if (Bonus > 0)
    {
        GanharPontos(Bonus);
        Ficha.BonusDeEstilo += Bonus;
    }
    return Bonus;
}

void UPDSComponenteCombate::AplicarMelhorias(const FBonusDoMonge& Bonus)
{
    if (VidaMaximaBase < 0.f)
    {
        VidaMaximaBase = VidaMaxima;
    }
    const bool bCheio = Vida >= VidaMaxima;
    VidaMaxima = VidaMaximaBase + FMath::Max(0.f, Bonus.VidaExtra);
    Vida = bCheio ? VidaMaxima : FMath::Min(Vida, VidaMaxima);
    ChiExtraPorAcerto = FMath::Max(0, Bonus.ChiExtraPorAcerto);
    FuriaExtra = FMath::Max(0.f, Bonus.FuriaExtra);
    MultiplicadorDeDano = FMath::Max(0.1f, Bonus.MultiplicadorDeDano);
}

void UPDSComponenteCombate::SomarAcerto(float DanoAplicado, bool bEncheChi)
{
    const int32 ChiAntes = Combo.Chi;
    const int32 ComboAntes = Combo.Contagem;
    RegistrarAcerto(Combo, DanoAplicado, bEncheChi);
    const int32 ChiExtra = ChiExtraPorAcerto + AjudaDoAprendiz(bAprendiz).ChiExtraPorAcerto;
    if (bEncheChi && ChiExtra > 0 && Combo.Chi > ChiAntes)
    {
        Combo.Chi = FMath::Min(ChiMaximo, Combo.Chi + ChiExtra);
    }
    if (Lado == EPDSLado::Jogador)
    {
        Ficha.MaiorCombo = FMath::Max(Ficha.MaiorCombo, Combo.Contagem);
        if (PassouMarcoDoCombo(ComboAntes, Combo.Contagem))
        {
            if (UPDSSubsistemaLuta* Luta = GetWorld() ? GetWorld()->GetSubsystem<UPDSSubsistemaLuta>() : nullptr)
            {
                // Montado no núcleo: já vem no idioma do jogo (não passa por PDSTextoDaTela).
                const std::string Texto = TextoDoCombo(Combo.Contagem);
                Luta->Anunciar(EPDSAnuncio::Combo, FText::FromString(UTF8_TO_TCHAR(Texto.c_str())), GetOwner());
            }
        }
        if (UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this))
        {
            // O combo no boneco da sala de treino não vale o recorde nem a conquista (o boneco não revida).
            if (!NaSalaDeTreino())
            {
                Instancia->AnotarCombo(Combo.Contagem);
            }
            if (Combo.Contagem == 5) { UPDSInstanciaDoJogo::AvisarDicaPor(this, TEXT("comboDe5")); }
            if (ChiAntes < ChiMaximo && Combo.Chi >= ChiMaximo) { UPDSInstanciaDoJogo::AvisarDicaPor(this, TEXT("chiCheio")); }
        }
    }
}
