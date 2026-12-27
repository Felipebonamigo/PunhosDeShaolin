// PUNHOS DE SHAOLIN — a tela da luta. Ver PDSTelaDaLuta.h.
#include "PDSTelaDaLuta.h"

#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "PDSDiretorDaFase.h"
#include "PDSPainelDoJogador.h"
#include "PDSSubsistemaLuta.h"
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
constexpr float DuracaoDaFinalizacao = 1.8f;    // 1,5 s inteiro na tela, mais a saída
constexpr float EntradaDaFinalizacao = 0.14f;
constexpr float SaidaDaFinalizacao = 0.3f;
constexpr float CarimboDaFinalizacao = 1.4f;    // chega deste tamanho e assenta no normal
constexpr float DuracaoDoEstilo = 1.5f;
constexpr float SaidaDoEstilo = 0.4f;
constexpr float SubidaDoEstilo = 90.f;          // quanto sobe na tela, na medida da interface
constexpr float AcimaDaCabeca = 125.f;          // cm acima do meio do corpo de quem jogou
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
    if (Finalizacao)
    {
        Finalizacao->SetVisibility(ESlateVisibility::Collapsed);
    }
    if (CaixaDaFala)
    {
        CaixaDaFala->SetVisibility(ESlateVisibility::Collapsed);
    }
    for (UTextBlock* Texto : { Estilo1.Get(), Estilo2.Get(), Estilo3.Get(), Estilo4.Get() })
    {
        if (Texto)
        {
            Texto->SetVisibility(ESlateVisibility::Collapsed);
        }
    }
    if (UWorld* Mundo = GetWorld())
    {
        if (UPDSSubsistemaLuta* Luta = Mundo->GetSubsystem<UPDSSubsistemaLuta>())
        {
            Luta->AoAnunciar.AddUniqueDynamic(this, &UPDSTelaDaLuta::QuandoAnunciar);
        }
        if (APDSDiretorDaFase* It = APDSDiretorDaFase::Acordado(Mundo))
        {
            Diretor = It;
            It->AoOndaComecar.AddUniqueDynamic(this, &UPDSTelaDaLuta::QuandoOndaComecar);
            It->AoOndaVencida.AddUniqueDynamic(this, &UPDSTelaDaLuta::QuandoOndaVencida);
            It->AoCaminhoLivre.AddUniqueDynamic(this, &UPDSTelaDaLuta::QuandoCaminhoLivre);
            It->AoFaseConcluida.AddUniqueDynamic(this, &UPDSTelaDaLuta::QuandoFaseConcluida);
            It->AoFimDeJogo.AddUniqueDynamic(this, &UPDSTelaDaLuta::QuandoFimDeJogo);
            if (CaixaDaFala && TextoDaFala)
            {
                It->AoFala.AddUniqueDynamic(this, &UPDSTelaDaLuta::QuandoFala);
            }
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
        Dono->AoFala.RemoveDynamic(this, &UPDSTelaDaLuta::QuandoFala);
    }
    if (UPDSSubsistemaLuta* Luta = GetWorld() ? GetWorld()->GetSubsystem<UPDSSubsistemaLuta>() : nullptr)
    {
        Luta->AoAnunciar.RemoveDynamic(this, &UPDSTelaDaLuta::QuandoAnunciar);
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
    // No caminho vivo, a luta se vê chegar: contar ondas é dizer que é uma arena.
    if (Total > 0 && !(Diretor.IsValid() && Diretor->EhFaseViva()))
    {
        FString Texto = PDSTextoDaTela(PDS_TX(TEXT("ONDA {n}/{total}")));
        Texto.ReplaceInline(TEXT("{n}"), *FString::FromInt(Onda));
        Texto.ReplaceInline(TEXT("{total}"), *FString::FromInt(Total));
        Avisar(Texto, AvisoDaOnda);
    }
}

void UPDSTelaDaLuta::QuandoFala(FName Quem, FText Texto, float Duracao)
{
    if (QuemEstaFalando && Diretor.IsValid())
    {
        QuemEstaFalando->SetText(Diretor->GetNomeDeQuemFala(Quem));
    }
    TextoDaFala->SetText(Texto);
    // No relógio do mundo, como a fala: a pausa a segura na tela.
    FalaAte = GetWorld()->GetTimeSeconds() + Duracao;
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

void UPDSTelaDaLuta::QuandoAnunciar(FText Texto, EPDSAnuncio Tipo, AActor* Sobre, FVector /*Onde*/)
{
    // Os outros anúncios saltam em cima de quem os causou (PC-53); desta tela são só estes dois.
    if (Tipo == EPDSAnuncio::Estilo && Sobre)
    {
        // Quem já tem um no ar troca o dele; senão, o lugar do mais antigo.
        UTextBlock* const Textos[] = { Estilo1.Get(), Estilo2.Get(), Estilo3.Get(), Estilo4.Get() };
        int32 Lugar = 0;
        for (int32 I = 0; I < UE_ARRAY_COUNT(EstilosNoAr); ++I)
        {
            if (EstilosNoAr[I].Quem == Sobre)
            {
                Lugar = I;
                break;
            }
            if (EstilosNoAr[I].Desde < EstilosNoAr[Lugar].Desde)
            {
                Lugar = I;
            }
        }
        if (Textos[Lugar])
        {
            Textos[Lugar]->SetText(Texto);
            EstilosNoAr[Lugar].Quem = Sobre;
            EstilosNoAr[Lugar].Desde = Agora();
        }
        return;
    }
    if (Tipo == EPDSAnuncio::Finalizacao && Finalizacao && NomeDaFinalizacao)
    {
        NomeDaFinalizacao->SetText(FText::FromString(Texto.ToUpper().ToString()));
        FinalizacaoEntrouEm = Agora();
    }
}

void UPDSTelaDaLuta::SubirEstilos(double Hora)
{
    UTextBlock* const Textos[] = { Estilo1.Get(), Estilo2.Get(), Estilo3.Get(), Estilo4.Get() };
    for (int32 I = 0; I < UE_ARRAY_COUNT(EstilosNoAr); ++I)
    {
        UTextBlock* Texto = Textos[I];
        if (!Texto)
        {
            continue;
        }
        const AActor* Quem = EstilosNoAr[I].Quem.Get();
        const float Ha = static_cast<float>(Hora - EstilosNoAr[I].Desde);
        FVector2D NaTela;
        UCanvasPanelSlot* Encaixe = Cast<UCanvasPanelSlot>(Texto->Slot);
        const bool bNoAr = Quem && Encaixe && Ha < DuracaoDoEstilo
            && UWidgetLayoutLibrary::ProjectWorldLocationToWidgetPosition(GetOwningPlayer(),
                Quem->GetActorLocation() + FVector(0.f, 0.f, AcimaDaCabeca), NaTela, false);
        Texto->SetVisibility(bNoAr ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
        if (!bNoAr)
        {
            continue;
        }
        const float Entrou = FMath::Clamp(Ha / EntradaDaFinalizacao, 0.f, 1.f);
        Encaixe->SetPosition(NaTela - FVector2D(0.f, SubidaDoEstilo * FMath::InterpEaseOut(0.f, 1.f, Ha / DuracaoDoEstilo, 2.f)));
        Texto->SetRenderOpacity(FMath::Min(Entrou, FMath::Clamp((DuracaoDoEstilo - Ha) / SaidaDoEstilo, 0.f, 1.f)));
        const float Tamanho = FMath::InterpEaseOut(CarimboDaFinalizacao, 1.f, Entrou, 3.f);
        Texto->SetRenderScale(FVector2D(Tamanho, Tamanho));
    }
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

    if (Finalizacao)
    {
        const float Ha = static_cast<float>(Hora - FinalizacaoEntrouEm);
        const float Entrou = FMath::Clamp(Ha / EntradaDaFinalizacao, 0.f, 1.f);
        const float Nela = FMath::Min(Entrou, FMath::Clamp((DuracaoDaFinalizacao - Ha) / SaidaDaFinalizacao, 0.f, 1.f));
        Finalizacao->SetVisibility(Nela > 0.f ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
        Finalizacao->SetRenderOpacity(Nela);
        const float Tamanho = FMath::InterpEaseOut(CarimboDaFinalizacao, 1.f, Entrou, 3.f);
        Finalizacao->SetRenderScale(FVector2D(Tamanho, Tamanho));
    }

    SubirEstilos(Hora);

    if (CaixaDaFala)
    {
        const float Falta = Mundo ? static_cast<float>(FalaAte - Mundo->GetTimeSeconds()) : 0.f;
        // No quadro em que a caixa aparece, as linhas ainda não têm lugar (ele se calcula antes deste Tick), e o nome sairia por cima da
        // fala: ela só acende no seguinte.
        const bool bJaTemLugar = CaixaDaFala->GetVisibility() != ESlateVisibility::Collapsed;
        CaixaDaFala->SetVisibility(Falta > 0.f ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
        CaixaDaFala->SetRenderOpacity(bJaTemLugar ? FMath::Clamp(Falta / SaidaDoAviso, 0.f, 1.f) : 0.f);
    }

    const APDSDiretorDaFase* DaFase = Diretor.Get();
    const bool bMostraSiga = bSeguir && !(DaFase && DaFase->PassagemFechada());
    Siga->SetVisibility(bMostraSiga ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
    if (bMostraSiga)
    {
        const float Onda = 0.5f + 0.5f * FMath::Sin(static_cast<float>(FMath::Fmod(Hora, static_cast<double>(PulsoDoSiga))) * UE_TWO_PI / PulsoDoSiga);
        Siga->SetRenderOpacity(0.5f + 0.5f * Onda);
        Siga->SetRenderTranslation(FVector2D(14.f * Onda, 0.f));
    }
}
