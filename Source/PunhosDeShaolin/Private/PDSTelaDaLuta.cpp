// PUNHOS DE SHAOLIN — a tela da luta. Ver PDSTelaDaLuta.h.
#include "PDSTelaDaLuta.h"

#include "Components/TextBlock.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "PDSDiretorDaFase.h"
#include "PDSPainelDoJogador.h"
#include "PDSTabelas.h"
#include "PDSTextosDaTela.h"

namespace
{
// Segundos.
constexpr float AvisoDaFase = 2.6f;
constexpr float AvisoDaOnda = 1.8f;
constexpr float AvisoDoCaminho = 2.f;
constexpr float AvisoDoFim = 3.5f;
constexpr float EntradaDoAviso = 0.18f;
constexpr float SaidaDoAviso = 0.45f;
constexpr float PulsoDoSiga = 0.9f;
} // namespace

double UPDSTelaDaLuta::Agora() const
{
    const UWorld* Mundo = GetWorld();
    return Mundo ? Mundo->GetRealTimeSeconds() : 0.0;
}

void UPDSTelaDaLuta::NativeConstruct()
{
    Super::NativeConstruct();
    UltimoQuadroEm = Agora();
    Aviso->SetVisibility(ESlateVisibility::Collapsed);
    Siga->SetVisibility(ESlateVisibility::Collapsed);
    TextoDoSiga->SetText(FText::FromString(PDSTextoDaTela(PDS_TX(TEXT("SIGA")))));
    if (UWorld* Mundo = GetWorld())
    {
        for (TActorIterator<APDSDiretorDaFase> It(Mundo); It; ++It)
        {
            Diretor = *It;
            It->AoOndaComecar.AddUniqueDynamic(this, &UPDSTelaDaLuta::QuandoOndaComecar);
            It->AoOndaVencida.AddUniqueDynamic(this, &UPDSTelaDaLuta::QuandoOndaVencida);
            It->AoCaminhoLivre.AddUniqueDynamic(this, &UPDSTelaDaLuta::QuandoCaminhoLivre);
            It->AoFaseConcluida.AddUniqueDynamic(this, &UPDSTelaDaLuta::QuandoFaseConcluida);
            It->AoFimDeJogo.AddUniqueDynamic(this, &UPDSTelaDaLuta::QuandoFimDeJogo);
            break;
        }
    }
}

void UPDSTelaDaLuta::NativeDestruct()
{
    if (APDSDiretorDaFase* Dono = Diretor.Get())
    {
        Dono->AoOndaComecar.RemoveDynamic(this, &UPDSTelaDaLuta::QuandoOndaComecar);
        Dono->AoOndaVencida.RemoveDynamic(this, &UPDSTelaDaLuta::QuandoOndaVencida);
        Dono->AoCaminhoLivre.RemoveDynamic(this, &UPDSTelaDaLuta::QuandoCaminhoLivre);
        Dono->AoFaseConcluida.RemoveDynamic(this, &UPDSTelaDaLuta::QuandoFaseConcluida);
        Dono->AoFimDeJogo.RemoveDynamic(this, &UPDSTelaDaLuta::QuandoFimDeJogo);
    }
    Super::NativeDestruct();
}

void UPDSTelaDaLuta::Avisar(const FString& Texto, float Segundos)
{
    Aviso->SetText(FText::FromString(Texto));
    AvisoEntrouEm = Agora();
    AvisoSaiEm = AvisoEntrouEm + Segundos;
}

void UPDSTelaDaLuta::QuandoOndaComecar(int32 Onda, int32 Total)
{
    bSeguir = false;
    // Total 0: a Sobrevivência e o Desafio dos Quatro, que têm os avisos deles.
    if (Total > 0)
    {
        FString Texto = PDSTextoDaTela(PDS_TX(TEXT("ONDA {n}/{total}")));
        Texto.ReplaceInline(TEXT("{n}"), *FString::FromInt(Onda));
        Texto.ReplaceInline(TEXT("{total}"), *FString::FromInt(Total));
        Avisar(Texto, AvisoDaOnda);
    }
}

void UPDSTelaDaLuta::QuandoOndaVencida(int32 Onda, int32 Total)
{
    bSeguir = Total > 0;
}

void UPDSTelaDaLuta::QuandoCaminhoLivre()
{
    bSeguir = true;
    Avisar(PDSTextoDaTela(PDS_TX(TEXT("CAMINHO LIVRE"))), AvisoDoCaminho);
}

void UPDSTelaDaLuta::QuandoFaseConcluida()
{
    bSeguir = false;
    Avisar(PDSTextoDaTela(PDS_TX(TEXT("FASE CONCLUÍDA"))), AvisoDoFim);
}

void UPDSTelaDaLuta::QuandoFimDeJogo()
{
    bSeguir = false;
    AvisoSaiEm = Agora();
}

void UPDSTelaDaLuta::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    const double Hora = Agora();
    const float Passou = static_cast<float>(FMath::Max(0.0, Hora - UltimoQuadroEm));
    UltimoQuadroEm = Hora;

    const APDSDiretorDaFase* Dono = Diretor.Get();
    // O diretor lê as tabelas no BeginPlay dele, que pode vir depois do nascimento desta tela.
    if (Dono && !bDisseAFase && !Dono->GetNomeDaFase().IsEmpty())
    {
        bDisseAFase = true;
        Avisar(Dono->GetNomeDaFase().ToUpper().ToString(), AvisoDaFase);
    }
    int32 Jogador = 0;
    for (UPDSPainelDoJogador* Painel : { Painel1.Get(), Painel2.Get(), Painel3.Get(), Painel4.Get() })
    {
        if (Painel)
        {
            Painel->Atualizar(Jogador, Dono, Hora, Passou);
        }
        ++Jogador;
    }

    // Até a pausa ter a tela dela (PC-26), a palavra no alto diz que a luta parou. Ela some quando a luta volta.
    const UWorld* Mundo = GetWorld();
    const bool bParada = Mundo && Mundo->IsPaused();
    if (bParada && !bEstavaParada)
    {
        Avisar(PDSTextoDaTela(PDS_TX(TEXT("PAUSA"))), 0.f);
    }
    bEstavaParada = bParada;
    if (bParada)
    {
        AvisoSaiEm = Hora + SaidaDoAviso;
    }

    const float NoAviso = FMath::Clamp(FMath::Min(static_cast<float>(Hora - AvisoEntrouEm) / EntradaDoAviso,
        static_cast<float>(AvisoSaiEm - Hora) / SaidaDoAviso), 0.f, 1.f);
    Aviso->SetRenderOpacity(NoAviso);
    Aviso->SetVisibility(NoAviso > 0.f ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);

    Siga->SetVisibility(bSeguir ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
    if (bSeguir)
    {
        const float Onda = 0.5f + 0.5f * FMath::Sin(static_cast<float>(FMath::Fmod(Hora, static_cast<double>(PulsoDoSiga))) * UE_TWO_PI / PulsoDoSiga);
        Siga->SetRenderOpacity(0.5f + 0.5f * Onda);
        Siga->SetRenderTranslation(FVector2D(14.f * Onda, 0.f));
    }
}
