// PUNHOS DE SHAOLIN — o que a luta inteira compartilha num mapa: as fichas de ataque (quantos inimigos batem de
// perto ao mesmo tempo) e a tabela de lutadores (Data/Lutadores.csv), lida uma vez.
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "PDSAnuncios.h"
#include "PDSArmadilha.h"
#include "PDSLegendasDeSom.h"
#include "PDSArmas.h"
#include "PDSChefe.h"
#include "PDSGolpeFinal.h"
#include "PDSIa.h"
#include "PDSRegras.h"
#include "PDSSom.h"
#include "PDSTipos.h"
#include "UObject/ObjectKey.h"
#include "PDSSubsistemaLuta.generated.h"

class APDSDiretorDaFase;
class APDSLutador;
class APDSInimigo;
class UDecalComponent;
class USoundBase;
class UPDSComponenteCombate;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoChefe, APDSInimigo*, Chefe);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoInimigoMorrer, APDSInimigo*, Inimigo, AActor*, Origem);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FPDSAoVasoQuebrar, AActor*, Vaso, bool, bComItem, EPDSItem, Item);
// Um texto que salta na tela: em cima de Sobre (nulo: no meio da tela).
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPDSAoAnunciar, FText, Texto, EPDSAnuncio, Tipo, AActor*, Sobre, FVector, Onde);
// Um clarão na tela inteira: a cor e quanto dura (a opacidade a cada quadro vem de GetOpacidadeDoClarao).
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoClarear, FLinearColor, Cor, float, Duracao);
// O Golpe Conjunto saiu: quem soltou (B nulo no solo: o outro monge entra pela cena) e o centro da explosão.
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPDSAoGolpeConjunto, AActor*, MongeA, AActor*, MongeB, bool, bSolo, FVector, Centro);

// Um morto no chão, para o subsistema da luta (RegistrarMorto).
struct FPDSMortoRegistrado
{
    TWeakObjectPtr<AActor> Ator;
    double RegistradoEm = 0.0;      // hora do mundo: quem nunca foi desenhado conta a partir daqui
};

