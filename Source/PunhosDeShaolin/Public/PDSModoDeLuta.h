// PUNHOS DE SHAOLIN — o modo de jogo das fases: até 4 jogadores na mesma tela, cada um com o monge que escolheu.
//
// No começo da fase cria os 4 jogadores locais (sem tela dividida: a câmera é uma só, a do diretor). Só ganha
// lutador quem entrou na escolha; os outros entram no meio da fase com Start. No Blueprint filho (BP_ModoDeLuta) a
// tabela Monges liga o id da escolha ao Blueprint do monge (long → BP_Long, shen → BP_Shen). Sem instância do jogo
// (mapa aberto direto no editor), só o jogador 1, com o DefaultPawnClass de sempre.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GenericPlatform/GenericPlatformInputDeviceMapper.h"
#include "PDSPausa.h"
#include "PDSTipos.h"
#include "PDSModoDeLuta.generated.h"

class APDSLutador;

// A pausa mudou (abriu, fechou, andou no menu, abriu ou fechou a pergunta): WBP_Pausa relê os getters.
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPDSAoMudarPausa);
// O dono escolheu Opções: o Blueprint abre WBP_Opcoes por cima e, ao fechar, chama FecharOpcoesDaPausa.
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPDSAoAbrirOpcoesNaPausa);

UCLASS()
class PUNHOSDESHAOLIN_API APDSModoDeLuta : public AGameModeBase
{
    GENERATED_BODY()

public:
    APDSModoDeLuta();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Luta")
    TMap<FName, TSubclassOf<APDSLutador>> Monges;

    // Entra no meio da fase (0 a 3). Falso se já está dentro ou não tem com o que jogar.
    UFUNCTION(BlueprintCallable, Category = "Luta")
    bool EntrarNaLuta(int32 Jogador);

    // ── Pausa (Nucleo/PDSPausa.h) ────────────────────────────────────────────────────────
    UPROPERTY(BlueprintAssignable, Category = "Luta|Pausa")
    FPDSAoMudarPausa AoMudarPausa;

    UPROPERTY(BlueprintAssignable, Category = "Luta|Pausa")
    FPDSAoAbrirOpcoesNaPausa AoAbrirOpcoesNaPausa;

    // Os botões de cada jogador (0 a 3), vindos do APDSControleDoJogador.
    void ApertouPausa(int32 Jogador);
    void NavegouNaPausa(int32 Jogador, int32 Passo);
    void ConfirmouNaPausa(int32 Jogador);
    void VoltouNaPausa(int32 Jogador);

    UFUNCTION(BlueprintCallable, Category = "Luta|Pausa")
    void FecharOpcoesDaPausa();

    UFUNCTION(BlueprintPure, Category = "Luta|Pausa")
    bool EstaPausado() const { return Pausa.Pausado; }

    UFUNCTION(BlueprintPure, Category = "Luta|Pausa")
    int32 GetDonoDaPausa() const { return Pausa.Dono; }

    UFUNCTION(BlueprintPure, Category = "Luta|Pausa")
    EPDSItemDaPausa GetItemDaPausa() const;

    // A pergunta "Tem certeza?" aberta, e se o Sim está marcado.
    UFUNCTION(BlueprintPure, Category = "Luta|Pausa")
    bool EstaPerguntando() const { return Pausa.Confirmando; }

    UFUNCTION(BlueprintPure, Category = "Luta|Pausa")
    bool SimMarcado() const { return Pausa.SimMarcado; }

    virtual void StartPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type Motivo) override;
    virtual UClass* GetDefaultPawnClassForController_Implementation(AController* Controle) override;
    virtual bool PlayerCanRestart_Implementation(APlayerController* Jogador) override;

    // Desligue para ensaiar com outra janela na frente.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Luta|Pausa")
    bool bPausarSemFoco = true;

private:
    void Executar(PDS::Regras::EAcaoDaPausa Acao);
    void AplicarPausa();
    void QuandoAparelhoMudar(EInputDeviceConnectionState Estado, FPlatformUserId Usuario, FInputDeviceId Aparelho);

    PDS::Regras::FPausa Pausa;
    FDelegateHandle AvisoDeAparelho;

    // A janela perdeu o foco (alt-tab): pausa, como no protótipo. Olhado 4 vezes por segundo; não vale no editor
    // (clicar em outro painel do editor pausaria o ensaio).
    void ConferirFoco();
    FTimerHandle RelogioDoFoco;
    bool bTinhaFoco = true;
};
