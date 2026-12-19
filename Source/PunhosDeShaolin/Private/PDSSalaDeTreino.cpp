// PUNHOS DE SHAOLIN — a sala de treino (ver PDSSalaDeTreino.h).
#include "PDSSalaDeTreino.h"

#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "PDSComponenteCombate.h"
#include "PDSFase.h"
#include "PDSIds.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSLutador.h"
#include "PDSSubsistemaLuta.h"
#include "PDSTabelas.h"
#include "PunhosDeShaolin.h"

using namespace PDS::Regras;

// ── Ouvinte ──────────────────────────────────────────────────────────────────────────────

void UPDSOuvinteDoTreino::Ligar(APDSSalaDeTreino* NovaSala, UPDSComponenteCombate* NovoCombate, int32 NovoJogador)
{
    Sala = NovaSala;
    Combate = NovoCombate;
    Jogador = NovoJogador;
    NovoCombate->AoAcertar.AddDynamic(this, &UPDSOuvinteDoTreino::Acertou);
    NovoCombate->AoIniciarGolpe.AddDynamic(this, &UPDSOuvinteDoTreino::IniciouGolpe);
    NovoCombate->AoAgarrar.AddDynamic(this, &UPDSOuvinteDoTreino::Agarrou);
    NovoCombate->AoArremessar.AddDynamic(this, &UPDSOuvinteDoTreino::Arremessou);
    NovoCombate->AoEsquivar.AddDynamic(this, &UPDSOuvinteDoTreino::Esquivou);
    NovoCombate->AoFinalizar.AddDynamic(this, &UPDSOuvinteDoTreino::Finalizou);
}

void UPDSOuvinteDoTreino::Desligar()
{
    if (UPDSComponenteCombate* Dele = Combate.Get())
    {
        Dele->AoAcertar.RemoveAll(this);
        Dele->AoIniciarGolpe.RemoveAll(this);
        Dele->AoAgarrar.RemoveAll(this);
        Dele->AoArremessar.RemoveAll(this);
        Dele->AoEsquivar.RemoveAll(this);
        Dele->AoFinalizar.RemoveAll(this);
    }
    Combate.Reset();
}

void UPDSOuvinteDoTreino::Avisar(const TCHAR* Acao) const
{
    if (APDSSalaDeTreino* Dela = Sala.Get())
    {
        Dela->AvisarAcao(Jogador, Acao);
    }
}

void UPDSOuvinteDoTreino::Acertou(AActor* Alvo, float Dano, EPDSReacao Reacao, FVector Local)
{
    const UPDSComponenteCombate* Dele = Combate.Get();
    // Golpe da mão que acertou (os especiais contam quando saem; projétil e arremesso não contam).
    if (Dele && !Dele->GetGolpeDoUltimoAcerto().IsNone() && Reacao != EPDSReacao::Bloqueou)
    {
        Avisar(*Dele->GetGolpeDoUltimoAcerto().ToString());
    }
}

void UPDSOuvinteDoTreino::IniciouGolpe(FName Golpe, bool bEspecial)
{
    if (bEspecial)
    {
        Avisar(*Golpe.ToString());
    }
}

void UPDSOuvinteDoTreino::Agarrou(AActor* Preso)
{
    Avisar(TEXT("agarrar"));
}

void UPDSOuvinteDoTreino::Arremessou(AActor* Preso)
{
    Avisar(TEXT("arremessar"));
}

void UPDSOuvinteDoTreino::Esquivou(bool bPerfeita)
{
    if (bPerfeita)
    {
        Avisar(TEXT("esquiva"));
    }
}

void UPDSOuvinteDoTreino::Finalizou(AActor* Alvo, int32 Pontos)
{
    Avisar(TEXT("finalizar"));
}

// ── Sala ─────────────────────────────────────────────────────────────────────────────────

APDSSalaDeTreino::APDSSalaDeTreino()
{
    PrimaryActorTick.bCanEverTick = true;
}

