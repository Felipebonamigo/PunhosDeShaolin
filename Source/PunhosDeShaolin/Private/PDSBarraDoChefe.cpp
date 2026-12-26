// PUNHOS DE SHAOLIN — a barra de vida do chefe. Ver PDSBarraDoChefe.h.
#include "PDSBarraDoChefe.h"

#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"
#include "PDSComponenteCombate.h"
#include "PDSInimigo.h"
#include "PDSSubsistemaLuta.h"
#include "PDSTabelas.h"
#include "PDSTextosDaTela.h"

namespace
{
// Segundos.
constexpr float DuraAEntrada = 0.3f;
constexpr float DuraASaida = 0.6f;
constexpr double EsperaDaSaida = 1.0;       // o último golpe ainda se lê na barra vazia
constexpr float ChegadaDoNome = 0.15f;
constexpr float SumidaDoNome = 0.5f;

void Mostrar(UWidget* Peca, float Opacidade)
{
    Peca->SetRenderOpacity(Opacidade);
    Peca->SetVisibility(Opacidade > 0.f ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
}
} // namespace

double UPDSBarraDoChefe::Agora() const
{
    const UWorld* Mundo = GetWorld();
    return Mundo ? Mundo->GetRealTimeSeconds() : 0.0;
}

void UPDSBarraDoChefe::NativeConstruct()
{
    Super::NativeConstruct();
    UltimoQuadroEm = Agora();
    Mostrar(Faixa, 0.f);
    Mostrar(NomeGrande, 0.f);
    if (Aviso)
    {
        Aviso->SetText(FText::FromString(PDSTextoDaTela(PDS_TX(TEXT("PROTEGIDO")))));
        Mostrar(Aviso, 0.f);
    }
    if (UPDSSubsistemaLuta* Luta = GetWorld() ? GetWorld()->GetSubsystem<UPDSSubsistemaLuta>() : nullptr)
    {
        Luta->AoChefeAparecer.AddUniqueDynamic(this, &UPDSBarraDoChefe::QuandoChefeAparecer);
        Luta->AoChefeCair.AddUniqueDynamic(this, &UPDSBarraDoChefe::QuandoChefeCair);
        // O chefe posto no mapa pode nascer antes da interface: o aviso já passou.
        QuandoChefeAparecer(Luta->GetChefe());
    }
}

void UPDSBarraDoChefe::NativeDestruct()
{
    if (UPDSSubsistemaLuta* Luta = GetWorld() ? GetWorld()->GetSubsystem<UPDSSubsistemaLuta>() : nullptr)
    {
        Luta->AoChefeAparecer.RemoveDynamic(this, &UPDSBarraDoChefe::QuandoChefeAparecer);
        Luta->AoChefeCair.RemoveDynamic(this, &UPDSBarraDoChefe::QuandoChefeCair);
    }
    Super::NativeDestruct();
}

void UPDSBarraDoChefe::QuandoChefeAparecer(APDSInimigo* Novo)
{
    if (!Novo)
    {
        return;
    }
    Chefe = Novo;
    bNaLuta = true;
    EntrouEm = Agora();
    Barra.Encher();
    Nome->SetText(Novo->GetNomeNaTela());
    NomeGrande->SetText(Novo->GetNomeNaTela().ToUpper());
}

void UPDSBarraDoChefe::QuandoChefeCair(APDSInimigo* Quem)
{
    if (Quem == Chefe.Get())
    {
        bNaLuta = false;
        CaiuEm = Agora();
    }
}

void UPDSBarraDoChefe::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    const double Hora = Agora();
    const float Passou = static_cast<float>(FMath::Max(0.0, Hora - UltimoQuadroEm));
    UltimoQuadroEm = Hora;

    // Quem foge ou se rende sai da luta com 1 de vida: vencido, a barra fica vazia.
    const APDSInimigo* Atual = Chefe.Get();
    const float Fracao = bNaLuta && Atual && Atual->Combate
        ? FMath::Clamp(Atual->Combate->GetVida() / FMath::Max(1.f, Atual->Combate->VidaMaxima), 0.f, 1.f) : 0.f;
    Barra.Andar(Fracao, Hora, Passou, Vida, Perdida);

    const bool bProtegido = bNaLuta && Atual && Atual->Combate && Atual->Combate->EstaProtegido();
    if (bNaLuta && Atual)
    {
        Vida->SetFillColorAndOpacity(bProtegido ? CorProtegida : Atual->EstaNaFuriaDoChefe() ? CorDaFuria : CorDaVida);
    }
    if (Aviso)
    {
        Mostrar(Aviso, bProtegido ? 1.f : 0.f);
    }

    const bool bFica = bNaLuta || (Chefe.IsValid() && Hora - CaiuEm < EsperaDaSaida);
    Opacidade = FMath::Clamp(Opacidade + (bFica ? Passou / DuraAEntrada : -Passou / DuraASaida), 0.f, 1.f);
    Mostrar(Faixa, Opacidade);

    const float NoNome = static_cast<float>(Hora - EntrouEm);
    Mostrar(NomeGrande, bNaLuta
        ? FMath::Clamp(FMath::Min(NoNome / ChegadaDoNome, (SegundosDoNomeGrande - NoNome) / SumidaDoNome), 0.f, 1.f) : 0.f);
}
