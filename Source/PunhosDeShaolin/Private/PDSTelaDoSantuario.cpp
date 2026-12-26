// PUNHOS DE SHAOLIN — o santuário entre as fases. Ver PDSTelaDoSantuario.h.
#include "PDSTelaDoSantuario.h"

#include "Components/TextBlock.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "PDSColunaDoSantuario.h"
#include "PDSDiretorDaFase.h"
#include "PDSEstatisticas.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSTabelas.h"
#include "PDSTextosDaTela.h"
#include "Sound/SoundBase.h"

namespace
{
// Segundos.
constexpr float DuraAEntrada = 0.6f;
constexpr float DuraAContagem = 1.4f;
constexpr int32 AvisarOTempo = 30;      // só mostra o tempo que falta quando ele aperta
} // namespace

void UPDSTelaDoSantuario::NativeConstruct()
{
    Super::NativeConstruct();
    Tudo->SetVisibility(ESlateVisibility::Collapsed);
    Titulo->SetText(FText::FromString(PDSTextoDaTela(PDS_TX(TEXT("SANTUÁRIO")))));
    if (UWorld* Mundo = GetWorld())
    {
        for (TActorIterator<APDSDiretorDaFase> It(Mundo); It; ++It)
        {
            Diretor = *It;
            It->AoAbrirSantuario.AddUniqueDynamic(this, &UPDSTelaDoSantuario::QuandoAbrir);
            It->AoFecharSantuario.AddUniqueDynamic(this, &UPDSTelaDoSantuario::QuandoFechar);
            It->AoEscolherNoSantuario.AddUniqueDynamic(this, &UPDSTelaDoSantuario::QuandoAndar);
            It->AoConfirmarNoSantuario.AddUniqueDynamic(this, &UPDSTelaDoSantuario::QuandoConfirmar);
            It->AoSeguirNoSantuario.AddUniqueDynamic(this, &UPDSTelaDoSantuario::QuandoSeguir);
            It->AoAvisarNoSantuario.AddUniqueDynamic(this, &UPDSTelaDoSantuario::QuandoAvisar);
            break;
        }
    }
}

void UPDSTelaDoSantuario::NativeDestruct()
{
    if (APDSDiretorDaFase* Dono = Diretor.Get())
    {
        Dono->AoAbrirSantuario.RemoveDynamic(this, &UPDSTelaDoSantuario::QuandoAbrir);
        Dono->AoFecharSantuario.RemoveDynamic(this, &UPDSTelaDoSantuario::QuandoFechar);
        Dono->AoEscolherNoSantuario.RemoveDynamic(this, &UPDSTelaDoSantuario::QuandoAndar);
        Dono->AoConfirmarNoSantuario.RemoveDynamic(this, &UPDSTelaDoSantuario::QuandoConfirmar);
        Dono->AoSeguirNoSantuario.RemoveDynamic(this, &UPDSTelaDoSantuario::QuandoSeguir);
        Dono->AoAvisarNoSantuario.RemoveDynamic(this, &UPDSTelaDoSantuario::QuandoAvisar);
    }
    Super::NativeDestruct();
}

UPDSColunaDoSantuario* UPDSTelaDoSantuario::Coluna(int32 Jogador) const
{
    UPDSColunaDoSantuario* const Todas[] = { Coluna1.Get(), Coluna2.Get(), Coluna3.Get(), Coluna4.Get() };
    return Jogador >= 0 && Jogador < UE_ARRAY_COUNT(Todas) ? Todas[Jogador] : nullptr;
}

