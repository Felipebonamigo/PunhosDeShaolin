// PUNHOS DE SHAOLIN — o palco do menu. Ver PDSPalcoDoMenu.h.
#include "PDSPalcoDoMenu.h"

#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Camera/CameraComponent.h"
#include "Components/LightComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/Light.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "PDSInstanciaDoJogo.h"

namespace
{
constexpr float RapidezDaLuz = 4.f;     // por segundo: a luz acompanha o monge trocado sem piscar
constexpr float LuzNoMenu = 0.55f;
} // namespace

APDSPalcoDoMenu::APDSPalcoDoMenu()
{
    PrimaryActorTick.bCanEverTick = true;
    // Tela larga mostra mais pátio, em vez de tarjas pretas.
    GetCameraComponent()->SetConstraintAspectRatio(false);
    GetCameraComponent()->SetFieldOfView(55.f);
    // O foco segue os monges: o pátio atrás deles fica macio.
    FPostProcessSettings& Lente = GetCameraComponent()->PostProcessSettings;
    Lente.bOverride_DepthOfFieldFocalDistance = true;
    Lente.bOverride_DepthOfFieldFstop = true;
    Lente.DepthOfFieldFstop = 2.f;
}

void APDSPalcoDoMenu::BeginPlay()
{
    Super::BeginPlay();
    for (const TPair<FName, TObjectPtr<ALight>>& Par : Luzes)
    {
        if (Par.Value)
        {
            IntensidadeCheia.Add(Par.Key, Par.Value->GetLightComponent()->Intensity);
        }
    }
    for (const TPair<FName, TObjectPtr<UAnimMontage>>& Par : Esperas)
    {
        Gesto(Par.Key, false);
    }
    Enquadrar();
}

void APDSPalcoDoMenu::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    const UPDSInstanciaDoJogo* Jogo = GetGameInstance<UPDSInstanciaDoJogo>();
    const bool bEscolha = Jogo && Jogo->EscolhaAberta();
    Relogio += DeltaSeconds;
    Perto = FMath::FInterpConstantTo(Perto, bEscolha ? 1.f : 0.f, DeltaSeconds, 1.f / SegundosAteChegar);
    Enquadrar();

    for (const TPair<FName, TObjectPtr<ALight>>& Par : Luzes)
    {
        const float* Cheia = IntensidadeCheia.Find(Par.Key);
        if (!Par.Value || !Cheia)
        {
            continue;
        }
        float Quanto = LuzNoMenu;
        if (bEscolha)
        {
            Quanto = LuzDoOutro;
            for (int32 Jogador = 0; Jogador < PDS::Regras::MaximoDeJogadores; ++Jogador)
            {
                if (Jogo->JogadorEntrou(Jogador) && Jogo->GetMonge(Jogador) == Par.Key)
                {
                    Quanto = 1.f;
                }
            }
        }
        ULightComponent* Luz = Par.Value->GetLightComponent();
        Luz->SetIntensity(FMath::FInterpTo(Luz->Intensity, *Cheia * Quanto, DeltaSeconds, RapidezDaLuz));
    }
    for (const TPair<FName, TObjectPtr<ACharacter>>& Par : Monges)
    {
        bool bConfirmado = false;
        for (int32 Jogador = 0; bEscolha && Jogador < PDS::Regras::MaximoDeJogadores; ++Jogador)
        {
            bConfirmado |= Jogo->JogadorConfirmou(Jogador) && Jogo->GetMonge(Jogador) == Par.Key;
        }
        if (bConfirmado != Saudando.Contains(Par.Key))
        {
            Gesto(Par.Key, bConfirmado);
        }
    }
}

void APDSPalcoDoMenu::Gesto(FName Monge, bool bSaudar)
{
    if (bSaudar)
    {
        Saudando.Add(Monge);
    }
    else
    {
        Saudando.Remove(Monge);
    }
    const TObjectPtr<ACharacter>* Quem = Monges.Find(Monge);
    const TObjectPtr<UAnimMontage>* Qual = (bSaudar ? Saudacoes : Esperas).Find(Monge);
    UAnimInstance* Anim = Quem && *Quem ? (*Quem)->GetMesh()->GetAnimInstance() : nullptr;
    if (!Anim || !Qual || !*Qual)
    {
        return;
    }
    Anim->Montage_Play(*Qual);
    if (!bSaudar)
    {
        const FName Inteira = (*Qual)->GetSectionName(0);
        Anim->Montage_SetNextSection(Inteira, Inteira, *Qual);
    }
}

void APDSPalcoDoMenu::Enquadrar()
{
    const float Quanto = FMath::SmoothStep(0.f, 1.f, Perto);
    const float Volta = 2.f * PI * Relogio / VoltaDoPasseio;
    // De lado numa volta, para a frente e para cima em meia: o caminho não se repete na mesma reta.
    const FVector Desvio = Passeio * FVector(FMath::Sin(Volta), FMath::Sin(2.f * Volta), FMath::Sin(2.f * Volta + 1.f));
    const FVector Olha = Alvo + DeLado * (1.f - Quanto);
    const FVector Lugar = Olha + FMath::Lerp(DeLonge, DePerto, Quanto) + Desvio * FMath::Lerp(1.f, 1.f / 3.f, Quanto);
    SetActorLocationAndRotation(Lugar, (Olha - Lugar).Rotation());
    GetCameraComponent()->PostProcessSettings.DepthOfFieldFocalDistance = static_cast<float>(FVector::Dist(Lugar, Alvo));
}
