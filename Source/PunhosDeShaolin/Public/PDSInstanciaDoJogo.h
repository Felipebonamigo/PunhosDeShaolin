// PUNHOS DE SHAOLIN — a instância do jogo: o que vive enquanto o jogo está aberto, de um mapa para o outro.
//
// Guarda o progresso (Saved/Progresso.txt, texto "chave=valor" lido pelo núcleo em Nucleo/PDSProgresso.h), a
// dificuldade escolhida, os monges escolhidos e o que cada jogador leva de uma fase para a outra. É ela que abre os
// mapas: menu → fase 1 → fase 2 … → vitória, sempre pelo nome na coluna Mapa de Data/Fases.csv.
//
// As telas (WBP_Menu, WBP_Selecao, WBP_Opcoes) só chamam as funções daqui: nenhuma regra mora no Blueprint.
#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "PDSProgresso.h"
#include "PDSTipos.h"
#include "PDSInstanciaDoJogo.generated.h"

class APDSLutador;
class USoundClass;
class USoundMix;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPDSAoMudarEscolha);

UCLASS()
class PUNHOSDESHAOLIN_API UPDSInstanciaDoJogo : public UGameInstance
{
    GENERATED_BODY()

public:
    virtual void Init() override;

    // A instância do jogo, se for esta classe (nula no editor sem a configuração, ou em mapas de teste).
    static UPDSInstanciaDoJogo* Obter(const UObject* Contexto);
    // Dificuldade da partida; Normal se não há instância (abrir um mapa direto no editor).
    static EPDSDificuldade DificuldadeAtual(const UObject* Contexto);

    // ── Ajustes (no Blueprint filho, BP_InstanciaDoJogo) ────────────────────────────────
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jogo")
    FName MapaDoMenu = TEXT("L_Menu");

    // Volume das opções: o mix é empurrado uma vez e cada classe de som ganha o volume guardado.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jogo|Som")
    TObjectPtr<USoundMix> MixDasOpcoes;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jogo|Som")
    TObjectPtr<USoundClass> ClasseDaMusica;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jogo|Som")
    TObjectPtr<USoundClass> ClasseDosEfeitos;

    // ── Menu principal ──────────────────────────────────────────────────────────────────
    // "Continuar" só aparece depois de passar da fase 1.
    UFUNCTION(BlueprintPure, Category = "Jogo|Menu")
    TArray<EPDSItemDoMenu> GetItensDoMenu() const;

    // Começa do zero na fase 1 (o progresso guardado continua: "Continuar" ainda leva aonde chegou).
    UFUNCTION(BlueprintCallable, Category = "Jogo|Menu")
    void NovoJogo(EPDSDificuldade Nivel);

    // Começa da fase mais adiantada já alcançada, com a dificuldade guardada.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Menu")
    void Continuar();

    UFUNCTION(BlueprintCallable, Category = "Jogo|Menu")
    void Sair();

    // Apaga fase alcançada, recorde e estatísticas; as opções ficam.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Menu")
    void ApagarProgresso();

    UFUNCTION(BlueprintPure, Category = "Jogo|Menu")
    int32 GetFaseAlcancada() const { return Progresso.FaseAlcancada; }

    UFUNCTION(BlueprintPure, Category = "Jogo|Menu")
    int64 GetRecorde() const { return Progresso.Recorde; }

    UFUNCTION(BlueprintPure, Category = "Jogo|Menu")
    EPDSDificuldade GetDificuldade() const;

    // ── Escolha dos monges (WBP_Selecao) ────────────────────────────────────────────────
    // Jogador: 0 ou 1. Passo: +1 ou -1 (dá a volta).
    UFUNCTION(BlueprintCallable, Category = "Jogo|Escolha")
    void MudarMonge(int32 Jogador, int32 Passo);

    UFUNCTION(BlueprintCallable, Category = "Jogo|Escolha")
    void ConfirmarMonge(int32 Jogador);

    UFUNCTION(BlueprintCallable, Category = "Jogo|Escolha")
    void EntrarJogador2();

