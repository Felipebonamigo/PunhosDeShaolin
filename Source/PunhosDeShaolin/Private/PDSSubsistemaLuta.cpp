// PUNHOS DE SHAOLIN — subsistema da luta. Ver PDSSubsistemaLuta.h.
#include "PDSSubsistemaLuta.h"

#include "Components/DecalComponent.h"
#include "GameFramework/Actor.h"
#include "HAL/PlatformTime.h"
#include "PDSSangue.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "PDSInimigo.h"
#include "PunhosDeShaolin.h"

using namespace PDS::Regras;

void UPDSSubsistemaLuta::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    Aleatorio = FAleatorio(static_cast<uint32>(FPlatformTime::Cycles()));
    RecarregarLutadores();
}

bool UPDSSubsistemaLuta::RecarregarLutadores()
{
    const FString Caminho = FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Lutadores.csv"));
    FString Texto;
    if (!FFileHelper::LoadFileToString(Texto, *Caminho))
    {
        UE_LOG(LogPunhos, Error, TEXT("Não consegui ler %s: os inimigos ficam sem IA."), *Caminho);
        return false;
    }
    std::vector<std::string> Erros;
    Lutadores = LerLutadores(std::string(TCHAR_TO_UTF8(*Texto)), Erros);
    for (const std::string& Erro : Erros)
    {
        UE_LOG(LogPunhos, Error, TEXT("Lutadores.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }
    return Erros.empty();
}

void UPDSSubsistemaLuta::DefinirMaximoDeAtacantes(int32 Maximo)
{
    Fichas = FFichasDeAtaque(FMath::Max(1, Maximo));
}

void UPDSSubsistemaLuta::AnunciarChefe(APDSInimigo* Novo)
{
    Chefe = Novo;
    AoChefeAparecer.Broadcast(Novo);
}

void UPDSSubsistemaLuta::ChefeCaiu(APDSInimigo* Quem)
{
    if (Chefe.Get() == Quem)
    {
        Chefe.Reset();
    }
    AoChefeCair.Broadcast(Quem);
}

const FLutador* UPDSSubsistemaLuta::AcharLutador(FName Id) const
{
    return PDS::Regras::AcharLutador(Lutadores, std::string(TCHAR_TO_UTF8(*Id.ToString())));
}

namespace
{
// Tira os que já sumiram e devolve quantos ainda há.
template <typename T>
int32 Limpar(TArray<TWeakObjectPtr<T>>& Lista)
{
    Lista.RemoveAll([](const TWeakObjectPtr<T>& Item) { return !Item.IsValid(); });
    return Lista.Num();
}
} // namespace

void UPDSSubsistemaLuta::RegistrarParte(AActor* Parte)
{
    if (!Parte)
    {
        return;
    }
    const int32 Tirar = QuantosTirar(Limpar(Partes), PartesNoChaoNoMaximo);
    for (int32 i = 0; i < Tirar && Partes.Num() > 0; ++i)
    {
        if (AActor* Velha = Partes[0].Get())
        {
            Velha->Destroy();
        }
        Partes.RemoveAt(0);
    }
    Partes.Add(Parte);
}

void UPDSSubsistemaLuta::RegistrarMancha(UDecalComponent* Mancha)
{
    if (!Mancha)
    {
        return;
    }
    const int32 Tirar = QuantosTirar(Limpar(Manchas), ManchasNoMaximo);
    for (int32 i = 0; i < Tirar && Manchas.Num() > 0; ++i)
    {
        if (UDecalComponent* Velha = Manchas[0].Get())
        {
            // Some em meio segundo em vez de piscar.
            Velha->SetFadeOut(0.f, 0.5f, true);
        }
        Manchas.RemoveAt(0);
    }
    Manchas.Add(Mancha);
}