UCLASS()
class PUNHOSDESHAOLIN_API UPDSSubsistemaLuta : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;

    // Lê Data/Lutadores.csv de novo (para ajustar a IA sem fechar o editor).
    UFUNCTION(BlueprintCallable, Category = "Luta")
    bool RecarregarLutadores();

    // Quantos inimigos podem bater de perto ao mesmo tempo (o protótipo usa 2).
    UFUNCTION(BlueprintCallable, Category = "Luta")
    void DefinirMaximoDeAtacantes(int32 Maximo);

    UFUNCTION(BlueprintPure, Category = "Luta")
    int32 GetAtacantes() const { return Fichas.EmUso(); }

    // ── Chefe: a barra de vida grande e o anúncio (WBP_BarraDoChefe escuta estes eventos) ──
    UPROPERTY(BlueprintAssignable, Category = "Luta")
    FPDSAoChefe AoChefeAparecer;

    UPROPERTY(BlueprintAssignable, Category = "Luta")
    FPDSAoChefe AoChefeCair;

    UFUNCTION(BlueprintPure, Category = "Luta")
    APDSInimigo* GetChefe() const;

    // Todo inimigo que cai (pontos, item, contagem da onda).
    UPROPERTY(BlueprintAssignable, Category = "Luta")
    FPDSAoInimigoMorrer AoInimigoMorrer;

    void InimigoMorreu(APDSInimigo* Quem, AActor* Origem) { AoInimigoMorrer.Broadcast(Quem, Origem); }

    // Todo vaso que quebra (o diretor solta o item no lugar).
    UPROPERTY(BlueprintAssignable, Category = "Luta")
    FPDSAoVasoQuebrar AoVasoQuebrar;

    void VasoQuebrou(AActor* Vaso, bool bComItem, EPDSItem Item) { AoVasoQuebrar.Broadcast(Vaso, bComItem, Item); }

    // ── Anúncios, clarões e tremores (Nucleo/PDSAnuncios.h) ──────────────────────────────
    // O WBP_Anuncios (no HUD) escuta os dois e desenha: o texto subindo e sumindo em cima do ator, o clarão por
    // cima de tudo.
    UPROPERTY(BlueprintAssignable, Category = "Luta|Anúncios")
    FPDSAoAnunciar AoAnunciar;

    UPROPERTY(BlueprintAssignable, Category = "Luta|Anúncios")
    FPDSAoClarear AoClarear;

    // Opacidade do clarão de Duracao segundos, Tempo segundos depois de começar (já com a opção "clarões").
    UFUNCTION(BlueprintPure, Category = "Luta|Anúncios")
    float GetOpacidadeDoClarao(float Duracao, float Tempo) const;

    void Anunciar(EPDSAnuncio Tipo, const FText& Texto, AActor* Sobre);
    // Os de texto fixo (ARREMESSO!, FINALIZE!...).
    void AnunciarFixo(EPDSAnuncio Tipo, AActor* Sobre);
    void Clarear(EPDSClarao Clarao);
    // Treme a câmera de todos os monges (chegada e queda do chefe).
    void TremerATela(float Forca);

    // ── Legendas de som (Data/LegendasDeSom.csv; regras em Nucleo/PDSLegendasDeSom.h) ────
    // Mostra a legenda do som Id que tocou em Onde (com a opção ligada). bSoForaDaTela: só se Onde está fora da
    // tela (o que se vê não precisa de legenda). O Blueprint do cenário legenda os dele (sino, trovão, fogo).
    UFUNCTION(BlueprintCallable, Category = "Luta|Legendas de som")
    void Legendar(FName Id, FVector Onde, bool bSoForaDaTela = false);

    // O mesmo, de qualquer ator ou componente, sem precisar achar o subsistema.
    static void LegendarPor(const UObject* Contexto, FName Id, const FVector& Onde, bool bSoForaDaTela = false);

    // As linhas na tela agora, a mais nova embaixo (até 3).
    UFUNCTION(BlueprintPure, Category = "Luta|Legendas de som")
    TArray<FPDSLinhaDeLegenda> GetLegendas();

    // ── Chefes (Data/Chefes.csv) e Golpe Conjunto ───────────────────────────────────────
    const PDS::Regras::FChefe* AcharChefe(FName Id) const;

    // ── Armas do cenário (Data/Armas.csv) ───────────────────────────────────────────────
    const PDS::Regras::FArma* AcharArma(FName Id) const;
    const std::vector<PDS::Regras::FArma>& GetArmas() const { return Armas; }

    // Linha de Data/Armadilhas.csv, ou nulo (APDSArmadilha).
    const PDS::Regras::FArmadilha* AcharArmadilha(FName Id) const;

    UPROPERTY(BlueprintAssignable, Category = "Luta")
    FPDSAoGolpeConjunto AoGolpeConjunto;

    // O monge só de cena do último Conjunto feito sozinho (nulo depois que ele some).
    UFUNCTION(BlueprintPure, Category = "Luta")
    AActor* GetParceiroDeCena() const { return ParceiroDeCena.Get(); }

    UFUNCTION(BlueprintPure, Category = "Luta")
    AActor* GetColunaDoConjunto() const { return Coluna.Get(); }

    // Um monge apertou o poder de chi cheio: junta com os pedidos dos outros e, se der, solta o Golpe Conjunto
    // (a explosão acerta AcertoDoConjuntoEm depois). Devolve true se saiu.
    bool TentarGolpeConjunto();

    // A proteção do chefe subiu: as almas dos mestres enchem o chi de todos os monges vivos.
    void EncherChiDosMonges();

    // ── Cena final do chefe (Data/GolpesFinais.csv) ─────────────────────────────────────
    const PDS::Regras::FGolpeFinal* AcharGolpeFinal(FName IdDoChefe) const;

    // Os monges vivos da luta, na ordem do mundo (o índice é o do monge na cena).
    TArray<UPDSComponenteCombate*> GetMongesVivos() const;

    // Os corpos ficam no .cpp: aqui APDSInimigo e APDSDiretorDaFase são só declarados, e o TWeakObjectPtr precisa do
    // tipo completo para receber o ponteiro.
    void ComecouCenaFinal(APDSInimigo* Quem);
    void TerminouCenaFinal(APDSInimigo* Quem);

    UFUNCTION(BlueprintPure, Category = "Luta")
    bool CenaFinalRodando() const { return ChefeNaCena.IsValid(); }

    // O monge apertou um botão: com a cena rodando, o botão é dela (devolve true e o lutador não golpeia).
    bool ApertarNaCenaFinal(AActor* Monge, EPDSBotaoDoFim Botao);

    // ── Cena da história (o diretor da fase toca; Data/Cenas.csv e Data/Falas.csv) ─────────
    // Só as cenas que param a luta passam por aqui: os botões vão para elas, e os monges não andam.
    void ComecouHistoria(APDSDiretorDaFase* Quem);
    void TerminouHistoria(APDSDiretorDaFase* Quem);

    UFUNCTION(BlueprintPure, Category = "Luta")
    bool HistoriaRodando() const { return DiretorNaHistoria.IsValid(); }

    // Com uma cena da história (ou o resultado da fase) na tela, o botão é dela: adianta a fala ou marca o monge
    // como pronto (devolve true e o lutador não golpeia).
    bool ApertarNaHistoria(APDSLutador* Monge, EPDSToqueNaHistoria Toque = EPDSToqueNaHistoria::Qualquer,
                           FVector2D Direcao = FVector2D::ZeroVector);

    void AnunciarChefe(APDSInimigo* Novo);
    void ChefeCaiu(APDSInimigo* Quem);

    // Linha da tabela de lutadores, ou nulo.
    const PDS::Regras::FLutador* AcharLutador(FName Id) const;

    // Fichas de ataque: Pedir devolve falso quando já há atacantes demais.
    bool PedirFicha(int32 Id) { return Fichas.Pedir(Id); }
    void DevolverFicha(int32 Id) { Fichas.Devolver(Id); }
    bool TemFicha(int32 Id) const { return Fichas.Tem(Id); }
    bool FichaLivre(int32 Id) const { return Fichas.TemLivre(Id); }

    // A trilha quer saber há quanto tempo alguém acertou alguém (o som do golpe marca).
    void MarcarGolpe();
    float DesdeOUltimoGolpe() const;

    // Sorteio comum aos inimigos do mapa.
    PDS::Regras::FAleatorio& GetAleatorio() { return Aleatorio; }

    // O som do golpe: a variação da lista, sem repetir a última entre todos os lutadores que usam a mesma lista, e no
    // máximo um som por lista a cada quadro (o giro que acerta 8 Sombras não toca 8 pilhas). Nulo: não tocar agora.
    USoundBase* SortearSom(const TArray<TObjectPtr<USoundBase>>& Lista);

    // Quantas vezes cada som sorteado tocou nesta fase (os testes jogados conferem por aqui, já que ninguém os ouve).
    UPROPERTY(BlueprintReadOnly, Category = "Som")
    TMap<FName, int32> SonsTocados;

    // O bando que ronda (Nucleo/PDSSom.h): este pode rosnar agora? E o volume da pata dele no chão; 0 é para calar.
    bool PedirRosnado(const AActor& Quem);
    float VolumeDaPataDe(const AActor& Quem);

    // Partes arrancadas e manchas de sangue: as mais antigas somem quando passam do limite (60 fps com 4 jogadores
    // e 8 inimigos; ver Nucleo/PDSSangue.h).
    void RegistrarParte(AActor* Parte);
    void RegistrarPedaco(AActor* Pedaco);
    void RegistrarMancha(UDecalComponent* Mancha);
    // O sangue foi desligado no menu: as partes e as manchas somem, e cada corpo volta limpo e inteiro.
    void LimparSangue();

    // Um inimigo morto no chão: some quando sai da tela; na tela, os mais velhos se desfazem quando passam do
    // limite do perfil (Nucleo/PDSCorpo.h, DestinoDosMortos). Na história o chefe não entra (a fase acaba nele);
    // na Sobrevivência e no Desafio dos Quatro, o diretor o registra. A conferência é no relógio, nunca na hora: o
    // aviso de morte ainda está correndo e quem bateu ainda usa o morto.
    void RegistrarMorto(AActor* Morto);

