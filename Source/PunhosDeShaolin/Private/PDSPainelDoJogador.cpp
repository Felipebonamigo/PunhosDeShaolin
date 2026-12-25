// PUNHOS DE SHAOLIN — o canto de um jogador na tela da luta. Ver PDSPainelDoJogador.h.
#include "PDSPainelDoJogador.h"

#include "Components/Image.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Engine/Texture2D.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "PDSAnuncios.h"
#include "PDSComponenteCombate.h"
#include "PDSDiretorDaFase.h"
#include "PDSEstatisticas.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSLutador.h"
#include "PDSRegras.h"
#include "PDSTabelas.h"
#include "PDSTextosDaTela.h"

namespace
{
constexpr int32 MenorComboNaTela = 2;
// Segundos.
constexpr float PuloDoCombo = 0.15f;
constexpr float SumidaDoCombo = 0.35f;
constexpr float PulsoDoConvite = 1.6f;
constexpr double EntreConferenciasDoConvite = 0.5;
constexpr float PoderApagado = 0.3f;
} // namespace

void UPDSPainelDoJogador::Trocar(APDSLutador* Novo, int32 Jogador)
{
    Lutador = Novo;
    Barra.Encher();
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (!Novo || !Novo->Combate || !Instancia)
    {
        return;
    }
    Nome->SetText(Instancia->GetNomeDoLutador(Novo->Combate->Lutador));
    if (Marca)
    {
        Marca->SetColorAndOpacity(Instancia->GetCorDoJogador(Jogador));
    }
    // Um poder novo só chega de uma fase para a outra, e aí o painel é outro.
    Poderes = Novo->Combate->GetPoderesLiberados();
    UImage* const Lugares[] = { Poder1, Poder2, Poder3 };
    for (int32 I = 0; I < UE_ARRAY_COUNT(Lugares); ++I)
    {
        if (!Lugares[I])
        {
            continue;
        }
        const TObjectPtr<UTexture2D>* Desenho = !Poderes.IsValidIndex(I) ? nullptr
            : DesenhosDosPoderes.Find(FName(FString::Printf(TEXT("%s.%s"), *Novo->Combate->Lutador.ToString(), *Poderes[I].ToString())));
        if (Desenho && *Desenho)
        {
            Lugares[I]->SetBrushFromTexture(*Desenho);
        }
        Lugares[I]->SetVisibility(Desenho && *Desenho ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
    }
}

void UPDSPainelDoJogador::MostrarPoderes()
{
    const UPDSComponenteCombate* Combate = Lutador.IsValid() ? Lutador->Combate.Get() : nullptr;
    if (!Combate)
    {
        return;
    }
    if (Furia)
    {
        Furia->SetPercent(Combate->GetFracaoDaFuria());
        Furia->SetVisibility(Combate->EstaNaFuria() ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
    }
    UImage* const Lugares[] = { Poder1, Poder2, Poder3 };
    for (int32 I = 0; I < FMath::Min<int32>(UE_ARRAY_COUNT(Lugares), Poderes.Num()); ++I)
    {
        if (Lugares[I])
        {
            Lugares[I]->SetRenderOpacity(Combate->TemOQuePrecisa(Poderes[I]) ? 1.f : PoderApagado);
        }
    }
}

void UPDSPainelDoJogador::Convidar(int32 Jogador, bool bFora, double Hora)
{
    if (!Convite)
    {
        return;
    }
    if (Hora >= ConferirConviteEm)
    {
        ConferirConviteEm = Hora + EntreConferenciasDoConvite;
        const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
        // Só com controle: no teclado dividido quem joga sozinho veria o convite a partida inteira.
        bConvida = Instancia && !Instancia->TecladoDividido() && !Instancia->JogadorEntrou(Jogador)
            && (Instancia->PodeJogar(Jogador) || (Jogador == 1 && Instancia->PodeEntrarNoControleDoUm()));
        Convite->SetText(FText::FromString(PDSTextoDaTela(PDS_TX(TEXT("Aperte Start para entrar")))));
    }
    Convite->SetVisibility(bFora && bConvida ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
    const double Volta = FMath::Fmod(Hora, static_cast<double>(PulsoDoConvite)) / PulsoDoConvite;
    Convite->SetRenderOpacity(0.65f + 0.35f * FMath::Sin(static_cast<float>(Volta) * UE_TWO_PI));
}

void UPDSPainelDoJogador::Atualizar(int32 Jogador, const APDSDiretorDaFase* Diretor, double Hora, float Passou)
{
    const APlayerController* Controle = UGameplayStatics::GetPlayerControllerFromID(this, Jogador);
    APDSLutador* Atual = Controle ? Cast<APDSLutador>(Controle->GetPawn()) : nullptr;
    if (Atual != Lutador.Get())
    {
        Trocar(Atual, Jogador);
    }
    const UPDSComponenteCombate* Combate = Atual ? Atual->Combate.Get() : nullptr;
    Faixa->SetVisibility(Combate ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
    Convidar(Jogador, !Combate, Hora);
    if (!Combate)
    {
        return;
    }
    Barra.Andar(FMath::Clamp(Combate->GetVida() / FMath::Max(1.f, Combate->VidaMaxima), 0.f, 1.f), Hora, Passou, Vida, Perdida);
    Chi->SetPercent(static_cast<float>(Combate->GetChi()) / PDS::Regras::ChiMaximo);
    MostrarPoderes();
    if (Combate->GetPontos() != PontosEscritos)
    {
        PontosEscritos = Combate->GetPontos();
        Pontos->SetText(FText::FromString(UTF8_TO_TCHAR(PDS::Regras::TextoDoNumero(PontosEscritos).c_str())));
    }
    const int32 Restam = Diretor ? Diretor->GetVidas(Atual) : 0;
    if (Restam != VidasEscritas)
    {
        VidasEscritas = Restam;
        Vidas->SetText(Restam > 0 ? FText::FromString(FString::Printf(TEXT("×%d"), Restam)) : FText::GetEmpty());
    }

    // O combo pula a cada golpe e, quando acaba, o último número ainda se lê por um instante.
    const int32 Contagem = Combate->GetCombo();
    if (Contagem >= MenorComboNaTela && Contagem != ComboEscrito)
    {
        ComboEscrito = Contagem;
        ComboMudouEm = Hora;
        Combo->SetText(FText::FromString(UTF8_TO_TCHAR(PDS::Regras::TextoDoCombo(Contagem).c_str())));
    }
    if (Contagem >= MenorComboNaTela)
    {
        ComboAcabouEm = Hora;
    }
    else
    {
        ComboEscrito = 0;   // o próximo combo pode ter o mesmo tamanho
    }
    Combo->SetRenderOpacity(FMath::Clamp(1.f - static_cast<float>(Hora - ComboAcabouEm) / SumidaDoCombo, 0.f, 1.f));
    const float Pulo = FMath::Clamp(1.f - static_cast<float>(Hora - ComboMudouEm) / PuloDoCombo, 0.f, 1.f);
    Combo->SetRenderScale(FVector2D(1.f + 0.3f * Pulo));
}