void UPDSTelaDoSantuario::QuandoAbrir()
{
    const APDSDiretorDaFase* Dono = Diretor.Get();
    const UPDSInstanciaDoJogo* Jogo = UPDSInstanciaDoJogo::Obter(this);
    if (!Dono || !Jogo)
    {
        return;
    }
    bAberta = true;
    UltimoQuadroEm = GetWorld()->GetRealTimeSeconds();
    Tudo->SetVisibility(ESlateVisibility::HitTestInvisible);
    Tudo->SetRenderOpacity(0.f);
    // A experiência da fase vencida entra à vista, contando.
    const float Ganhou = static_cast<float>(Jogo->GetExperienciaDaUltimaFase());
    Contando = FMath::Max(0.f, static_cast<float>(Jogo->GetExperiencia()) - Ganhou);
    PorSegundo = FMath::Max(100.f, Ganhou / DuraAContagem);
    Escrito = -1;
    SegundosEscritos = -1;
    for (int32 Jogador = 0; UPDSColunaDoSantuario* Dele = Coluna(Jogador); ++Jogador)
    {
        const bool bPresente = Dono->EstaPresenteNoSantuario(Jogador);
        Dele->SetVisibility(bPresente ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
        if (bPresente)
        {
            Dele->Abrir(Jogador, *Dono);
        }
    }
}

void UPDSTelaDoSantuario::QuandoFechar()
{
    bAberta = false;
}

void UPDSTelaDoSantuario::AtualizarColunas()
{
    const APDSDiretorDaFase* Dono = Diretor.Get();
    for (int32 Jogador = 0; UPDSColunaDoSantuario* Dele = Coluna(Jogador); ++Jogador)
    {
        if (Dono && Dono->EstaPresenteNoSantuario(Jogador))
        {
            Dele->Atualizar(*Dono);
        }
    }
}

void UPDSTelaDoSantuario::Tocar(USoundBase* Som)
{
    if (Som)
    {
        PlaySound(Som);
    }
}

void UPDSTelaDoSantuario::QuandoAndar(int32 Jogador, FVector2D Direcao)
{
    UPDSColunaDoSantuario* Dele = Coluna(Jogador);
    if (Dele && Dele->Andar(Direcao))
    {
        Tocar(SomDePassar);
    }
    AtualizarColunas();
}

void UPDSTelaDoSantuario::QuandoConfirmar(int32 Jogador)
{
    UPDSColunaDoSantuario* Dele = Coluna(Jogador);
    if (!Dele)
    {
        return;
    }
    switch (Dele->Confirmar())
    {
    case UPDSColunaDoSantuario::EConfirmou::Comprou:
        PorSegundo = 900.f;
        Tocar(SomDeComprar);
        break;
    case UPDSColunaDoSantuario::EConfirmou::Escolheu:
        Tocar(SomDeEscolher);
        break;
    case UPDSColunaDoSantuario::EConfirmou::Nada:
        break;
    }
    AtualizarColunas();
}

void UPDSTelaDoSantuario::QuandoSeguir(int32 /*Jogador*/, bool bSeguiu)
{
    Tocar(bSeguiu ? SomDeEscolher : SomDePassar);
    AtualizarColunas();
}

void UPDSTelaDoSantuario::QuandoAvisar(int32 Jogador)
{
    if (UPDSColunaDoSantuario* Dele = Coluna(Jogador))
    {
        Dele->Avisar();
    }
    Tocar(SomDePassar);
    AtualizarColunas();
}

void UPDSTelaDoSantuario::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    if (!bAberta && NaTela <= 0.f)
    {
        return;
    }
    // Tempo real: a queda do último chefe deixa o mundo lento.
    const double Hora = GetWorld()->GetRealTimeSeconds();
    const float Passou = static_cast<float>(FMath::Clamp(Hora - UltimoQuadroEm, 0.0, 0.1));
    UltimoQuadroEm = Hora;
    // Fechado, ele escurece até a próxima fase abrir; não volta a mostrar a luta.
    NaTela = FMath::Min(1.f, NaTela + Passou / DuraAEntrada);
    Tudo->SetRenderOpacity(NaTela);

    // Duas ondas que nunca se encontram no mesmo ponto: a chama treme sem repetir à vista.
    const float T = static_cast<float>(FMath::Fmod(Hora, 1000.0));
    Chamas->SetRenderOpacity(0.55f + 0.25f * FMath::Sin(T * 2.3f) + 0.15f * FMath::Sin(T * 7.1f + 1.3f));

    const UPDSInstanciaDoJogo* Jogo = UPDSInstanciaDoJogo::Obter(this);
    if (!bAberta || !Jogo)
    {
        return;
    }
    Contando = FMath::FInterpConstantTo(Contando, static_cast<float>(Jogo->GetExperiencia()), Passou, PorSegundo);
    const int64 Agora = FMath::RoundToInt64(Contando);
    if (Agora != Escrito)
    {
        Escrito = Agora;
        FString Texto = PDSTextoDaTela(PDS_TX(TEXT("Experiência do grupo: {n}")));
        Texto.ReplaceInline(TEXT("{n}"), UTF8_TO_TCHAR(PDS::Regras::TextoDoNumero(Agora).c_str()));
        Experiencia->SetText(FText::FromString(Texto));
    }
    const APDSDiretorDaFase* Dono = Diretor.Get();
    const int32 Falta = Dono ? FMath::CeilToInt32(Dono->GetTempoQueFaltaNoSantuario()) : 0;
    if (Falta != SegundosEscritos)
    {
        SegundosEscritos = Falta;
        FString Texto;
        if (Falta <= AvisarOTempo)
        {
            Texto = PDSTextoDaTela(PDS_TX(TEXT("Seguindo em {n}")));
            Texto.ReplaceInline(TEXT("{n}"), *FString::FromInt(Falta));
        }
        Tempo->SetText(FText::FromString(Texto));
    }
}
