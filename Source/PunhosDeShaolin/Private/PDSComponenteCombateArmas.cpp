// PUNHOS DE SHAOLIN — armas do cenário no componente de combate. Ver PDSComponenteCombate.h e Nucleo/PDSArmas.h.
//
// As regras (usos, dano, alcance, o que quebra ao arremessar) são do núcleo. Aqui a arma vai para a mão, sai
// voando como projétil e volta para o chão quando alguém cai.
#include "PDSComponenteCombate.h"

#include "PunhosDeShaolin.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "PDSArmaNoChao.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSProjetil.h"

using namespace PDS::Regras;

namespace
{
// A arma voa mais devagar que o Sopro do Dragão e cai antes (cm/s, cm, s).
constexpr float VelocidadeDaArmaArremessada = 1500.f;
constexpr float AlcanceDaArmaArremessada = 1400.f;
constexpr float VidaDaArmaArremessada = 1.2f;
}

FName UPDSComponenteCombate::GetArma() const
{
    return TemArma() ? FName(UTF8_TO_TCHAR(ArmaNaMao.Id.c_str())) : NAME_None;
}

bool UPDSComponenteCombate::BateComArma() const
{
    // O especial (custa chi) e os golpes de projétil são do monge, não da arma.
    // O pisão é do pé, mesmo com arma na mão.
    return TemArma() && GolpeAtual.Chi <= 0 && GolpeAtual.Tipo != ETipoGolpe::Projetil && GolpeAtual.Id != IdDoPisao;
}

void UPDSComponenteCombate::PegarArma(const FArma& Arma, int32 Usos, TSubclassOf<APDSArmaNoChao> Classe)
{
    if (TemArma())
    {
        SoltarArma();
    }
    ArmaSegurada = Arma;
    ArmaNaMao = PDS::Regras::PegarArma(Arma);
    if (Usos > 0 && Usos < ArmaNaMao.Usos)
    {
        ArmaNaMao.Usos = Usos;
    }
    ClasseDaArma = Classe;
    AoMudarArma.Broadcast(GetArma(), ArmaNaMao.Usos);
}

void UPDSComponenteCombate::ArremessarArmaDaMao()
{
    ACharacter* Atirador = GetPersonagem();
    UWorld* Mundo = GetWorld();
    if (!Atirador || !Mundo || !TemArma())
    {
        return;
    }
    const FName Id = GetArma();
    const int32 UsosQueSobram = ArmaNaMao.Usos;
    const FAcertoEntrada Acerto = AcertoDoArremesso(ArmaSegurada);
    const bool bQuebra = ArremessarArma(ArmaNaMao, ArmaSegurada);

    // O Blueprint do projétil da arma vem do mesmo mapa dos poderes, pelo id da arma (bastaoDeTreino → BP_...).
    TSubclassOf<APDSProjetil> Classe = APDSProjetil::StaticClass();
    if (const TSubclassOf<APDSProjetil>* Escolhida = Projeteis.Find(Id))
    {
        if (*Escolhida)
        {
            Classe = *Escolhida;
        }
    }
    const FVector Frente = Atirador->GetActorForwardVector().GetSafeNormal2D();
    const FVector Saida = Atirador->GetActorTransform().TransformPosition(SaidaDoProjetil);
    FActorSpawnParameters Parametros;
    Parametros.Owner = Atirador;
    Parametros.Instigator = Atirador;
    Parametros.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    if (APDSProjetil* Projetil = Mundo->SpawnActor<APDSProjetil>(Classe, Saida, Frente.Rotation(), Parametros))
    {
        FProjetil Dados;
        Dados.Dano = Acerto.Dano * MultiplicadorDeDano;
        Dados.Recuo = Acerto.Recuo;
        Dados.Derruba = Acerto.Derruba;
        Dados.Natureza = Acerto.Natureza;
        Dados.Lado = Lado == EPDSLado::Jogador ? ELado::Jogador : ELado::Inimigo;
        Dados.Velocidade = VelocidadeDaArmaArremessada;
        Dados.AlcanceMaximo = AlcanceDaArmaArremessada;
        Dados.Vida = VidaDaArmaArremessada;
        // Arma que não quebra cai onde parar, com os usos que tinha. Antes do Iniciar: com alguém colado, ele já
        // acerta e explode lá dentro.
        if (!bQuebra && ClasseDaArma)
        {
            Projetil->DeixarArma(ClasseDaArma, Id, UsosQueSobram);
        }
        Projetil->Iniciar(Dados, this, Frente);
    }
    else
    {
        UE_LOG(LogPunhos, Error, TEXT("%s: a arma '%s' arremessada não nasceu."), *GetNameSafe(Atirador), *Id.ToString());
    }
    // A que se espatifa conta como quebrada, mas os cacos saem no impacto do projétil, não na mão.
    if (bQuebra)
    {
        UPDSInstanciaDoJogo::MedirPor(this, TEXT("armasQuebradas"));
    }
    ClasseDaArma = nullptr;
    AoArremessarArma.Broadcast(Id);
    AoMudarArma.Broadcast(NAME_None, 0);
}

void UPDSComponenteCombate::SoltarArma()
{
    if (!TemArma())
    {
        return;
    }
    const FName Id = GetArma();
    const int32 Usos = ArmaNaMao.Usos;
    ArmaNaMao = FArmaNaMao();
    UWorld* Mundo = GetWorld();
    const AActor* Dono = GetOwner();
    if (ClasseDaArma && Mundo && Dono)
    {
        const FVector Lugar = Dono->GetActorLocation() + Dono->GetActorForwardVector().GetSafeNormal2D() * 60.f;
        if (APDSArmaNoChao* NoChao = Mundo->SpawnActorDeferred<APDSArmaNoChao>(ClasseDaArma, FTransform(Lugar), nullptr, nullptr,
            ESpawnActorCollisionHandlingMethod::AlwaysSpawn))
        {
            NoChao->IdDaArma = Id;
            NoChao->Usos = Usos;
            NoChao->bCaida = true;
            NoChao->FinishSpawning(FTransform(Lugar));
        }
    }
    ClasseDaArma = nullptr;
    AoMudarArma.Broadcast(NAME_None, 0);
}

void UPDSComponenteCombate::QuebrarArma()
{
    const FName Id(UTF8_TO_TCHAR(ArmaSegurada.Id.c_str()));
    ArmaNaMao = FArmaNaMao();
    ClasseDaArma = nullptr;
    UPDSInstanciaDoJogo::MedirPor(this, TEXT("armasQuebradas"));
    AoQuebrarArma.Broadcast(Id);
    AoMudarArma.Broadcast(NAME_None, 0);
}