private:
    std::vector<PDS::Regras::FLegendaDeSom> TabelaDeLegendas;
    PDS::Regras::FLegendas Legendas;
    bool bLegendasLidas = false;
    // -1 a 1 na largura da tela; fora disso, fora da tela (atrás da câmera: ±2 pelo lado). Falso sem câmera.
    bool PosicaoNaTela(const FVector& Onde, float& X, bool& bNaTela) const;

    // Vetores do C++ padrão (não TArray): o FLutador tem std::string.
    std::vector<PDS::Regras::FLutador> Lutadores;
    std::vector<PDS::Regras::FChefe> Chefes;
    std::vector<PDS::Regras::FArmadilha> Armadilhas;
    std::vector<PDS::Regras::FArma> Armas;
    std::vector<PDS::Regras::FGolpeFinal> GolpesFinais;
    double UltimoGolpeEm = -1.0e9;
    double UltimoAcertoForteEm = -1.0e9;
    // Quem é a origem do golpe (o crédito das mortes); o Parceiro, se houver, ganha o acerto no combo e nos pontos.
    void ExplodirConjunto(TWeakObjectPtr<AActor> Quem, TWeakObjectPtr<AActor> Parceiro, FVector Centro);
    void MostrarConjunto(const UPDSComponenteCombate& Quem, bool bSolo, const FVector& Centro);
    void ErguerColuna(TWeakObjectPtr<AActor> Quem);
    void EstourarColuna(const UPDSComponenteCombate* Quem);
    TWeakObjectPtr<AActor> ParceiroDeCena;
    TWeakObjectPtr<AActor> Coluna;
    FTransform LugarDaColuna;
    PDS::Regras::FFichasDeAtaque Fichas;
    PDS::Regras::FAleatorio Aleatorio;

    UPROPERTY()
    TWeakObjectPtr<APDSInimigo> Chefe;

    UPROPERTY()
    TWeakObjectPtr<APDSInimigo> ChefeNaCena;
    TWeakObjectPtr<APDSDiretorDaFase> DiretorNaHistoria;

    TArray<TWeakObjectPtr<AActor>> Partes;
    TArray<TWeakObjectPtr<AActor>> Pedacos;
    TArray<TWeakObjectPtr<UDecalComponent>> Manchas;
    struct FSorteioDaLista
    {
        PDS::Regras::FSorteioSemRepetir Sorteio;
        uint64 Quadro = 0;
    };
    // A chave é o primeiro som da lista (os Blueprints do mesmo inimigo têm a mesma lista).
    TMap<TObjectKey<USoundBase>, FSorteioDaLista> SorteiosDosSons;
    PDS::Regras::FRondaDoBando Ronda;
    TWeakObjectPtr<const AActor> UltimoARosnar;
    float UltimaPata = -1.f;
    TArray<FPDSMortoRegistrado> Mortos;     // do mais velho para o mais novo
    bool bConferindoMortos = false;
    void ConferirMortos();
};
