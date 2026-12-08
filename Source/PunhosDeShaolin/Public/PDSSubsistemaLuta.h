// PUNHOS DE SHAOLIN — o que a luta inteira compartilha num mapa: as fichas de ataque (quantos inimigos batem de
// perto ao mesmo tempo) e a tabela de lutadores (Data/Lutadores.csv), lida uma vez.
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "PDSIa.h"
#include "PDSRegras.h"
#include "PDSSubsistemaLuta.generated.h"

class APDSInimigo;
class UDecalComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoChefe, APDSInimigo*, Chefe);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoInimigoMorrer, APDSInimigo*, Inimigo, AActor*, Origem);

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
    APDSInimigo* GetChefe() const { return Chefe.Get(); }

    // Todo inimigo que cai (pontos, item, contagem da onda).
    UPROPERTY(BlueprintAssignable, Category = "Luta")
    FPDSAoInimigoMorrer AoInimigoMorrer;

    void InimigoMorreu(APDSInimigo* Quem, AActor* Origem) { AoInimigoMorrer.Broadcast(Quem, Origem); }

    void AnunciarChefe(APDSInimigo* Novo);
    void ChefeCaiu(APDSInimigo* Quem);

    // Linha da tabela de lutadores, ou nulo.
    const PDS::Regras::FLutador* AcharLutador(FName Id) const;

    // Fichas de ataque: Pedir devolve falso quando já há atacantes demais.
    bool PedirFicha(int32 Id) { return Fichas.Pedir(Id); }
    void DevolverFicha(int32 Id) { Fichas.Devolver(Id); }
    bool TemFicha(int32 Id) const { return Fichas.Tem(Id); }
    bool FichaLivre(int32 Id) const { return Fichas.TemLivre(Id); }

    // Sorteio comum aos inimigos do mapa.
    PDS::Regras::FAleatorio& GetAleatorio() { return Aleatorio; }

    // Partes arrancadas e manchas de sangue: as mais antigas somem quando passam do limite (60 fps com 4 jogadores
    // e 8 inimigos; ver Nucleo/PDSSangue.h).
    void RegistrarParte(AActor* Parte);
    void RegistrarMancha(UDecalComponent* Mancha);

private:
    // Vetores do C++ padrão (não TArray): o FLutador tem std::string.
    std::vector<PDS::Regras::FLutador> Lutadores;
    PDS::Regras::FFichasDeAtaque Fichas;
    PDS::Regras::FAleatorio Aleatorio;

    UPROPERTY()
    TWeakObjectPtr<APDSInimigo> Chefe;

    TArray<TWeakObjectPtr<AActor>> Partes;
    TArray<TWeakObjectPtr<UDecalComponent>> Manchas;
};
