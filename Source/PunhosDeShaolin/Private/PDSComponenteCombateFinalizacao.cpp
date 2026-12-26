// PUNHOS DE SHAOLIN — as finalizações no componente de combate (regras em Nucleo/PDSFinalizacao.h).
//
// Quem finaliza roda o roteiro da finalização escolhida: arranca as partes do alvo na hora certa (pelo
// UPDSComponenteSangue dele, que respeita a opção de sangue), mata o alvo, liga e desliga a câmera lenta e fica livre
// no fim. Sem linha na tabela (lutador sem finalização própria), vale a finalização simples de antes.
#include "PDSComponenteCombate.h"

#include "Animation/AnimMontage.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Camera/PlayerCameraManager.h"
#include "GameFramework/Character.h"
#include "GameFramework/Pawn.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Actor.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "PDSArmadilhaDoCenario.h"
#include "PDSComponenteSangue.h"
#include "PDSComponenteSom.h"
#include "PDSInimigo.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSSubsistemaLuta.h"
#include "PDSTabelas.h"
#include "PunhosDeShaolin.h"

using namespace PDS::Regras;

namespace
{
// cm entre quem finaliza e o alvo: as animações em par são feitas com esta distância.
constexpr float DistanciaDoPar = 100.f;
// O peso de cada golpe do roteiro: a tela treme mais quanto mais coisa sai junto (A Montanha que Cai leva tudo de uma vez).
constexpr float TremorPorParte = 0.25f;
constexpr float CongelaNaFinalizacao = 0.07f;
// No cenário: a que distância do ponto o monge para (o par fica entre ele e a armadilha).
constexpr float AfastamentoDoLugar = 235.f;
constexpr float VisNoLugar = 0.75f;         // seno do ângulo com a câmera, no mínimo

// O lugar de um lutador de pé neste ponto do plano: com o pé no chão que houver ali.
FVector DePeEm(const AActor& Ator, const FVector& Onde)
{
    const ACharacter* Personagem = Cast<ACharacter>(&Ator);
    const float Meia = Personagem && Personagem->GetCapsuleComponent() ? Personagem->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() : 90.f;
    FHitResult Chao;
    FCollisionQueryParams Parametros(SCENE_QUERY_STAT(PDSLugar), false, &Ator);
    if (Ator.GetWorld()->LineTraceSingleByObjectType(Chao, Onde + FVector(0.f, 0.f, Meia), Onde - FVector(0.f, 0.f, Meia + 120.f),
            FCollisionObjectQueryParams(ECC_WorldStatic), Parametros))
    {
        return FVector(Onde.X, Onde.Y, Chao.ImpactPoint.Z + Meia + 2.f);
    }
    return Onde;
}
} // namespace

