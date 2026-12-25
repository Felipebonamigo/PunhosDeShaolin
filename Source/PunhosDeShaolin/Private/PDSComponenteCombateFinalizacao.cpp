// PUNHOS DE SHAOLIN — as finalizações no componente de combate (regras em Nucleo/PDSFinalizacao.h).
//
// Quem finaliza roda o roteiro da finalização escolhida: arranca as partes do alvo na hora certa (pelo
// UPDSComponenteSangue dele, que respeita a opção de sangue), mata o alvo, liga e desliga a câmera lenta e fica livre
// no fim. Sem linha na tabela (lutador sem finalização própria), vale a finalização simples de antes.
#include "PDSComponenteCombate.h"

#include "Animation/AnimMontage.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/Actor.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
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
    const FFinalizacao* Escolhida = EscolherFinalizacao(Finalizacoes, TCHAR_TO_UTF8(*Lutador.ToString()), Comando, ChiAgora, Alvo->bChefe);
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
    if (AActor* AlvoAtor = Alvo->GetOwner())
    {
        const FVector Frente = Dono->GetActorForwardVector().GetSafeNormal2D();
        FVector Lugar = Dono->GetActorLocation() + Frente * DistanciaDoPar;
        Lugar.Z = AlvoAtor->GetActorLocation().Z;
        FHitResult Batida;
        AlvoAtor->SetActorLocation(Lugar, true, &Batida, ETeleportType::TeleportPhysics);
        if (Batida.bBlockingHit)
        {
            FVector Recuo = AlvoAtor->GetActorLocation() - Frente * DistanciaDoPar;
            Recuo.Z = Dono->GetActorLocation().Z;
            Dono->SetActorLocation(Recuo, true, nullptr, ETeleportType::TeleportPhysics);
        }
        // Parado antes do lugar pela parede, ele pode ter ficado fora da linha: volta a olhar para quem finaliza.
        Alvo->Encarar(Dono);
    }

    UAnimMontage* Minha = MontagemFinalizar;
    UAnimMontage* DoAlvo = nullptr;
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
    for (const FEventoDaFinalizacao& Evento : AvancarRoteiro(Roteiro, DeltaTime))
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