void APDSSalaDeTreino::BeginPlay()
{
    Super::BeginPlay();
    const FString Caminho = FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Desafios.csv"));
    FString Texto;
    if (PDSCarregarTabela(Texto, Caminho))
    {
        std::vector<std::string> Erros;
        TodosOsDesafios = LerDesafios(std::string(TCHAR_TO_UTF8(*Texto)), Erros);
        for (const std::string& Erro : Erros)
        {
            UE_LOG(LogPunhos, Error, TEXT("Desafios.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
        }
    }
    else
    {
        UE_LOG(LogPunhos, Error, TEXT("Não consegui ler %s."), *Caminho);
    }
    DesafiosPorJogador.assign(MaximoDeJogadores, {});
    Treinos.assign(MaximoDeJogadores, FTreinoDeDesafio());
    IndiceDoDesafio.Init(-1, MaximoDeJogadores);
    if (UPDSSubsistemaLuta* Luta = GetWorld() ? GetWorld()->GetSubsystem<UPDSSubsistemaLuta>() : nullptr)
    {
        Luta->AoGolpeConjunto.AddDynamic(this, &APDSSalaDeTreino::QuandoGolpeConjunto);
    }
}

void APDSSalaDeTreino::EndPlay(const EEndPlayReason::Type Motivo)
{
    for (UPDSOuvinteDoTreino* Ouvinte : Ouvintes)
    {
        if (Ouvinte)
        {
            Ouvinte->Desligar();
        }
    }
    Ouvintes.Reset();
    if (UPDSSubsistemaLuta* Luta = GetWorld() ? GetWorld()->GetSubsystem<UPDSSubsistemaLuta>() : nullptr)
    {
        Luta->AoGolpeConjunto.RemoveAll(this);
    }
    Super::EndPlay(Motivo);
}

void APDSSalaDeTreino::QuandoGolpeConjunto(AActor* MongeA, AActor* MongeB, bool bSolo, FVector Centro)
{
    for (const UPDSOuvinteDoTreino* Ouvinte : Ouvintes)
    {
        const UPDSComponenteCombate* Combate = Ouvinte ? Ouvinte->Combate.Get() : nullptr;
        const AActor* Dono = Combate ? Combate->GetOwner() : nullptr;
        if (!Dono || (Dono != MongeA && Dono != MongeB) || Ouvinte->Jogador < 0
            || Ouvinte->Jogador >= static_cast<int32>(Treinos.size()))
        {
            continue;
        }
        // O especial de quem apertou primeiro já contou ao sair (o Conjunto veio logo depois e o cortou).
        const FTreinoDeDesafio& Treino = Treinos[static_cast<size_t>(Ouvinte->Jogador)];
        if (MesmoId(Treino.UltimaAcao, "especial") && Treino.TempoDaUltima < 1.f)
        {
            continue;
        }
        AvisarAcao(Ouvinte->Jogador, TEXT("especial"));
    }
}

bool APDSSalaDeTreino::FezTodosOsDesafios(int32 Jogador) const
{
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (!Instancia || Jogador < 0 || Jogador >= static_cast<int32>(DesafiosPorJogador.size()))
    {
        return false;
    }
    const std::vector<FDesafio>& Dele = DesafiosPorJogador[static_cast<size_t>(Jogador)];
    return !Dele.empty() && ProximoDesafio(Dele, Instancia->GetDesafiosFeitos()) < 0;
}

void APDSSalaDeTreino::LigarMonges()
{
    for (TActorIterator<APDSLutador> It(GetWorld()); It; ++It)
    {
        UPDSComponenteCombate* Combate = It->Combate;
        APlayerController* Controle = Cast<APlayerController>(It->GetController());
        if (!Combate || !Controle)
        {
            continue;
        }
        bool bJaLigado = false;
        for (const UPDSOuvinteDoTreino* Ouvinte : Ouvintes)
        {
            bJaLigado |= Ouvinte && Ouvinte->Combate.Get() == Combate;
        }
        const int32 Jogador = UGameplayStatics::GetPlayerControllerID(Controle);
        if (bJaLigado || Jogador < 0 || Jogador >= MaximoDeJogadores)
        {
            continue;
        }
        UPDSOuvinteDoTreino* Novo = NewObject<UPDSOuvinteDoTreino>(this);
        Novo->Ligar(this, Combate, Jogador);
        Ouvintes.Add(Novo);
        DesafiosPorJogador[static_cast<size_t>(Jogador)] = DesafiosDoLutador(TodosOsDesafios, std::string(TCHAR_TO_UTF8(*Combate->Lutador.ToString())));
        const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
        const int32 Proximo = Instancia ? ProximoDesafio(DesafiosPorJogador[static_cast<size_t>(Jogador)], Instancia->GetDesafiosFeitos()) : 0;
        // Quem já fez todos treina de novo a partir do primeiro (o selo é do FezTodosOsDesafios).
        EscolherDesafio(Jogador, FMath::Max(0, Proximo));
    }
}

void APDSSalaDeTreino::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    LigarMonges();
    for (int32 Jogador = 0; Jogador < static_cast<int32>(Treinos.size()); ++Jogador)
    {
        if (DesafioDe(Jogador) && AvancarDesafio(Treinos[static_cast<size_t>(Jogador)], DeltaSeconds))
        {
            AoPassoDoDesafio.Broadcast(Jogador, 0, true);
        }
    }
}

const FDesafio* APDSSalaDeTreino::DesafioDe(int32 Jogador) const
{
    if (!IndiceDoDesafio.IsValidIndex(Jogador) || Jogador >= static_cast<int32>(DesafiosPorJogador.size()))
    {
        return nullptr;
    }
    const std::vector<FDesafio>& Dele = DesafiosPorJogador[static_cast<size_t>(Jogador)];
    const int32 Indice = IndiceDoDesafio[Jogador];
    return Indice >= 0 && Indice < static_cast<int32>(Dele.size()) ? &Dele[static_cast<size_t>(Indice)] : nullptr;
}

void APDSSalaDeTreino::EscolherDesafio(int32 Jogador, int32 Indice)
{
    if (!IndiceDoDesafio.IsValidIndex(Jogador))
    {
        return;
    }
    IndiceDoDesafio[Jogador] = Indice;
    Treinos[static_cast<size_t>(Jogador)] = FTreinoDeDesafio();
    if (const FDesafio* Desafio = DesafioDe(Jogador))
    {
        AoMudarDesafio.Broadcast(Jogador, FText::FromString(UTF8_TO_TCHAR(Desafio->Nome.c_str())),
            FText::FromString(UTF8_TO_TCHAR(Desafio->Dica.c_str())), static_cast<int32>(Desafio->Passos.size()));
    }
}

void APDSSalaDeTreino::TrocarDesafio(int32 Jogador, int32 Delta)
{
    if (!IndiceDoDesafio.IsValidIndex(Jogador) || Jogador >= static_cast<int32>(DesafiosPorJogador.size()))
    {
        return;
    }
    const int32 Total = static_cast<int32>(DesafiosPorJogador[static_cast<size_t>(Jogador)].size());
    if (Total == 0)
    {
        return;
    }
    const int32 Atual = FMath::Max(0, IndiceDoDesafio[Jogador]);
    EscolherDesafio(Jogador, ((Atual + Delta) % Total + Total) % Total);
}

void APDSSalaDeTreino::AvisarAcao(int32 Jogador, const FString& Acao)
{
    const FDesafio* Desafio = DesafioDe(Jogador);
    if (!Desafio)
    {
        return;
    }
    FTreinoDeDesafio& Treino = Treinos[static_cast<size_t>(Jogador)];
    switch (AvisarAcaoDoDesafio(Treino, *Desafio, std::string(TCHAR_TO_UTF8(*Acao))))
    {
    case EResultadoDoDesafio::Avancou:
        AoPassoDoDesafio.Broadcast(Jogador, Treino.Passo, false);
        break;
    case EResultadoDoDesafio::Errou:
        AoPassoDoDesafio.Broadcast(Jogador, Treino.Passo, true);
        break;
    case EResultadoDoDesafio::Completou:
    {
        const FText Nome = FText::FromString(UTF8_TO_TCHAR(Desafio->Nome.c_str()));
        UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
        const bool bNovo = Instancia && Instancia->MarcarDesafioFeito(FName(UTF8_TO_TCHAR(Desafio->Id.c_str())));
        AoDesafioFeito.Broadcast(Jogador, Nome);
        // O próximo ainda não feito; se fez todos, segue no seguinte da lista (para treinar de novo). O "todos" só
        // sai quando o último que faltava foi feito agora, não a cada desafio refeito.
        const int32 Proximo = Instancia ? ProximoDesafio(DesafiosPorJogador[static_cast<size_t>(Jogador)], Instancia->GetDesafiosFeitos()) : -1;
        if (Proximo < 0)
        {
            if (bNovo)
            {
                AoTodosOsDesafios.Broadcast(Jogador);
            }
            TrocarDesafio(Jogador, 1);
        }
        else
        {
            EscolherDesafio(Jogador, Proximo);
        }
        break;
    }
    case EResultadoDoDesafio::Ignorado:
        break;
    }
}

TArray<FName> APDSSalaDeTreino::GetPassosDoDesafio(int32 Jogador) const
{
    TArray<FName> Passos;
    if (const FDesafio* Desafio = DesafioDe(Jogador))
    {
        for (const std::string& Passo : Desafio->Passos)
        {
            Passos.Add(FName(UTF8_TO_TCHAR(Passo.c_str())));
        }
    }
    return Passos;
}

int32 APDSSalaDeTreino::GetPassoAtual(int32 Jogador) const
{
    return DesafioDe(Jogador) ? Treinos[static_cast<size_t>(Jogador)].Passo : 0;
}

float APDSSalaDeTreino::GetJanelaQueFalta(int32 Jogador) const
{
    if (!DesafioDe(Jogador) || Treinos[static_cast<size_t>(Jogador)].Passo == 0)
    {
        return 0.f;
    }
    const FTreinoDeDesafio& Treino = Treinos[static_cast<size_t>(Jogador)];
    return FMath::Clamp(1.f - Treino.Tempo / FMath::Max(Treino.Janela, 0.01f), 0.f, 1.f);
}
