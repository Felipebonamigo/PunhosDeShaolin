// PUNHOS DE SHAOLIN — o modo de jogo das fases: até 4 jogadores na mesma tela, cada um com o monge que escolheu.
//
// No começo da fase cria os 4 jogadores locais (sem tela dividida: a câmera é uma só, a do diretor). Só ganha
// lutador quem entrou na escolha; os outros entram no meio da fase com Start. No Blueprint filho (BP_ModoDeLuta) a
// tabela Monges liga o id da escolha ao Blueprint do monge (long → BP_Long, shen → BP_Shen). A instância do jogo vem
// do DefaultEngine.ini e existe também no Play do editor; com o mapa aberto direto, sem passar pela escolha, só o
// jogador 1 entra, com o Long (ou com o lutador posto no mapa com Auto Possess Player = Player 0).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GenericPlatform/GenericPlatformInputDeviceMapper.h"
#include "Engine/Scene.h"
#include "PDSModoFoto.h"
#include "PDSPausa.h"
#include "PDSTipos.h"
#include "PDSModoDeLuta.generated.h"

class APDSDiretorDaFase;
class APDSLutador;
class UCameraComponent;

// A pausa mudou (abriu, fechou, andou no menu, abriu ou fechou a pergunta): WBP_Pausa relê os getters.
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPDSAoMudarPausa);
// O dono escolheu Opções: o Blueprint abre WBP_Opcoes por cima e, ao fechar, chama FecharOpcoesDaPausa.
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPDSAoAbrirOpcoesNaPausa);
// O modo foto abriu, fechou, mudou um ajuste ou escondeu o painel: WBP_ModoFoto relê os getters; WBP_Pausa, a
// interface da luta e as setas dos jogadores somem enquanto EstaNoModoFoto.
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPDSAoMudarModoFoto);

UCLASS()
class PUNHOSDESHAOLIN_API APDSModoDeLuta : public AGameModeBase
{
    GENERATED_BODY()

public:
    APDSModoDeLuta();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Luta")
    TMap<FName, TSubclassOf<APDSLutador>> Monges;

    // Entra no meio da fase (0 a 3). Falso se já está dentro ou não tem com o que jogar. Com a tela "CONTINUAR?"
    // aberta, quem entra traz todos de volta (o Start de qualquer um continua).
    UFUNCTION(BlueprintCallable, Category = "Luta")
    bool EntrarNaLuta(int32 Jogador);

    // O Start do controle 0 chegou ao jogador 0, que está sozinho e jogando no teclado (só no PC): é quem chegou e
    // pegou o controle, e entra como jogador 1 (UPDSInstanciaDoJogo::PodeEntrarNoControleDoUm). Falso: é a pausa.
    bool EntrarNoControleDoUm();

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

    // O WBP_Opcoes está aberto por cima da pausa: os botões da pausa (Start, navegar, confirmar, voltar) esperam ele
    // fechar (FecharOpcoesDaPausa), para o B que fecha as opções não fechar também a pausa.
    UFUNCTION(BlueprintPure, Category = "Luta|Pausa")
    bool EstaComOpcoesAbertas() const { return bOpcoesAbertas; }

    UFUNCTION(BlueprintPure, Category = "Luta|Pausa")
    bool EstaPausado() const { return Pausa.Pausado; }

    UFUNCTION(BlueprintPure, Category = "Luta|Pausa")
    int32 GetDonoDaPausa() const { return Pausa.Dono; }

    UFUNCTION(BlueprintPure, Category = "Luta|Pausa")
    EPDSItemDaPausa GetItemDaPausa() const;

    // Para o item "Modo Aprendiz" da pausa mostrar LIGADO ou DESLIGADO para quem abriu a pausa.
    UFUNCTION(BlueprintPure, Category = "Luta|Pausa")
    bool DonoDaPausaEhAprendiz() const;

    // A pergunta "Tem certeza?" aberta, e se o Sim está marcado.
    UFUNCTION(BlueprintPure, Category = "Luta|Pausa")
    bool EstaPerguntando() const { return Pausa.Confirmando; }

    UFUNCTION(BlueprintPure, Category = "Luta|Pausa")
    bool SimMarcado() const { return Pausa.SimMarcado; }

    // ── Modo foto (Nucleo/PDSModoFoto.h), aberto pela pausa e só do dono dela ───────────────────
    UPROPERTY(BlueprintAssignable, Category = "Luta|Foto")
    FPDSAoMudarModoFoto AoMudarModoFoto;

    // Do APDSControleDoJogador: os analógicos (de -1 a 1, a cada quadro em que estão fora do meio), o subir e descer
    // (gatilhos), e esquerda e direita no painel. Cima e baixo, Confirmar e Voltar chegam pelas funções da pausa.
    void MoverNaFoto(int32 Jogador, FVector2D Analogico);
    void GirarNaFoto(int32 Jogador, FVector2D Analogico);
    void SubirNaFoto(int32 Jogador, float Valor);
    void AjustouNaFoto(int32 Jogador, int32 Passo);