bool UPDSComponenteCombate::RecarregarFinalizacoes()
{
    Finalizacoes.clear();
    const FString Caminho = FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Finalizacoes.csv"));
    FString Texto;
    if (!PDSCarregarTabela(Texto, Caminho))
    {
        UE_LOG(LogPunhos, Error, TEXT("Não consegui ler %s: as finalizações ficam a simples."), *Caminho);
        return false;
    }
    std::vector<std::string> Erros;
    const std::vector<FFinalizacao> Lidas = LerFinalizacoes(std::string(TCHAR_TO_UTF8(*Texto)), Erros);
    for (const std::string& Erro : Erros)
    {
        UE_LOG(LogPunhos, Error, TEXT("Finalizacoes.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }
    // Guarda todas: o lutador pode ser trocado depois do BeginPlay (escolha de monge); a escolha filtra por ele.
    Finalizacoes = Lidas;
    return Erros.empty();
}

EComandoDeFinalizacao UPDSComponenteCombate::ComandoContra(const UPDSComponenteCombate* Alvo, bool bEspecial) const
{
    const AActor* Dono = GetOwner();
    const AActor* AlvoAtor = Alvo ? Alvo->GetOwner() : nullptr;
    float Cosseno = 0.f;
    const float Forca = FMath::Min(1.f, static_cast<float>(Mira.Size2D()));
    if (Dono && AlvoAtor && Forca > 0.f)
    {
        const FVector ParaOAlvo = (AlvoAtor->GetActorLocation() - Dono->GetActorLocation()).GetSafeNormal2D();
        Cosseno = static_cast<float>(FVector::DotProduct(Mira.GetSafeNormal2D(), ParaOAlvo));
    }
    return ComandoPelaMira(Cosseno, Forca, bEspecial);
}

bool UPDSComponenteCombate::TentarFinalizacaoDeChi()
{
    UPDSComponenteCombate* Alvo = AcharQuemAgarrar();
    if (!Alvo || Alvo->GetEstado() != EPDSEstado::Tonto)
    {
        return false;
    }
    const int ChiAgora = bChiInfinito ? ChiMaximo : Combo.Chi;
    if (!EscolherFinalizacao(Finalizacoes, TCHAR_TO_UTF8(*Lutador.ToString()), EComandoDeFinalizacao::Especial, ChiAgora, Alvo->bChefe))
    {
        return false;
    }
    // Como no agarrão: a arma na mão cai no chão (a animação em par é de mão vazia).
    if (TemArma())
    {
        SoltarArma();
    }
    Finalizar(Alvo, EComandoDeFinalizacao::Especial);
    return true;
}

void UPDSComponenteCombate::Finalizar(UPDSComponenteCombate* Alvo, EComandoDeFinalizacao Comando)
{
    AActor* Dono = GetOwner();
    if (!Alvo || !Dono)
    {
        return;
    }
    // A Grão-Presa tem a cena dela (Data/GolpesFinais.csv): entra no lugar da finalização do monge.
    if (Alvo->bChefe)
    {
        APDSInimigo* ChefeTonto = Cast<APDSInimigo>(Alvo->GetOwner());
        if (ChefeTonto && ChefeTonto->FinalizarComCena(Dono))
        {
            // A cena conta como a finalização: os pontos dela vão para quem agarrou (o diretor não paga o finalizado).
            const int32 GanhoDaCena = Lado == EPDSLado::Jogador ? Finalizou(Combo, Alvo->Pontos) : 0;
            AoFinalizar.Broadcast(Alvo->GetOwner(), GanhoDaCena);
            return;
        }
    }
    const int ChiAgora = bChiInfinito ? ChiMaximo : Combo.Chi;
    const FFinalizacao* Escolhida = nullptr;
    APDSArmadilhaDoCenario* Lugar = AcharLugarDaFinalizacao(*Alvo, Comando, Escolhida);
    if (!Lugar)
    {
        Escolhida = EscolherFinalizacao(Finalizacoes, TCHAR_TO_UTF8(*Lutador.ToString()), Comando, ChiAgora, Alvo->bChefe);
    }
    if (!Escolhida && Comando == EComandoDeFinalizacao::Especial)
    {
        return;
    }

    InterromperGolpe();
    Encarar(Alvo->GetOwner());
    MudarEstado(EPDSEstado::Finalizando);
    RegistrarEstilo(EAcaoDeEstilo::Finalizacao);
    if (UCharacterMovementComponent* Movimento = GetMovimento())
    {
        Movimento->StopMovementImmediately();
    }
    Alvo->SerFinalizado(this);
    // As duas cápsulas deixam de se empurrar já (o contato da animação em par fica a menos de 80 cm).
    AtualizarAtravessar();
    Alvo->AtualizarAtravessar();
    // As duas montagens são um par: o alvo fica a 1 m, de frente. Com varredura: perto de parede ou pilar ele para no
    // muro, e quem finaliza recua para manter o metro, em vez de o alvo entrar na parede ou cair da beirada.
    LugarDaFinalizacao = Lugar;
    if (Lugar)
    {
        ComecarNoLugar(*Alvo, *Lugar);
    }
    else if (AActor* AlvoAtor = Alvo->GetOwner())
    {
        const FVector Frente = Dono->GetActorForwardVector().GetSafeNormal2D();
        FVector NoMetro = Dono->GetActorLocation() + Frente * DistanciaDoPar;
        NoMetro.Z = AlvoAtor->GetActorLocation().Z;
        FHitResult Batida;
        AlvoAtor->SetActorLocation(NoMetro, true, &Batida, ETeleportType::TeleportPhysics);
        if (Batida.bBlockingHit)
        {
            FVector Recuo = AlvoAtor->GetActorLocation() - Frente * DistanciaDoPar;
            Recuo.Z = Dono->GetActorLocation().Z;
            Dono->SetActorLocation(Recuo, true, nullptr, ETeleportType::TeleportPhysics);
        }
        // Parado antes do lugar pela parede, ele pode ter ficado fora da linha: volta a olhar para quem finaliza.
        Alvo->Encarar(Dono);
    }

    // No cenário sem animação própria, o par é o do agarrão até soltar e o do arremesso depois (AvancarNoLugar).
    UAnimMontage* Minha = Lugar ? nullptr : MontagemFinalizar.Get();
    UAnimMontage* DoAlvo = nullptr;
    if (Lugar)
    {
        TocarUmaVez(MontagemAgarrar);
        Alvo->TocarUmaVez(Alvo->MontagemAgarrado);
    }
    if (Escolhida)
    {
        if (const TObjectPtr<UAnimMontage>* Achada = MontagensDasFinalizacoes.Find(FName(UTF8_TO_TCHAR(Escolhida->Id.c_str()))))
        {
            Minha = *Achada ? Achada->Get() : Minha;
        }
        if (const TObjectPtr<UAnimMontage>* Achada = Alvo->MontagensAoSerFinalizado.Find(FName(UTF8_TO_TCHAR(Escolhida->Chave.c_str()))))
        {
            DoAlvo = Achada->Get();
        }
    }
    // A tabela manda no tempo do par (o roteiro corta e mata pela Duracao): as montagens se esticam para caber nela.
    // Muito diferente, avisa: o certo é ajustar a tabela à animação (PC-12).
    const float Duracao = Escolhida ? Escolhida->Duracao : 0.f;
    for (UAnimMontage* Montagem : { Minha, DoAlvo })
    {
        if (Montagem && Duracao > 0.f && FMath::Abs(Montagem->GetPlayLength() - Duracao) > 0.1f * Duracao)
        {
            UE_LOG(LogPunhos, Warning, TEXT("A montagem %s dura %.2f s e a finalização %s, %.2f s: ajustar a Duracao na Finalizacoes.csv."),
                *Montagem->GetName(), Montagem->GetPlayLength(), UTF8_TO_TCHAR(Escolhida->Id.c_str()), Duracao);
        }
    }
    if (Minha)
    {
        TocarMontagem(Minha, Duracao > 0.f ? Duracao : Minha->GetPlayLength());
    }
    if (DoAlvo)
    {
        Alvo->TocarMontagem(DoAlvo, Duracao > 0.f ? Duracao : DoAlvo->GetPlayLength());
    }

    // O roteiro manda: partes, morte, câmera lenta e fim.
    bComRoteiro = Escolhida != nullptr;
    AlvoDaFinalizacao = Alvo;
    Alvo->bMorteNoRoteiro = bComRoteiro;
    Alvo->NaturezaDaFinalizacao = Escolhida ? Escolhida->Natureza : ENatureza::Corte;
    if (Escolhida)
    {
        Roteiro = ComecarRoteiro(*Escolhida);
    }

    int32 Ganho = 0;
    if (Lado == EPDSLado::Jogador)
    {
        Ganho = Escolhida ? FinalizouCom(Combo, Alvo->Pontos, *Escolhida) : Finalizou(Combo, Alvo->Pontos);
    }
    const FName Id = Escolhida ? FName(UTF8_TO_TCHAR(Escolhida->Id.c_str())) : FName(TEXT("simples"));
    const FText Nome = Escolhida ? FText::FromString(UTF8_TO_TCHAR(Escolhida->Nome.c_str())) : FText::GetEmpty();
    AoComecarFinalizacao.Broadcast(Alvo->GetOwner(), Id, Nome);
    if (UPDSSubsistemaLuta* Luta = GetWorld() ? GetWorld()->GetSubsystem<UPDSSubsistemaLuta>() : nullptr)
    {
        // O nome dela na tela (WBP_Luta); a finalização simples não tem nome.
        if (Nome.IsEmpty())
        {
            Luta->AnunciarFixo(EPDSAnuncio::Finalizacao, Alvo->GetOwner());
        }
        else
        {
            Luta->Anunciar(EPDSAnuncio::Finalizacao, Nome, Alvo->GetOwner());
        }
        Luta->Clarear(EPDSClarao::Finalizacao);
    }
    AoFinalizar.Broadcast(Alvo->GetOwner(), Ganho);
}

AActor* UPDSComponenteCombate::GetAlvoDaFinalizacao() const
{
    const UPDSComponenteCombate* Alvo = Estado == EPDSEstado::Finalizando && bComRoteiro ? AlvoDaFinalizacao.Get() : nullptr;
    return Alvo ? Alvo->GetOwner() : nullptr;
}

void UPDSComponenteCombate::AvancarFinalizacao(float DeltaTime)
{
    UPDSComponenteCombate* Alvo = AlvoDaFinalizacao.Get();
    int32 Levou = 0;        // o que o golpe deste instante tirou do alvo: partes e a vida
    bool bFinal = false;
    const std::vector<FEventoDaFinalizacao> Eventos = AvancarRoteiro(Roteiro, DeltaTime);
    AvancarNoLugar();
    for (const FEventoDaFinalizacao& Evento : Eventos)
    {
        switch (Evento.Tipo)
        {
        case EEventoDaFinalizacao::Corte:
            ++Levou;
            if (Alvo && Alvo->GetOwner() && GetOwner())
            {
                if (UPDSComponenteSangue* Sangue = Alvo->GetOwner()->FindComponentByClass<UPDSComponenteSangue>())
                {
                    const FVector Direcao = (Alvo->GetOwner()->GetActorLocation() - GetOwner()->GetActorLocation()).GetSafeNormal2D();
                    Sangue->ArrancarNoRoteiro(Evento.Parte, Direcao);
                }
                // O golpe soa também com o sangue desligado.
                if (UPDSComponenteSom* Som = Alvo->GetOwner()->FindComponentByClass<UPDSComponenteSom>())
                {
                    Som->TocarCorte();
                }
            }
            break;
        case EEventoDaFinalizacao::Morte:
            ++Levou;
            bFinal = true;
            if (Alvo && Alvo->GetEstado() == EPDSEstado::Finalizado)
            {
                Alvo->MorrerNaFinalizacao();
                if (APDSArmadilhaDoCenario* Lugar = LugarDaFinalizacao.Get())
                {
                    Lugar->ReceberFinalizado(*Alvo->GetOwner());
                }
            }
            break;
        case EEventoDaFinalizacao::ComecarLenta:
            LigarCameraLenta(true);
            break;
        case EEventoDaFinalizacao::TerminarLenta:
            LigarCameraLenta(false);
            break;
        case EEventoDaFinalizacao::Fim:
            bComRoteiro = false;
            AlvoDaFinalizacao.Reset();
            LugarDaFinalizacao.Reset();
            LigarCameraLenta(false);
            MudarEstado(EPDSEstado::Livre);
            AoTerminarFinalizacao.Broadcast();
            return;
        }
    }
    if (Levou > 0)
    {
        TremerCamera(1.f + TremorPorParte * (Levou - 1));
        AoGolpeDaFinalizacao.Broadcast(bFinal);
        // Na câmera lenta o golpe já se vê: a congelada é dos outros.
        if (!bCameraLentaLigada)
        {
            Congelar(CongelaNaFinalizacao);
            if (Alvo)
            {
                Alvo->Congelar(CongelaNaFinalizacao);
            }
        }
    }
}

// ── Usando o cenário ─────────────────────────────────────────────────────────────────────
APDSArmadilhaDoCenario* UPDSComponenteCombate::AcharLugarDaFinalizacao(const UPDSComponenteCombate& Alvo, EComandoDeFinalizacao Comando,
    const FFinalizacao*& Saida) const
{
    UWorld* Mundo = GetWorld();
    if (!Mundo || !Alvo.GetOwner() || Lado != EPDSLado::Jogador)
    {
        return nullptr;
    }
    const std::string Quem = TCHAR_TO_UTF8(*Lutador.ToString());
    APDSArmadilhaDoCenario* Melhor = nullptr;
    float MelhorDistancia = AlcanceDoLugar;
    for (TActorIterator<APDSArmadilhaDoCenario> It(Mundo); It; ++It)
    {
        const FArmadilha* DadosDela = It->GetDados();
        const float Distancia = It->DistanciaDaBeira(Alvo.GetOwner()->GetActorLocation());
        const FFinalizacao* Linha = DadosDela && Distancia <= MelhorDistancia ? EscolherNoLugar(Finalizacoes, Quem, Comando, DadosDela->Id, Alvo.bChefe) : nullptr;
        if (Linha)
        {
            Melhor = *It;
            MelhorDistancia = Distancia;
            Saida = Linha;
        }
    }
    return Melhor;
}

bool UPDSComponenteCombate::TemLugarParaFinalizar() const
{
    if (!GetWorld() || !GetOwner() || bChefe)
    {
        return false;
    }
    for (TActorIterator<APDSArmadilhaDoCenario> It(GetWorld()); It; ++It)
    {
        const FArmadilha* DadosDela = It->GetDados();
        if (DadosDela && It->DistanciaDaBeira(GetOwner()->GetActorLocation()) <= AlcanceDoLugar
            && EscolherNoLugar(Finalizacoes, "todos", EComandoDeFinalizacao::Agarrar, DadosDela->Id, false))
        {
            return true;
        }
    }
    return false;
}

void UPDSComponenteCombate::ComecarNoLugar(UPDSComponenteCombate& Alvo, APDSArmadilhaDoCenario& Lugar)
{
    AActor* Dono = GetOwner();
    AActor* Outro = Alvo.GetOwner();
    PontoNoLugar = Lugar.GetActorTransform().TransformPosition(Lugar.PontoDaFinalizacao);
    // O monge para do lado de onde os dois vieram: a armadilha da beira tem a mata atrás.
    FVector Para = PontoNoLugar - (Dono->GetActorLocation() + Outro->GetActorLocation()) * 0.5f;
    Para = Para.GetSafeNormal2D();
    if (Para.IsNearlyZero())
    {
        Para = Dono->GetActorForwardVector().GetSafeNormal2D();
    }
    // Quem finaliza de costas para a câmera tapa tudo: na beira do cenário, os dois chegam de viés.
    if (const APlayerCameraManager* Camera = UGameplayStatics::GetPlayerCameraManager(this, 0))
    {
        const FRotator Olhar(0.f, Camera->GetCameraRotation().Yaw, 0.f);
        const FVector Fundo = Olhar.Vector();
        const FVector Direita = FRotationMatrix(Olhar).GetUnitAxis(EAxis::Y);
        const float DeLado = FVector::DotProduct(Para, Direita);
        if (FMath::Abs(DeLado) < VisNoLugar)
        {
            const float Sentido = FVector::DotProduct(Para, Fundo) < 0.f ? -1.f : 1.f;
            Para = Direita * (DeLado < 0.f ? -VisNoLugar : VisNoLugar) + Fundo * Sentido * FMath::Sqrt(1.f - VisNoLugar * VisNoLugar);
        }
    }
    const FVector Meu(PontoNoLugar.X - Para.X * AfastamentoDoLugar, PontoNoLugar.Y - Para.Y * AfastamentoDoLugar, Dono->GetActorLocation().Z);
    const FVector Dele(Meu.X + Para.X * DistanciaDoAgarrao, Meu.Y + Para.Y * DistanciaDoAgarrao, Outro->GetActorLocation().Z);
    EuNoComeco = Dono->GetActorTransform();
    EleNoComeco = Outro->GetActorTransform();
    EuNoLugar = FTransform(FRotator(0.f, Para.Rotation().Yaw, 0.f), DePeEm(*Dono, Meu));
    EleNoLugar = FTransform(FRotator(0.f, Para.Rotation().Yaw + 180.f, 0.f), DePeEm(*Outro, Dele));
    bSoltouNoLugar = false;
    // Quem é levado não anda nem cai por conta própria.
    if (UCharacterMovementComponent* Movimento = Alvo.GetMovimento())
    {
        Movimento->DisableMovement();
    }
}

void UPDSComponenteCombate::AvancarNoLugar()
{
    AActor* Dono = GetOwner();
    UPDSComponenteCombate* Alvo = AlvoDaFinalizacao.Get();
    AActor* Outro = Alvo ? Alvo->GetOwner() : nullptr;
    if (!LugarDaFinalizacao.IsValid() || !Dono || !Outro || Alvo->Estado != EPDSEstado::Finalizado)
    {
        return;
    }
    const FPassoNoLugar Passo = PassoNoLugar(Roteiro.Finalizacao, Roteiro.Tempo);
    if (Passo.Arrasto < 1.f || !bSoltouNoLugar)
    {
        const FVector Eu = FMath::Lerp(EuNoComeco.GetLocation(), EuNoLugar.GetLocation(), Passo.Arrasto);
        Dono->SetActorLocationAndRotation(DePeEm(*Dono, Eu), FQuat::Slerp(EuNoComeco.GetRotation(), EuNoLugar.GetRotation(), Passo.Arrasto));
    }
    if (Passo.Voo <= 0.f)
    {
        const FVector Ele = FMath::Lerp(EleNoComeco.GetLocation(), EleNoLugar.GetLocation(), Passo.Arrasto);
        Outro->SetActorLocationAndRotation(DePeEm(*Outro, Ele), FQuat::Slerp(EleNoComeco.GetRotation(), EleNoLugar.GetRotation(), Passo.Arrasto));
        return;
    }
    if (!bSoltouNoLugar)
    {
        bSoltouNoLugar = true;
        TocarUmaVez(MontagemArremessar);
        Alvo->TocarUmaVez(Alvo->MontagemArremessado);
    }
    const FVector NoAr = FMath::Lerp(EleNoLugar.GetLocation(), PontoNoLugar, Passo.Voo) + FVector(0.f, 0.f, Passo.Altura);
    Outro->SetActorLocationAndRotation(NoAr, FRotator(LugarDaFinalizacao->DeitaNaFinalizacao * Passo.Voo, EleNoLugar.Rotator().Yaw, 0.f));
}

void UPDSComponenteCombate::LigarCameraLenta(bool bLigar)
{
    if (bLigar == bCameraLentaLigada)
    {
        return;
    }
    bCameraLentaLigada = bLigar;
    // O som (silêncio curto) e a câmera ouvem o momento, mesmo com a câmera lenta desligada nas opções.
    AoCameraLentaDaFinalizacao.Broadcast(bLigar);
    if (!bLigar && OutroComCameraLenta())
    {
        return;
    }
    // Com a câmera lenta desligada nas opções, o estado anda igual, só o mundo não fica lento.
    const bool bLenta = bLigar && UPDSInstanciaDoJogo::CameraLentaPermitida(this);
    UGameplayStatics::SetGlobalTimeDilation(this, bLenta ? EscalaDaCameraLenta : 1.f);
}

bool UPDSComponenteCombate::OutroComCameraLenta() const
{
    UWorld* Mundo = GetWorld();
    if (!Mundo)
    {
        return false;
    }
    for (TActorIterator<APawn> It(Mundo); It; ++It)
    {
        const UPDSComponenteCombate* Outro = It->FindComponentByClass<UPDSComponenteCombate>();
        if (Outro && Outro != this && Outro->bCameraLentaLigada)
        {
            return true;
        }
    }
    return false;
}

bool UPDSComponenteCombate::AlgumaCameraLentaDeLutador(const UWorld* Mundo)
{
    if (!Mundo)
    {
        return false;
    }
    for (TActorIterator<APawn> It(const_cast<UWorld*>(Mundo)); It; ++It)
    {
        const UPDSComponenteCombate* Combate = It->FindComponentByClass<UPDSComponenteCombate>();
        if (Combate && (Combate->bCameraLentaLigada || Combate->bLentaDaEsquiva))
        {
            return true;
        }
    }
    return false;
}

void UPDSComponenteCombate::EndPlay(const EEndPlayReason::Type Motivo)
{
    // Nunca deixar o mundo lento para trás.
    LigarCameraLenta(false);
    if (bLentaDaEsquiva)
    {
        bLentaDaEsquiva = false;
        UGameplayStatics::SetGlobalTimeDilation(this, 1.f);
    }
    Super::EndPlay(Motivo);
}
