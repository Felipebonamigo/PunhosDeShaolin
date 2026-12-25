// PUNHOS DE SHAOLIN — o lutador do jogador: anda, bate, defende. A câmera é a do gênero: alta, de lado, guiada,
// sem o jogador girar. O combate mora no UPDSComponenteCombate.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PDSControles.h"
#include "PDSTipos.h"
#include "PDSLutador.generated.h"

class UCameraComponent;
class UInputAction;
class UInputMappingContext;
class UPDSComponenteCombate;
class UPDSComponenteSangue;
class UPDSComponenteSom;
class UPDSComponenteCorpo;
class UPDSComponenteRastro;
class UMotionWarpingComponent;
class UPhysicalAnimationComponent;
class UPDSInstanciaDoJogo;
class UDamageType;
class USpringArmComponent;
struct FInputActionValue;

// As ações de um jogador. Usado para o segundo jogador no teclado dividido: o jogador 1 recebe o teclado todo e
// repassa o WASD (com J, K, L, U, I, H) ao lutador do jogador 2.
USTRUCT(BlueprintType)
struct FPDSAcoes
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> Mover;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> Soco;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> Chute;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> Especial;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> Defender;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> Pular;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> Agarrar;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> Furia;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> Provocar;
};

UCLASS()
class PUNHOSDESHAOLIN_API APDSLutador : public ACharacter
{
    GENERATED_BODY()

public:
    APDSLutador();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combate")
    TObjectPtr<UPDSComponenteCombate> Combate;

    // Sangue e desmembramento (efeitos e partes ligados no Blueprint).
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combate")
    TObjectPtr<UPDSComponenteSangue> Sangue;

    // O som do golpe em camadas (listas de sons ligadas no Blueprint).
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combate")
    TObjectPtr<UPDSComponenteSom> Som;

    // A camada do corpo: o golpe anda até o alvo, o corpo cede com física, o morto cai solto (desliga com pds.Corpo 0).
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Corpo")
    TObjectPtr<UPDSComponenteCorpo> Corpo;

    // O que a esquiva deixa ver: as sombras do passo e o brilho do contra-ataque (materiais ligados no Blueprint).
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Corpo")
    TObjectPtr<UPDSComponenteRastro> Rastro;

    // O passo do golpe até o alvo: a montagem marca a janela "Alvo" (Motion Warping) e o Corpo põe o destino.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Corpo")
    TObjectPtr<UMotionWarpingComponent> AjusteDoGolpe;

    // As molas que deixam o corpo ceder ao golpe sem largar a animação.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Corpo")
    TObjectPtr<UPhysicalAnimationComponent> AnimacaoFisica;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Câmera")
    TObjectPtr<USpringArmComponent> BracoDaCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Câmera")
    TObjectPtr<UCameraComponent> Camera;

    // ── Controles (assets de Enhanced Input criados no editor, em Content/PunhosDeShaolin/Entrada/) ──
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputMappingContext> MapaDeControles;

    // Valor 2D (analógico esquerdo, WASD).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoMover;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoSoco;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoChute;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoEspecial;

    // Segurar para defender.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoDefender;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoPular;

    // Agarrar: no tonto finaliza, em quem dá para segurar agarra, no vazio soca. Segurando, arremessa.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoAgarrar;

    // Segurar (LT; no teclado, Shift): com ele, o poder (RT) vira a Fúria.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoFuria;

    // A provocação (direcional para baixo; T no teclado): chama os inimigos mais perto.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoProvocar;

    // Valor 2D (analógico direito): um peteleco ataca na direção apontada (golpe direcional).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoDirecional;

    // ── Teclado dividido (2 jogadores, nenhum controle) ─────────────────────────────────
    // O jogador 1 só nas setas (Z, X, C, V, B, Espaço), no lugar do MapaDeControles.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles|Teclado dividido")
    TObjectPtr<UInputMappingContext> MapaDasSetas;

    // O WASD do jogador 2, ligado no jogador 1 e repassado (as ações são outras, as de AcoesDoWasd).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles|Teclado dividido")
    TObjectPtr<UInputMappingContext> MapaDoWasd;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles|Teclado dividido")
    FPDSAcoes AcoesDoWasd;

protected:
    // A vida da linha do monge em Data/Lutadores.csv. A velocidade de andar é a afinada no Blueprint; da tabela sai só a
    // razão de correr (Nucleo/PDSCorrida.h).
    void AplicarTabela();