    // Desfaz o último passo; falso quando não há o que desfazer (a tela volta ao menu).
    UFUNCTION(BlueprintCallable, Category = "Jogo|Escolha")
    bool VoltarNaEscolha();

    UFUNCTION(BlueprintPure, Category = "Jogo|Escolha")
    bool EscolhaPronta() const;

    // Com a escolha pronta, abre a fase de onde o jogo começa (Novo jogo: 1; Continuar: a alcançada).
    UFUNCTION(BlueprintCallable, Category = "Jogo|Escolha")
    bool ComecarLuta();

    // Id do monge do jogador ("long", "shen"); vazio para o jogador 2 que não entrou.
    UFUNCTION(BlueprintPure, Category = "Jogo|Escolha")
    FName GetMonge(int32 Jogador) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Escolha")
    bool JogadorConfirmou(int32 Jogador) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Escolha")
    bool Jogador2Entrou() const { return Escolha.Jogador2Entrou; }

    UPROPERTY(BlueprintAssignable, Category = "Jogo|Escolha")
    FPDSAoMudarEscolha AoMudarEscolha;

    // ── Fases ───────────────────────────────────────────────────────────────────────────
    // Abre o mapa da fase (coluna Mapa de Data/Fases.csv). Falso se a fase ou o mapa não existem na tabela.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Fases")
    bool AbrirFase(int32 Fase);

    UFUNCTION(BlueprintCallable, Category = "Jogo|Fases")
    void IrParaMenu();

    // O diretor avisa: fase vencida. Guarda o progresso e o que cada jogador leva. Verdadeiro se era a última.
    bool RegistrarFaseConcluida(int32 Fase, const TArray<APDSLutador*>& Jogadores, const TArray<int32>& Vidas);

    // Depois da tela de "fase concluída": a próxima fase ou, depois da última, o menu com a vitória.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Fases")
    void IrParaProximaFase();

    // O diretor avisa: todos sem vidas. Guarda o recorde. Verdadeiro se é recorde novo.
    bool RegistrarFimDeJogo(int64 Pontos);

    // O que o jogador trouxe da fase anterior (vidas, chi, vida, pontos). Falso se começa do zero.
    bool PegarJogadorSalvo(int32 Jogador, PDS::Regras::FJogadorSalvo& Saida) const;

    void ContarInimigo(bool bFinalizado);

    UFUNCTION(BlueprintPure, Category = "Jogo|Fases")
    int32 GetFaseAtual() const { return FaseAtual; }

    // Voltou ao menu depois de vencer a última fase (a tela mostra a vitória uma vez).
    UFUNCTION(BlueprintCallable, Category = "Jogo|Fases")
    bool ConsumirVitoria();

    // ── Opções (WBP_Opcoes) ─────────────────────────────────────────────────────────────
    UFUNCTION(BlueprintPure, Category = "Jogo|Opções")
    FPDSOpcoes GetOpcoes() const;

    // Guarda, aplica (tela cheia, qualidade, volume) e grava no disco.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Opções")
    void DefinirOpcoes(const FPDSOpcoes& Novas);

    UFUNCTION(BlueprintPure, Category = "Jogo|Opções")
    bool QuerTremor() const { return Progresso.Opcoes.Tremor; }

    UFUNCTION(BlueprintPure, Category = "Jogo|Opções")
    bool QuerSangue() const { return Progresso.Opcoes.Sangue; }

protected:
    // Já com o mundo de pé: é aqui que o som e a janela recebem as opções guardadas.
    virtual void OnStart() override;

private:
    void Salvar() const;
    void AplicarOpcoes();
    void PrepararEscolha(int32 FaseDeInicio);
    FString CaminhoDoProgresso() const;

    PDS::Regras::FProgresso Progresso;
    PDS::Regras::FEscolha Escolha;
    PDS::Regras::FJogadorSalvo Salvos[2];
    bool bTemSalvo[2] = { false, false };
    int32 FaseDeInicio = 1;
    int32 FaseAtual = 0;
    int32 ProximaFase = 0;
    bool bVenceu = false;
};
