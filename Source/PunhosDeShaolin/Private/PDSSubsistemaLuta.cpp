// PUNHOS DE SHAOLIN — subsistema da luta. Ver PDSSubsistemaLuta.h.
#include "PDSSubsistemaLuta.h"

#include "Components/DecalComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "CoreGlobals.h"
#include "Camera/PlayerCameraManager.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "GameFramework/Pawn.h"
#include "PDSComponenteCombate.h"
#include "TimerManager.h"
#include "GameFramework/Actor.h"
#include "HAL/PlatformTime.h"
#include "PDSSangue.h"
#include "PDSInstanciaDoJogo.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "PDSComponenteCorpo.h"
#include "PDSComponenteSangue.h"
#include "PDSCorpo.h"
#include "PDSDiretorDaFase.h"
#include "PDSInimigo.h"
#include "PDSLutador.h"
#include "PDSTabelas.h"
#include "PunhosDeShaolin.h"
#include "Sound/SoundBase.h"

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
    if (!PDSCarregarTabela(Texto, Caminho))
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

    // Como cada chefe luta (fúria, fim, corpo).
    FString TextoDosChefes;
    std::vector<std::string> ErrosDosChefes;
    if (PDSCarregarTabela(TextoDosChefes, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Chefes.csv"))))
    {
        Chefes = LerChefes(std::string(TCHAR_TO_UTF8(*TextoDosChefes)), ErrosDosChefes);
    }
    else
    {
        Chefes.clear();
        ErrosDosChefes.push_back("não consegui ler Data/Chefes.csv: os chefes lutam sem etapas");
    }
    for (const std::string& Erro : ErrosDosChefes)
    {
        UE_LOG(LogPunhos, Error, TEXT("Chefes.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }

    // As armadilhas do cenário (braseiro, estacas, sino, raio...).
    FString TextoDasArmadilhas;
    std::vector<std::string> ErrosDasArmadilhas;
    if (PDSCarregarTabela(TextoDasArmadilhas, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Armadilhas.csv"))))
    {
        Armadilhas = LerArmadilhas(std::string(TCHAR_TO_UTF8(*TextoDasArmadilhas)), ErrosDasArmadilhas);
    }
    else
    {
        Armadilhas.clear();
        ErrosDasArmadilhas.push_back("não consegui ler Data/Armadilhas.csv: as armadilhas ficam desligadas");
    }
    for (const std::string& Erro : ErrosDasArmadilhas)
    {
        UE_LOG(LogPunhos, Error, TEXT("Armadilhas.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }

    // A cena final de cada chefe.
    FString TextoDosFinais;
    std::vector<std::string> ErrosDosFinais;
    if (PDSCarregarTabela(TextoDosFinais, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("GolpesFinais.csv"))))
    {
        GolpesFinais = LerGolpesFinais(std::string(TCHAR_TO_UTF8(*TextoDosFinais)), ErrosDosFinais);
    }
    else
    {
        GolpesFinais.clear();
        ErrosDosFinais.push_back("não consegui ler Data/GolpesFinais.csv: os chefes acabam sem cena final");
    }
    for (const std::string& Erro : ErrosDosFinais)
    {
        UE_LOG(LogPunhos, Error, TEXT("GolpesFinais.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }

    // As armas do cenário (bastão, lança, jarro...).
    FString TextoDasArmas;
    std::vector<std::string> ErrosDasArmas;
    if (PDSCarregarTabela(TextoDasArmas, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Armas.csv"))))
    {
        Armas = LerArmas(std::string(TCHAR_TO_UTF8(*TextoDasArmas)), ErrosDasArmas);
    }
    else
    {
        Armas.clear();
        ErrosDasArmas.push_back("não consegui ler Data/Armas.csv: ninguém pega arma do chão");
    }
    for (const std::string& Erro : ErrosDasArmas)
    {
        UE_LOG(LogPunhos, Error, TEXT("Armas.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }
    return Erros.empty() && ErrosDosChefes.empty() && ErrosDasArmadilhas.empty() && ErrosDosFinais.empty() && ErrosDasArmas.empty();
}

const FArma* UPDSSubsistemaLuta::AcharArma(FName Id) const
{
    return PDS::Regras::AcharArma(Armas, std::string(TCHAR_TO_UTF8(*Id.ToString())));
}

void UPDSSubsistemaLuta::DefinirMaximoDeAtacantes(int32 Maximo)
{
    Fichas = FFichasDeAtaque(FMath::Max(1, Maximo));
}

void UPDSSubsistemaLuta::AnunciarChefe(APDSInimigo* Novo)
{
    Chefe = Novo;
    AoChefeAparecer.Broadcast(Novo);
    if (Novo)
    {
        Legendar(TEXT("chefeEntra"), Novo->GetActorLocation());
    }
    TremerATela(TremorDaChegadaDoChefe);
}

static_assert(static_cast<int>(EPDSAnuncio::Estilo) == static_cast<int>(EAnuncio::Estilo),
    "EPDSAnuncio tem de espelhar PDS::Regras::EAnuncio");
static_assert(static_cast<int>(EPDSClarao::FaseConcluida) == static_cast<int>(EClarao::FaseConcluida),
    "EPDSClarao tem de espelhar PDS::Regras::EClarao");

void UPDSSubsistemaLuta::Anunciar(EPDSAnuncio Tipo, const FText& Texto, AActor* Sobre)
{
    if (Texto.IsEmpty())
    {
        return;
    }
    AoAnunciar.Broadcast(Texto, Tipo, Sobre, Sobre ? Sobre->GetActorLocation() : FVector::ZeroVector);
}

void UPDSSubsistemaLuta::AnunciarFixo(EPDSAnuncio Tipo, AActor* Sobre)
{
    const std::string Texto = TextoDoAnuncio(static_cast<EAnuncio>(Tipo));
    Anunciar(Tipo, FText::FromString(PDSTextoDaTela(Texto)), Sobre);
}

void UPDSSubsistemaLuta::Clarear(EPDSClarao Clarao)
{
    // O acerto forte no meio da briga a quatro não vira a tela piscando sem parar: um a cada tanto, em tempo real
    // (a câmera lenta não estica o intervalo).
    if (Clarao == EPDSClarao::AcertoForte)
    {
        const double Agora = FPlatformTime::Seconds();
        if (Agora - UltimoAcertoForteEm < PDS::Regras::IntervaloDoAcertoForte)
        {
            return;
        }
        UltimoAcertoForteEm = Agora;
    }
    const FClarao Dados = DadosDoClarao(static_cast<EClarao>(Clarao));
    AoClarear.Broadcast(FLinearColor(FColor(
        static_cast<uint8>(FMath::RoundToInt(Dados.Cor.R * 255.f)),
        static_cast<uint8>(FMath::RoundToInt(Dados.Cor.G * 255.f)),
        static_cast<uint8>(FMath::RoundToInt(Dados.Cor.B * 255.f)))), Dados.Duracao);
}

float UPDSSubsistemaLuta::GetOpacidadeDoClarao(float Duracao, float Tempo) const
{
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    FClarao Dados;
    Dados.Duracao = Duracao;
    return OpacidadeDoClarao(Dados, Tempo, Instancia ? Instancia->GetIntensidadeDoClaraoDeTela() : 1.f);
}

void UPDSSubsistemaLuta::TremerATela(float Forca)
{
    // Uma vez só: o tremor vai sempre para a vista desenhada (a do jogador 1), e com o tremor do primeiro monge.
    for (TActorIterator<APDSLutador> It(GetWorld()); It; ++It)
    {
        if (It->Combate && It->IsPlayerControlled())
        {
            It->Combate->TremerCamera(Forca);
            return;
        }
    }
}

void UPDSSubsistemaLuta::ChefeCaiu(APDSInimigo* Quem)
{
    if (Chefe.Get() == Quem)
    {
        Chefe.Reset();
    }
    AoChefeCair.Broadcast(Quem);
    AnunciarFixo(EPDSAnuncio::ChefeDerrotado, Quem);
    TremerATela(TremorDaQuedaDoChefe);
    // O chefe menor conta como o inimigo comum que é (o diretor o anota no bestiário).
    if (Quem && !Quem->EhChefeMenor())
    {
        UPDSInstanciaDoJogo::MedirPor(this, FName(*(TEXT("chefe.") + Quem->IdDoLutador.ToString())));
        if (UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this))
        {
            Instancia->AnotarNoBestiario(Quem->IdDoLutador);
        }
    }
}

const FGolpeFinal* UPDSSubsistemaLuta::AcharGolpeFinal(FName IdDoChefe) const
{
    return PDS::Regras::AcharGolpeFinal(GolpesFinais, std::string(TCHAR_TO_UTF8(*IdDoChefe.ToString())));
}

bool UPDSSubsistemaLuta::ApertarNaCenaFinal(AActor* Monge, EPDSBotaoDoFim Botao)
{
    APDSInimigo* NaCena = ChefeNaCena.Get();
    if (!NaCena)
    {
        return false;
    }
    NaCena->ReceberApertoNaCena(Monge, Botao);
    return true;     // com a cena rodando, nenhum botão vira golpe
}

bool UPDSSubsistemaLuta::ApertarNaHistoria(APDSLutador* Monge, EPDSToqueNaHistoria Toque, FVector2D Direcao)
{
    APDSDiretorDaFase* Diretor = DiretorNaHistoria.Get();
    if (!Diretor)
    {
        return false;
    }
    Diretor->ApertouNaHistoria(Monge, Toque, Direcao);
    return true;     // com a cena rodando, nenhum botão vira golpe
}

const FChefe* UPDSSubsistemaLuta::AcharChefe(FName Id) const
{
    return PDS::Regras::AcharChefe(Chefes, std::string(TCHAR_TO_UTF8(*Id.ToString())));
}

void UPDSSubsistemaLuta::MarcarGolpe()
{
    if (const UWorld* Mundo = GetWorld())
    {
        UltimoGolpeEm = Mundo->GetTimeSeconds();
    }
}

float UPDSSubsistemaLuta::DesdeOUltimoGolpe() const
{
    const UWorld* Mundo = GetWorld();
    return Mundo ? static_cast<float>(Mundo->GetTimeSeconds() - UltimoGolpeEm) : 1.0e9f;
}

const FArmadilha* UPDSSubsistemaLuta::AcharArmadilha(FName Id) const
{
    return PDS::Regras::AcharArmadilha(Armadilhas, std::string(TCHAR_TO_UTF8(*Id.ToString())));
}

namespace
{
// cm: a coluna do Conjunto nasce à frente dos monges; o parceiro de cena entra ao lado de quem está sozinho.
constexpr float DistanciaDaColuna = 260.f;
constexpr float ColunaDoConjuntoEm = 0.40f;     // s: a chave em que o bastão crava (Tools/montar-pc13.py)
constexpr float DistanciaDoParceiro = 130.f;
constexpr float TremorDoConjunto = 3.f;

// Os monges da luta (jogadores com componente de combate), na ordem do mundo.
TArray<UPDSComponenteCombate*> MongesDaLuta(UWorld* Mundo)
{
    TArray<UPDSComponenteCombate*> Monges;
    for (TActorIterator<APawn> It(Mundo); It; ++It)
    {
        UPDSComponenteCombate* Combate = It->FindComponentByClass<UPDSComponenteCombate>();
        if (Combate && Combate->Lado == EPDSLado::Jogador)
        {
            Monges.Add(Combate);
        }
    }
    return Monges;
}
} // namespace

TArray<UPDSComponenteCombate*> UPDSSubsistemaLuta::GetMongesVivos() const
{
    TArray<UPDSComponenteCombate*> Vivos;
    if (UWorld* Mundo = GetWorld())
    {
        for (UPDSComponenteCombate* Monge : MongesDaLuta(Mundo))
        {
            if (Monge->EstaVivo())
            {
                Vivos.Add(Monge);
            }
        }
    }
    return Vivos;
}

bool UPDSSubsistemaLuta::TentarGolpeConjunto()
{
    UWorld* Mundo = GetWorld();
    if (!Mundo)
    {
        return false;
    }
    const TArray<UPDSComponenteCombate*> Monges = MongesDaLuta(Mundo);
    std::vector<FMongeNoConjunto> Pedidos;
    for (const UPDSComponenteCombate* Monge : Monges)
    {
        FMongeNoConjunto Pedido;
        // Caído, no ar, preso ou finalizando não é puxado para o Conjunto (conta como fora, igual ao morto).
        const EPDSEstado E = Monge->GetEstado();
        const bool bOcupado = E == EPDSEstado::Lancado || E == EPDSEstado::Caido || E == EPDSEstado::Levantando
            || E == EPDSEstado::Tonto || E == EPDSEstado::Agarrado || E == EPDSEstado::Arremessado
            || E == EPDSEstado::Finalizando || E == EPDSEstado::Finalizado;
        Pedido.Vivo = Monge->EstaVivo() && !bOcupado;
        Pedido.ChiCheioAoPedir = Monge->TinhaChiCheioAoPedir();
        Pedido.PediuHa = Monge->GetPediuOPoderHa();
        const FVector Onde = Monge->GetOwner()->GetActorLocation();
        Pedido.X = static_cast<float>(Onde.X);
        Pedido.Y = static_cast<float>(Onde.Y);
        Pedidos.push_back(Pedido);
    }
    const APDSInimigo* OChefe = Chefe.Get();
    const bool bProtegido = OChefe && OChefe->Combate && OChefe->Combate->EstaProtegido();
    const FConjunto Conjunto = PDS::Regras::TentarConjunto(Pedidos, bProtegido);
    if (!Conjunto.Sai)
    {
        return false;
    }

    UPDSComponenteCombate* A = Monges[Conjunto.A];
    UPDSComponenteCombate* B = Conjunto.B >= 0 ? Monges[Conjunto.B] : nullptr;
    A->FazerGolpeConjunto();
    FVector Centro = A->GetOwner()->GetActorLocation();
    if (B)
    {
        B->FazerGolpeConjunto();
        Centro = (Centro + B->GetOwner()->GetActorLocation()) * 0.5f;
    }
    MostrarConjunto(*A, Conjunto.Solo, Centro);
    AoGolpeConjunto.Broadcast(A->GetOwner(), B ? B->GetOwner() : nullptr, Conjunto.Solo, Centro);
    UPDSInstanciaDoJogo::MedirPor(this, TEXT("conjuntos"));

    TWeakObjectPtr<AActor> Quem(A->GetOwner());
    TWeakObjectPtr<AActor> Parceiro(B ? B->GetOwner() : nullptr);
    FTimerHandle Timer;
    Mundo->GetTimerManager().SetTimer(Timer, FTimerDelegate::CreateWeakLambda(this, [this, Quem, Parceiro, Centro]() { ExplodirConjunto(Quem, Parceiro, Centro); }),
                                      AcertoDoConjuntoEm, false);
    return true;
}

// Só o que se vê e se ouve: quem decide é o TentarGolpeConjunto e quem acerta, o ExplodirConjunto.
void UPDSSubsistemaLuta::MostrarConjunto(const UPDSComponenteCombate& Quem, bool bSolo, const FVector& Centro)
{
    const ACharacter* Monge = Cast<ACharacter>(Quem.GetOwner());
    if (!Monge)
    {
        return;
    }
    const float MeiaAltura = Monge->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    const FVector NoChao = Centro - FVector(0.f, 0.f, MeiaAltura);
    // A coluna sobe à frente dos dois, para onde olha quem pediu, quando o bastão do Shen bate no chão.
    LugarDaColuna = FTransform(Monge->GetActorRotation(), NoChao + Monge->GetActorForwardVector() * DistanciaDaColuna);
    TWeakObjectPtr<AActor> Pediu(Quem.GetOwner());
    FTimerHandle Timer;
    GetWorld()->GetTimerManager().SetTimer(Timer, FTimerDelegate::CreateWeakLambda(this, [this, Pediu]() { ErguerColuna(Pediu); }), ColunaDoConjuntoEm, false);
    if (!bSolo || !Quem.ParceiroDeCena)
    {
        return;
    }
    FActorSpawnParameters Como;
    Como.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    const FVector AoLado = NoChao + Monge->GetActorRightVector() * DistanciaDoParceiro;
    AActor* Outro = GetWorld()->SpawnActor<AActor>(Quem.ParceiroDeCena, AoLado, Monge->GetActorRotation(), Como);
    if (!Outro)
    {
        return;
    }
    Outro->SetActorEnableCollision(false);
    Outro->SetLifeSpan(DuracaoDoConjunto);
    ParceiroDeCena = Outro;
    if (USkeletalMeshComponent* Malha = Outro->FindComponentByClass<USkeletalMeshComponent>(); Malha && Quem.MontagemDoParceiro)
    {
        Malha->PlayAnimation(Quem.MontagemDoParceiro, false);
    }
}

void UPDSSubsistemaLuta::ErguerColuna(TWeakObjectPtr<AActor> Quem)
{
    const UPDSComponenteCombate* Combate = Quem.IsValid() ? Quem->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
    if (!Combate)
    {
        return;
    }
    const FVector Onde = LugarDaColuna.GetLocation();
    if (Combate->ColunaDoConjunto)
    {
        FActorSpawnParameters Como;
        Como.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        Coluna = GetWorld()->SpawnActor<AActor>(Combate->ColunaDoConjunto, LugarDaColuna, Como);
        if (Coluna.IsValid())
        {
            // Quem a tira é o estouro; se ele não vier (a fase acabou), ela não fica.
            Coluna->SetLifeSpan(DuracaoDoConjunto);
        }
    }
    if (Combate->EfeitoDoConjunto)
    {
        UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, Combate->EfeitoDoConjunto, Onde));
    }
    if (Combate->SomDoConjunto)
    {
        UGameplayStatics::PlaySoundAtLocation(this, Combate->SomDoConjunto, Onde);
    }
}

void UPDSSubsistemaLuta::EstourarColuna(const UPDSComponenteCombate* Quem)
{
    TremerATela(TremorDoConjunto);
    if (Coluna.IsValid())
    {
        Coluna->Destroy();
    }
    if (!Quem)
    {
        return;
    }
    const FVector Onde = LugarDaColuna.GetLocation();
    if (Quem->EstouroDoConjunto)
    {
        UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, Quem->EstouroDoConjunto, Onde));
    }
    if (Quem->SomDoEstouro)
    {
        UGameplayStatics::PlaySoundAtLocation(this, Quem->SomDoEstouro, Onde);
    }
}

void UPDSSubsistemaLuta::ExplodirConjunto(TWeakObjectPtr<AActor> Quem, TWeakObjectPtr<AActor> Parceiro, FVector Centro)
{
    UWorld* Mundo = GetWorld();
    if (!Mundo)
    {
        return;
    }
    AActor* Origem = Quem.Get();
    UPDSComponenteCombate* CombateDeQuem = Origem ? Origem->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
    EstourarColuna(CombateDeQuem);
    AActor* OutroMonge = Parceiro.Get();
    UPDSComponenteCombate* CombateDoParceiro = OutroMonge ? OutroMonge->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
    TArray<APDSInimigo*> Atingidos;
    for (TActorIterator<APDSInimigo> It(Mundo); It; ++It)
    {
        if (It->Combate && It->Combate->EstaVivo() && FVector::Dist2D(It->GetActorLocation(), Centro) <= RaioDoConjunto)
        {
            Atingidos.Add(*It);
        }
    }
    for (APDSInimigo* Inimigo : Atingidos)
    {
        // A proteção do chefe só quebra com o Conjunto: ele cai de vez.
        if (Inimigo->ConjuntoAcertou(Origem))
        {
            continue;
        }
        const FAcertoResultado Resultado = Inimigo->Combate->ReceberGolpe(AcertoDoConjunto(), Origem);
        if (CombateDeQuem)
        {
            CombateDeQuem->RegistrarAcertoSemChi(Inimigo, Resultado);
        }
        // Os dois pagaram o chi: o parceiro também soma o acerto no combo e nos pontos (a morte fica com a origem).
        if (CombateDoParceiro)
        {
            CombateDoParceiro->RegistrarAcertoSemChi(Inimigo, Resultado);
        }
    }
}

void UPDSSubsistemaLuta::EncherChiDosMonges()
{
    for (UPDSComponenteCombate* Monge : MongesDaLuta(GetWorld()))
    {
        if (Monge->EstaVivo())
        {
            Monge->EncherChi();
        }
    }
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

void UPDSSubsistemaLuta::RegistrarMorto(AActor* Morto)
{
    UWorld* Mundo = GetWorld();
    if (!Morto || !Mundo)
    {
        return;
    }
    if (Mortos.ContainsByPredicate([Morto](const FPDSMortoRegistrado& Cada) { return Cada.Ator.Get() == Morto; }))
    {
        return;
    }
    FPDSMortoRegistrado Novo;
    Novo.Ator = Morto;
    Novo.RegistradoEm = Mundo->GetTimeSeconds();
    Mortos.Add(Novo);
    if (!bConferindoMortos)
    {
        // Um relógio só, para a fase inteira: sem mortos, a conferência volta logo.
        bConferindoMortos = true;
        constexpr float IntervaloDosMortos = 0.25f;     // s
        FTimerHandle Relogio;
        Mundo->GetTimerManager().SetTimer(Relogio, this, &UPDSSubsistemaLuta::ConferirMortos, IntervaloDosMortos, true);
    }
}

void UPDSSubsistemaLuta::ConferirMortos()
{
    UWorld* Mundo = GetWorld();
    Mortos.RemoveAll([](const FPDSMortoRegistrado& Cada) { return !Cada.Ator.IsValid(); });
    if (!Mundo || Mortos.Num() == 0)
    {
        return;
    }
    // A última vez que cada um apareceu na tela, pela Unreal: só a imagem conta, não a sombra. Atrás de uma
    // pilastra, depende de a Unreal ter descartado a malha (conferir no PC-86).
    const double Agora = Mundo->GetTimeSeconds();
    std::vector<PDS::Regras::FMortoNoChao> NoChao;
    NoChao.reserve(Mortos.Num());
    for (const FPDSMortoRegistrado& Cada : Mortos)
    {
        AActor* Ator = Cada.Ator.Get();
        float NaTela = -1000.f;
        TArray<UPrimitiveComponent*> Desenhaveis;
        Ator->GetComponents<UPrimitiveComponent>(Desenhaveis);
        for (const UPrimitiveComponent* Desenhavel : Desenhaveis)
        {
            NaTela = FMath::Max(NaTela, Desenhavel->GetLastRenderTimeOnScreen());
        }
        const double Visto = FMath::Max(static_cast<double>(NaTela), Cada.RegistradoEm);
        const UPDSComponenteCorpo* Corpo = Ator->FindComponentByClass<UPDSComponenteCorpo>();
        PDS::Regras::FMortoNoChao Morto;
        Morto.ForaDaTela = static_cast<float>(FMath::Max(0.0, Agora - Visto));
        Morto.Desfazendo = Corpo && Corpo->EstaSeDesfazendo();
        NoChao.push_back(Morto);
    }
    const std::vector<PDS::Regras::EDestinoDoMorto> Destinos =
        PDS::Regras::DestinoDosMortos(NoChao, UPDSInstanciaDoJogo::LimitesDeEfeitos().MortosNoChao);
    for (int32 i = 0; i < Mortos.Num(); ++i)
    {
        AActor* Ator = Mortos[i].Ator.Get();
        if (!Ator)
        {
            continue;
        }
        switch (Destinos[static_cast<size_t>(i)])
        {
        case PDS::Regras::EDestinoDoMorto::Fica:
            break;
        case PDS::Regras::EDestinoDoMorto::Some:
            Ator->Destroy();
            break;
        case PDS::Regras::EDestinoDoMorto::Desfaz:
            if (UPDSComponenteCorpo* Corpo = Ator->FindComponentByClass<UPDSComponenteCorpo>())
            {
                Corpo->Desfazer();
            }
            else
            {
                Ator->Destroy();
            }
            break;
        }
    }
}

void UPDSSubsistemaLuta::RegistrarParte(AActor* Parte)
{
    if (!Parte)
    {
        return;
    }
    const int32 Tirar = QuantosTirar(Limpar(Partes), UPDSInstanciaDoJogo::LimitesDeEfeitos().PartesNoChao);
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

void UPDSSubsistemaLuta::RegistrarPedaco(AActor* Pedaco)
{
    if (!Pedaco)
    {
        return;
    }
    const int32 Tirar = QuantosTirar(Limpar(Pedacos), FMath::Min(PedacosNoMaximo, UPDSInstanciaDoJogo::LimitesDeEfeitos().PartesNoChao + 6));
    for (int32 i = 0; i < Tirar && Pedacos.Num() > 0; ++i)
    {
        if (AActor* Velho = Pedacos[0].Get())
        {
            Velho->Destroy();
        }
        Pedacos.RemoveAt(0);
    }
    Pedacos.Add(Pedaco);
}

void UPDSSubsistemaLuta::RegistrarMancha(UDecalComponent* Mancha)
{
    if (!Mancha)
    {
        return;
    }
    const int32 Tirar = QuantosTirar(Limpar(Manchas), UPDSInstanciaDoJogo::LimitesDeEfeitos().Manchas);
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

USoundBase* UPDSSubsistemaLuta::SortearSom(const TArray<TObjectPtr<USoundBase>>& Lista)
{
    if (Lista.Num() == 0)
    {
        return nullptr;
    }
    FSorteioDaLista& Dela = SorteiosDosSons.FindOrAdd(TObjectKey<USoundBase>(Lista[0].Get()));
    const uint64 Agora = GFrameCounter;
    if (Dela.Quadro == Agora)
    {
        return nullptr;
    }
    Dela.Quadro = Agora;
    const int Indice = PDS::Regras::Sortear(Dela.Sorteio, Lista.Num(), Aleatorio);
    USoundBase* Sorteado = Lista.IsValidIndex(Indice) ? Lista[Indice].Get() : nullptr;
    if (Sorteado)
    {
        ++SonsTocados.FindOrAdd(Sorteado->GetFName());
    }
    return Sorteado;
}

bool UPDSSubsistemaLuta::PedirRosnado(const AActor& Quem)
{
    if (!PDS::Regras::PodeRosnar(Ronda, GetWorld()->GetTimeSeconds(), UltimoARosnar.Get() == &Quem, Aleatorio))
    {
        return false;
    }
    UltimoARosnar = &Quem;
    return true;
}

float UPDSSubsistemaLuta::VolumeDaPataDe(const AActor& Quem)
{
    if (!PDS::Regras::PataSoa(UltimaPata, GetWorld()->GetTimeSeconds()))
    {
        return 0.f;
    }
    int32 NoBando = 0;
    for (TActorIterator<APDSInimigo> It(GetWorld(), Quem.GetClass()); It; ++It)
    {
        const UPDSComponenteCombate* Dele = It->FindComponentByClass<UPDSComponenteCombate>();
        NoBando += Dele && Dele->EstaVivo() ? 1 : 0;
    }
    return PDS::Regras::VolumeDaPata(NoBando);
}

void UPDSSubsistemaLuta::LimparSangue()
{
    for (const TWeakObjectPtr<AActor>& Parte : Partes)
    {
        if (AActor* Ator = Parte.Get())
        {
            Ator->Destroy();
        }
    }
    Partes.Reset();
    for (const TWeakObjectPtr<AActor>& Pedaco : Pedacos)
    {
        if (AActor* Ator = Pedaco.Get())
        {
            Ator->Destroy();
        }
    }
    Pedacos.Reset();
    for (const TWeakObjectPtr<UDecalComponent>& Mancha : Manchas)
    {
        if (UDecalComponent* Decal = Mancha.Get())
        {
            // Some em pouco tempo, sem piscar (o dono do decal não é a mancha: não destruir o dono).
            Decal->SetFadeOut(0.f, 0.3f, false);
        }
    }
    Manchas.Reset();
    if (UWorld* Mundo = GetWorld())
    {
        for (TActorIterator<APawn> It(Mundo); It; ++It)
        {
            if (UPDSComponenteSangue* Sangue = It->FindComponentByClass<UPDSComponenteSangue>())
            {
                Sangue->LimparDoCorpo();
            }
        }
    }
}

// ── Legendas de som ──────────────────────────────────────────────────────────────────────

bool UPDSSubsistemaLuta::PosicaoNaTela(const FVector& Onde, float& X, bool& bNaTela) const
{
    APlayerController* Primeiro = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
    if (!Primeiro || !Primeiro->PlayerCameraManager)
    {
        return false;
    }
    int32 Largura = 0, Altura = 0;
    Primeiro->GetViewportSize(Largura, Altura);
    const FVector Camera = Primeiro->PlayerCameraManager->GetCameraLocation();
    const FRotator Olhar = Primeiro->PlayerCameraManager->GetCameraRotation();
    FVector2D NaTela;
    if (Largura > 0 && Altura > 0 && FVector::DotProduct(Onde - Camera, Olhar.Vector()) > 0.f
        && Primeiro->ProjectWorldLocationToScreen(Onde, NaTela, true))
    {
        X = static_cast<float>(NaTela.X / (Largura * 0.5) - 1.0);
        const float Y = static_cast<float>(NaTela.Y / (Altura * 0.5) - 1.0);
        bNaTela = FMath::Abs(X) <= 1.f && FMath::Abs(Y) <= 1.f;
        return true;
    }
    // Atrás da câmera: o lado pela direita dela, na proporção (bem atrás, no meio, fica no centro; o LadoNaTela
    // decide).
    const FVector Direita = FRotationMatrix(Olhar).GetUnitAxis(EAxis::Y).GetSafeNormal2D();
    X = FMath::Clamp(static_cast<float>(FVector::DotProduct((Onde - Camera).GetSafeNormal2D(), Direita)) * 2.f, -2.f, 2.f);
    bNaTela = false;
    return true;
}

void UPDSSubsistemaLuta::Legendar(FName Id, FVector Onde, bool bSoForaDaTela)
{
    if (!UPDSInstanciaDoJogo::QuerLegendasDeSom(this) || !GetWorld())
    {
        return;
    }
    if (!bLegendasLidas)
    {
        bLegendasLidas = true;
        FString Texto;
        std::vector<std::string> Erros;
        if (PDSCarregarTabela(Texto, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("LegendasDeSom.csv"))))
        {
            TabelaDeLegendas = LerLegendasDeSom(std::string(TCHAR_TO_UTF8(*Texto)), Erros);
        }
        else
        {
            Erros.push_back("não consegui ler Data/LegendasDeSom.csv: sem legendas de som");
        }
        for (const std::string& Erro : Erros)
        {
            UE_LOG(LogPunhos, Error, TEXT("LegendasDeSom.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
        }
    }
    if (TabelaDeLegendas.empty())
    {
        return; // o erro de leitura já foi registrado uma vez
    }
    const FLegendaDeSom* Legenda = AcharLegendaDeSom(TabelaDeLegendas, std::string(TCHAR_TO_UTF8(*Id.ToString())));
    if (!Legenda)
    {
        UE_LOG(LogPunhos, Warning, TEXT("Legenda de som %s não está em Data/LegendasDeSom.csv"), *Id.ToString());
        return;
    }
    float X = 0.f;
    bool bNaTela = true;
    const bool bTemCamera = PosicaoNaTela(Onde, X, bNaTela);
    if (bSoForaDaTela && bTemCamera && bNaTela)
    {
        return;
    }
    // O relógio do áudio: para na pausa (a legenda não se gasta com o jogo parado) e não é esticado pela câmera
    // lenta (ela não segura a legenda na tela).
    MostrarLegenda(Legendas, *Legenda, bTemCamera ? LadoNaTela(X) : ELadoDoSom::Centro,
        static_cast<float>(GetWorld()->GetAudioTimeSeconds()));
}

void UPDSSubsistemaLuta::LegendarPor(const UObject* Contexto, FName Id, const FVector& Onde, bool bSoForaDaTela)
{
    const UWorld* Mundo = Contexto ? Contexto->GetWorld() : nullptr;
    if (UPDSSubsistemaLuta* Luta = Mundo ? Mundo->GetSubsystem<UPDSSubsistemaLuta>() : nullptr)
    {
        Luta->Legendar(Id, Onde, bSoForaDaTela);
    }
}

TArray<FPDSLinhaDeLegenda> UPDSSubsistemaLuta::GetLegendas()
{
    TArray<FPDSLinhaDeLegenda> Saida;
    if (!GetWorld())
    {
        return Saida;
    }
    // Desligada no meio da luta: o que estava na tela some junto.
    if (!UPDSInstanciaDoJogo::QuerLegendasDeSom(this))
    {
        Legendas = FLegendas();
        return Saida;
    }
    for (const FLinhaDeLegenda& Linha : LinhasDaLegenda(Legendas, static_cast<float>(GetWorld()->GetAudioTimeSeconds())))
    {
        FPDSLinhaDeLegenda& Nova = Saida.AddDefaulted_GetRef();
        Nova.Texto = FText::FromString(UTF8_TO_TCHAR(TextoDaLegenda(Linha).c_str()));
        Nova.Lado = Linha.Lado == ELadoDoSom::Esquerda ? EPDSLadoDoSom::Esquerda
            : (Linha.Lado == ELadoDoSom::Direita ? EPDSLadoDoSom::Direita : EPDSLadoDoSom::Centro);
        Nova.Prioridade = Linha.Prioridade;
    }
    return Saida;
}

// ── Ponteiros fracos para tipos que o cabeçalho só declara ───────────────────────────────

APDSInimigo* UPDSSubsistemaLuta::GetChefe() const
{
    return Chefe.Get();
}

void UPDSSubsistemaLuta::ComecouCenaFinal(APDSInimigo* Quem)
{
    ChefeNaCena = Quem;
}

void UPDSSubsistemaLuta::TerminouCenaFinal(APDSInimigo* Quem)
{
    if (ChefeNaCena.Get() == Quem)
    {
        ChefeNaCena.Reset();
    }
}

void UPDSSubsistemaLuta::ComecouHistoria(APDSDiretorDaFase* Quem)
{
    DiretorNaHistoria = Quem;
}

void UPDSSubsistemaLuta::TerminouHistoria(APDSDiretorDaFase* Quem)
{
    if (DiretorNaHistoria.Get() == Quem)
    {
        DiretorNaHistoria.Reset();
    }
}