    virtual void BeginPlay() override;
    virtual void NotifyControllerChanged() override;
    virtual void UnPossessed() override;
    // Caiu abaixo do KillZ (um buraco no cenário): o diretor da fase o traz de volta perto do grupo, em vez de a
    // Unreal destruir o monge e deixar o jogador sem corpo. Sem diretor no mapa, o de sempre.
    virtual void FellOutOfWorld(const UDamageType& TipoDoDano) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

public:
    // Refaz os mapas de controle (o teclado se divide ou se junta quando alguém entra ou um controle chega).
    UFUNCTION(BlueprintCallable, Category = "Controles")
    void LigarMapas();

    // Passa à instância as teclas padrão dos mapas (serve no objeto padrão da classe, sem mundo).
    void AnotarPadroesEm(UPDSInstanciaDoJogo* Instancia) const;

    // Pinta o monge com a cor do jogador que o controla: toda peça cujo material tem o parâmetro "CorDoJogador" lido do
    // dado da peça (Custom Primitive Data). Trocar o material depois (o traje) não apaga a cor. Também quando a paleta muda.
    // O alfa é quanto da cor vale: zero para quem joga sozinho.
    UFUNCTION()
    void PintarNaCorDoJogador();

    // ── Traje (Data/Trajes.csv; regras em Nucleo/PDSTrajes.h) ────────────────────────────
    // O diretor veste no começo da fase o traje que o jogador escolheu. Só aparência: o Blueprint troca as malhas e
    // os materiais no AoVestirTraje.
    void VestirTraje(FName Traje);

    UFUNCTION(BlueprintPure, Category = "Traje")
    FName GetTraje() const { return TrajeVestido; }

    UFUNCTION(BlueprintImplementableEvent, Category = "Traje")
    void AoVestirTraje(FName Traje);

private:
    // Trocar os botões (Nucleo/PDSControles.h): a ação de cada botão (do WASD ou a própria), o padrão lido dos
    // assets e a cópia do mapa com as teclas do jogador (o asset nunca muda).
    UInputAction* AcaoDoBotao(PDS::Regras::EBotaoDoJogo Botao, bool bWasd) const;
    void AnotarPadroes(UPDSInstanciaDoJogo* Instancia, const UInputMappingContext* Mapa, PDS::Regras::EPerfilDeTeclas Perfil, bool bWasd) const;
    void DesligarMapas();
    UInputMappingContext* MapaComTeclas(UInputMappingContext* Base, bool bWasd, bool bControleETeclado, PDS::Regras::EPerfilDeTeclas Perfil);

    // Os mapas ligados agora (o asset ou a cópia), para tirar quando refizer.
    UPROPERTY(Transient)
    TArray<TObjectPtr<UInputMappingContext>> MapasLigados;

    FName TrajeVestido;

    // O lutador do jogador 2, para o teclado dividido (nulo se ele ainda não entrou).
    APDSLutador* Vizinho() const;
    void VizinhoMover(const FInputActionValue& Valor);
    void VizinhoSoltouMover();
    void VizinhoSoco();
    void VizinhoChute();
    void VizinhoEspecial();
    void VizinhoComecouDefesa();
    void VizinhoSoltouDefesa();
    void VizinhoPulo();
    void VizinhoProvocar();
    void VizinhoAgarrar();
    void VizinhoComecouFuria();
    void VizinhoSoltouFuria();
    void VizinhoSoltouAgarrar();
    void SoltouAgarrar();
    void ComecouFuria();
    void SoltouFuria();

    void Mover(const FInputActionValue& Valor);
    void Direcional(const FInputActionValue& Valor);
    void SoltouDirecional();
    // O analógico na tela vira direção no chão, relativa à câmera que se vê.
    FVector DirecaoNoChao(const FVector2D& Eixo) const;
    // Com a cena final do chefe rodando, o botão vai para ela (devolve true) e não vira golpe.
    bool BotaoDaCena(EPDSBotaoDoFim Botao);
    // O pulo, a Fúria e o direcional: só adiantam a fala da história (não têm papel na cena final). No santuário, o
    // pulo confirma e o direcional escolhe.
    bool AdiantarFala(EPDSToqueNaHistoria Toque = EPDSToqueNaHistoria::Qualquer, FVector2D Direcao = FVector2D::ZeroVector);
    bool CenaRodando() const;
    FVector2D UltimoDirecional = FVector2D::ZeroVector;
    FVector2D UltimoAndarNaCena = FVector2D::ZeroVector;
    void SoltouMover();
    void ApertouAgarrar();
    void ApertouSoco();
    void ApertouChute();
    void ApertouEspecial();
    void ComecouDefesa();
    void SoltouDefesa();
    void ApertouPulo();
    void ApertouProvocar();
};
