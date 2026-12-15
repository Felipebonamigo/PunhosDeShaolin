// PUNHOS DE SHAOLIN — as finalizações no componente de combate (regras em Nucleo/PDSFinalizacao.h).
//
// Quem finaliza roda o roteiro da finalização escolhida: arranca as partes do alvo na hora certa (pelo
// UPDSComponenteSangue dele, que respeita a opção de sangue), mata o alvo, liga e desliga a câmera lenta e fica livre
// no fim. Sem linha na tabela (lutador sem finalização própria), vale a finalização simples de antes.
#include "PDSComponenteCombate.h"

#include "Animation/AnimMontage.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/Actor.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "PDSComponenteSangue.h"
#include "PDSInimigo.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSSubsistemaLuta.h"
#include "PunhosDeShaolin.h"

using namespace PDS::Regras;

bool UPDSComponenteCombate::RecarregarFinalizacoes()
{
    Finalizacoes.clear();
    const FString Caminho = FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Finalizacoes.csv"));
    FString Texto;
    if (!FFileHelper::LoadFileToString(Texto, *Caminho))
    {
        UE_LOG(LogPunhos, Error, TEXT("Não consegui ler %s: as finalizações ficam a simples."), *Caminho);
        return false;
    }
    std::vector<std::string> Erros;
    const std::vector<FFinalizacao> Lidas = LerFinalizacoes(std::string(TCHAR_TO_UTF8(*Texto)), Erros);
    for (const std::string& Erro : Erros)
    {
        UE_LOG(LogPunhos, Error, TEXT("Finalizacoes.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }
    // Guarda todas: o lutador pode ser trocado depois do BeginPlay (escolha de monge); a escolha filtra por ele.
    Finalizacoes = Lidas;
    return Erros.empty();
}

EComandoDeFinalizacao UPDSComponenteCombate::ComandoContra(const UPDSComponenteCombate* Alvo, bool bEspecial) const
{
    const AActor* Dono = GetOwner();
    const AActor* AlvoAtor = Alvo ? Alvo->GetOwner() : nullptr;
    float Cosseno = 0.f;
    const float Forca = FMath::Min(1.f, Mira.Size2D());
    if (Dono && AlvoAtor && Forca > 0.f)
    {
        const FVector ParaOAlvo = (AlvoAtor->GetActorLocation() - Dono->GetActorLocation()).GetSafeNormal2D();
        Cosseno = FVector::DotProduct(Mira.GetSafeNormal2D(), ParaOAlvo);
    }
    return ComandoPelaMira(Cosseno, Forca, bEspecial);
}

bool UPDSComponenteCombate::TentarFinalizacaoDeChi()
{
    UPDSComponenteCombate* Alvo = AcharQuemAgarrar();
    if (!Alvo || Alvo->GetEstado() != EPDSEstado::Tonto)
    {
        return false;
    }
    const int ChiAgora = bChiInfinito ? ChiMaximo : Combo.Chi;
    if (!EscolherFinalizacao(Finalizacoes, TCHAR_TO_UTF8(*Lutador.ToString()), EComandoDeFinalizacao::Especial, ChiAgora, Alvo->bChefe))
    {
        return false;
    }
    Finalizar(Alvo, EComandoDeFinalizacao::Especial);
    return true;
}

void UPDSComponenteCombate::Finalizar(UPDSComponenteCombate* Alvo, EComandoDeFinalizacao Comando)
{
    AActor* Dono = GetOwner();
    if (!Alvo || !Dono)
    {
        return;
    }
    // A Grão-Presa tem a cena dela (Data/GolpesFinais.csv): entra no lugar da finalização do monge.
    if (Alvo->bChefe)
    {
        APDSInimigo* ChefeTonto = Cast<APDSInimigo>(Alvo->GetOwner());
        if (ChefeTonto && ChefeTonto->FinalizarComCena(Dono))
        {
            return;
        }
    }
    const int ChiAgora = bChiInfinito ? ChiMaximo : Combo.Chi;
    const FFinalizacao* Escolhida = EscolherFinalizacao(Finalizacoes, TCHAR_TO_UTF8(*Lutador.ToString()), Comando, ChiAgora, Alvo->bChefe);
    if (!Escolhida && Comando == EComandoDeFinalizacao::Especial)
    {
        return;
    }

    InterromperGolpe();
    Encarar(Alvo->GetOwner());
    MudarEstado(EPDSEstado::Finalizando);
    RegistrarEstilo(EAcaoDeEstilo::Finalizacao);
    if (UCharacterMovementComponent* Movimento = GetMovimento())
    {
        Movimento->StopMovementImmediately();
    }
    // As duas montagens são um par: o alvo fica a 1 m, de frente.
    if (AActor* AlvoAtor = Alvo->GetOwner())
    {
        FVector Lugar = Dono->GetActorLocation() + Dono->GetActorForwardVector().GetSafeNormal2D() * 100.f;
        Lugar.Z = AlvoAtor->GetActorLocation().Z;
        AlvoAtor->SetActorLocation(Lugar, false, nullptr, ETeleportType::TeleportPhysics);
    }

    UAnimMontage* Minha = MontagemFinalizar;
    UAnimMontage* DoAlvo = nullptr;
    if (Escolhida)
    {
        if (const TObjectPtr<UAnimMontage>* Achada = MontagensDasFinalizacoes.Find(FName(UTF8_TO_TCHAR(Escolhida->Id.c_str()))))
        {
            Minha = *Achada ? Achada->Get() : Minha;
        }
        if (const TObjectPtr<UAnimMontage>* Achada = Alvo->MontagensAoSerFinalizado.Find(FName(UTF8_TO_TCHAR(Escolhida->Chave.c_str()))))
        {
            DoAlvo = Achada->Get();
        }
    }
    TocarUmaVez(Minha);
    Alvo->SerFinalizado(this);
    if (DoAlvo)
    {
        Alvo->TocarUmaVez(DoAlvo);
    }

    // O roteiro manda: partes, morte, câmera lenta e fim.
    bComRoteiro = Escolhida != nullptr;
    AlvoDaFinalizacao = Alvo;
    Alvo->bMorteNoRoteiro = bComRoteiro;
    Alvo->NaturezaDaFinalizacao = Escolhida ? Escolhida->Natureza : ENatureza::Corte;
    if (Escolhida)
    {
        Roteiro = ComecarRoteiro(*Escolhida);
    }

    int32 Ganho = 0;
    if (Lado == EPDSLado::Jogador)
    {
        Ganho = Escolhida ? FinalizouCom(Combo, Alvo->Pontos, *Escolhida) : Finalizou(Combo, Alvo->Pontos);
    }
    const FName Id = Escolhida ? FName(UTF8_TO_TCHAR(Escolhida->Id.c_str())) : FName(TEXT("simples"));
    const FText Nome = Escolhida ? FText::FromString(UTF8_TO_TCHAR(Escolhida->Nome.c_str())) : FText::GetEmpty();
    AoComecarFinalizacao.Broadcast(Alvo->GetOwner(), Id, Nome);
    if (UPDSSubsistemaLuta* Luta = GetWorld() ? GetWorld()->GetSubsystem<UPDSSubsistemaLuta>() : nullptr)
    {
        Luta->AnunciarFixo(EPDSAnuncio::Finalizacao, Alvo->GetOwner());
        Luta->Clarear(EPDSClarao::Finalizacao);
    }
    AoFinalizar.Broadcast(Alvo->GetOwner(), Ganho);
}

void UPDSComponenteCombate::AvancarFinalizacao(float DeltaTime)
{
    UPDSComponenteCombate* Alvo = AlvoDaFinalizacao.Get();
    for (const FEventoDaFinalizacao& Evento : AvancarRoteiro(Roteiro, DeltaTime))
    {
        switch (Evento.Tipo)
        {
        case EEventoDaFinalizacao::Corte:
            if (Alvo && Alvo->GetOwner() && GetOwner())
            {
                if (UPDSComponenteSangue* Sangue = Alvo->GetOwner()->FindComponentByClass<UPDSComponenteSangue>())
                {
                    const FVector Direcao = (Alvo->GetOwner()->GetActorLocation() - GetOwner()->GetActorLocation()).GetSafeNormal2D();
                    Sangue->ArrancarNoRoteiro(Evento.Parte, Direcao);
                }
            }
            break;
        case EEventoDaFinalizacao::Morte:
            if (Alvo && Alvo->GetEstado() == EPDSEstado::Finalizado)
            {
                Alvo->MorrerNaFinalizacao();
            }
            break;
        case EEventoDaFinalizacao::ComecarLenta:
            LigarCameraLenta(true);
            break;
        case EEventoDaFinalizacao::TerminarLenta:
            LigarCameraLenta(false);
            break;
        case EEventoDaFinalizacao::Fim:
            bComRoteiro = false;
            AlvoDaFinalizacao.Reset();
            LigarCameraLenta(false);
            MudarEstado(EPDSEstado::Livre);
            return;
        }
    }
}

void UPDSComponenteCombate::LigarCameraLenta(bool bLigar)
{
    if (bLigar == bCameraLentaLigada)
    {
        return;
    }
    bCameraLentaLigada = bLigar;
    if (!bLigar && OutroComCameraLenta())
    {
        return;
    }
    // Com a câmera lenta desligada nas opções, o estado anda igual, só o mundo não fica lento.
    const bool bLenta = bLigar && UPDSInstanciaDoJogo::CameraLentaPermitida(this);
    UGameplayStatics::SetGlobalTimeDilation(this, bLenta ? EscalaDaCameraLenta : 1.f);
}

bool UPDSComponenteCombate::OutroComCameraLenta() const
{
    UWorld* Mundo = GetWorld();
    if (!Mundo)
    {
        return false;
    }
    for (TActorIterator<APawn> It(Mundo); It; ++It)
    {
        const UPDSComponenteCombate* Outro = It->FindComponentByClass<UPDSComponenteCombate>();
        if (Outro && Outro != this && Outro->bCameraLentaLigada)
        {
            return true;
        }
    }
    return false;
}

void UPDSComponenteCombate::EndPlay(const EEndPlayReason::Type Motivo)
{
    // Nunca deixar o mundo lento para trás.
    LigarCameraLenta(false);
    if (bLentaDaEsquiva)
    {
        bLentaDaEsquiva = false;
        UGameplayStatics::SetGlobalTimeDilation(this, 1.f);
    }
    Super::EndPlay(Motivo);
}
