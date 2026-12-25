// PUNHOS DE SHAOLIN — a tela de fim de jogo. Ver PDSFimDeJogo.h.
#include "PDSFimDeJogo.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "PDSDiretorDaFase.h"
#include "PDSTabelas.h"
#include "PDSTextosDaTela.h"

namespace
{
constexpr float DuraAEntrada = 0.5f;    // s

// O botão da Unreal não mostra quem está com o foco: o outro escurece.
void Realcar(UButton* Botao)
{
    if (Botao)
    {
        Botao->SetBackgroundColor(Botao->HasKeyboardFocus() || Botao->IsHovered() ? FLinearColor::White : FLinearColor(0.35f, 0.35f, 0.35f));
    }
}
} // namespace

void UPDSFimDeJogo::NativeConstruct()
{
    Super::NativeConstruct();
    Tudo->SetVisibility(ESlateVisibility::Collapsed);
    Titulo->SetText(FText::FromString(PDSTextoDaTela(PDS_TX(TEXT("FIM DE JOGO")))));
    TextoDoTentar->SetText(FText::FromString(PDSTextoDaTela(PDS_TX(TEXT("Tentar de novo")))));
    Tentar->OnClicked.AddUniqueDynamic(this, &UPDSFimDeJogo::TentarDeNovo);
    if (Menu)
    {
        Menu->OnClicked.AddUniqueDynamic(this, &UPDSFimDeJogo::VoltarAoMenu);
    }
    if (TextoDoMenu)
    {
        TextoDoMenu->SetText(FText::FromString(PDSTextoDaTela(PDS_TX(TEXT("Voltar ao menu")))));
    }
    if (UWorld* Mundo = GetWorld())
    {
        for (TActorIterator<APDSDiretorDaFase> It(Mundo); It; ++It)
        {
            Diretor = *It;
            It->AoFimDeJogo.AddUniqueDynamic(this, &UPDSFimDeJogo::QuandoFimDeJogo);
            break;
        }
    }
}

void UPDSFimDeJogo::NativeDestruct()
{
    Tentar->OnClicked.RemoveDynamic(this, &UPDSFimDeJogo::TentarDeNovo);
    if (Menu)
    {
        Menu->OnClicked.RemoveDynamic(this, &UPDSFimDeJogo::VoltarAoMenu);
    }
    if (APDSDiretorDaFase* Dono = Diretor.Get())
    {
        Dono->AoFimDeJogo.RemoveDynamic(this, &UPDSFimDeJogo::QuandoFimDeJogo);
    }
    Super::NativeDestruct();
}

void UPDSFimDeJogo::QuandoFimDeJogo()
{
    AcabouEm = GetWorld()->GetRealTimeSeconds();
}

void UPDSFimDeJogo::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    if (AcabouEm < 0.0)
    {
        return;
    }
    // Tempo real: a queda do último monge pode vir em câmera lenta.
    const float Aberta = static_cast<float>(GetWorld()->GetRealTimeSeconds() - AcabouEm) - SegundosAteAbrir;
    if (Aberta >= 0.f && !bAberta)
    {
        Abrir();
    }
    Tudo->SetRenderOpacity(FMath::Clamp(Aberta / DuraAEntrada, 0.f, 1.f));
    Realcar(Tentar);
    Realcar(Menu);
}

void UPDSFimDeJogo::Abrir()
{
    bAberta = true;
    Tudo->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
    if (APlayerController* Controle = GetOwningPlayer())
    {
        // Com o foco no botão, o A do controle e o Enter apertam; o mouse também.
        FInputModeGameAndUI Modo;
        Modo.SetWidgetToFocus(Tentar->TakeWidget());
        Modo.SetHideCursorDuringCapture(false);
        Controle->SetInputMode(Modo);
        Controle->SetShowMouseCursor(true);
    }
}

void UPDSFimDeJogo::DevolverOsControles()
{
    if (APlayerController* Controle = GetOwningPlayer())
    {
        Controle->SetInputMode(FInputModeGameOnly());
        Controle->SetShowMouseCursor(false);
    }
}

void UPDSFimDeJogo::TentarDeNovo()
{
    DevolverOsControles();
    if (APDSDiretorDaFase* Dono = Diretor.Get())
    {
        Dono->RecomecarFase();
    }
}

void UPDSFimDeJogo::VoltarAoMenu()
{
    DevolverOsControles();
    if (APDSDiretorDaFase* Dono = Diretor.Get())
    {
        Dono->IrParaMenu();
    }
}