    UFUNCTION(BlueprintPure, Category = "Luta|Foto")
    bool EstaNoModoFoto() const { return Foto.Aberto; }

    // A tela olha pela câmera do grupo de um diretor da fase, com a luta andando (fora do santuário, do resultado,
    // da saída, do Continuar?, da história e do fim de jogo): só aí o "Modo foto" da pausa abre. O WBP_Pausa
    // apaga o item quando é falso.
    UFUNCTION(BlueprintPure, Category = "Luta|Foto")
    bool PodeAbrirModoFoto() const;

    // Confirmar esconde o painel (a foto limpa); de novo, mostra.
    UFUNCTION(BlueprintPure, Category = "Luta|Foto")
    bool PainelDaFotoEscondido() const { return Foto.Aberto && Foto.PainelEscondido; }

    UFUNCTION(BlueprintPure, Category = "Luta|Foto")
    EPDSAjusteDaFoto GetAjusteDaFoto() const;

    UFUNCTION(BlueprintPure, Category = "Luta|Foto")
    EPDSFiltroDaFoto GetFiltroDaFoto() const;

    // As linhas do painel: "Campo de visão" e "55°", "Filtro" e "Sépia".
    UFUNCTION(BlueprintPure, Category = "Luta|Foto")
    FText GetNomeDoAjusteDaFoto(EPDSAjusteDaFoto Ajuste) const;

    UFUNCTION(BlueprintPure, Category = "Luta|Foto")
    FText GetValorDoAjusteDaFoto(EPDSAjusteDaFoto Ajuste) const;

    virtual void StartPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type Motivo) override;
    virtual UClass* GetDefaultPawnClassForController_Implementation(AController* Controle) override;
    virtual bool PlayerCanRestart_Implementation(APlayerController* Jogador) override;
    // Um PlayerStart por jogador (Player Start Tag 1 a 4): os 4 não nascem um dentro do outro. Sem eles, o de sempre.
    virtual AActor* ChoosePlayerStart_Implementation(AController* Jogador) override;
    // A engine guarda o ponto escolhido no Login, antes de o controle saber de que jogador é (o SetPlayer vem depois), e
    // ali ele sai sorteado. Aqui a escolha se refaz a cada nascimento, já com o jogador certo.
    virtual bool ShouldSpawnAtStartSpot(AController* Jogador) override { return false; }

private:
    void Executar(PDS::Regras::EAcaoDaPausa Acao);
    // Cada lutador com controle de jogador local religa os mapas (a divisão do teclado mudou).
    void RefazerMapasDosLutadores();
    bool EntrarNaLutaCom(int32 Jogador, bool bNoControleDoUm);

    // Modo foto: a câmera do diretor da fase, solta. O que ela tinha antes volta ao fechar.
    void SoltarCameraDaFoto();
    void DevolverCameraDaFoto();
    // bVarrer: a câmera anda até a parede que estiver no caminho (Recentrar pula direto).
    void AplicarFoto(bool bVarrer);
    // Foco 0 (automático): a distância até o que está na frente da câmera; sem nada, até o ponto que o grupo olhava.
    float FocoAutomatico(const FVector& Lugar, const FVector& Frente) const;
    void LigarMapaDaFoto(int32 Jogador, bool bLigar);
    UCameraComponent* CameraDaFase() const;
    // Com o jogo pausado, o gerente de câmera dos controles não relê a vista sozinho: relê aqui, uma vez, depois de
    // mexer na câmera (sem o tick completo do controle pausado, que deixaria os comandos da luta valendo).
    void AtualizarVistaPausado();
    // No teclado dividido o teclado todo chega pelo jogador 0: o que vem dele vale para o dono da foto.
    int32 QuemMexeNaFoto(int32 Jogador) const;
    PDS::Regras::FModoFoto Foto;
    UPROPERTY()
    TObjectPtr<APDSDiretorDaFase> DiretorDaFoto;
    FVector LugarAntesDaFoto = FVector::ZeroVector;
    FRotator GiroAntesDaFoto = FRotator::ZeroRotator;
    float CampoAntesDaFoto = 55.f;
    FPostProcessSettings PosAntesDaFoto;
    float PesoDoPosAntesDaFoto = 1.f;
    void AplicarPausa();
    void QuandoAparelhoMudar(EInputDeviceConnectionState Estado, FPlatformUserId Usuario, FInputDeviceId Aparelho);
    // O console suspendeu o jogo: pausa (volta pausado, como quando a janela perde o foco no PC).
    void QuandoForParaOFundo();

    PDS::Regras::FPausa Pausa;
    bool bOpcoesAbertas = false;
    FDelegateHandle AvisoDeAparelho;

    // A janela perdeu o foco (alt-tab): pausa, como no protótipo. Olhado 4 vezes por segundo; não vale no editor
    // (clicar em outro painel do editor pausaria o ensaio).
    void ConferirFoco();
    FTimerHandle RelogioDoFoco;
    bool bTinhaFoco = true;
};
