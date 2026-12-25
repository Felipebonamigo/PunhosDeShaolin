// PUNHOS DE SHAOLIN — o lutador do jogador. Ver PDSLutador.h.
#include "PDSLutador.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/PrimitiveComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "InputTriggers.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputActionValue.h"
#include "Math/RotationMatrix.h"
#include "Kismet/GameplayStatics.h"
#include "PDSComponenteCombate.h"
#include "PDSControleDoJogador.h"
#include "PDSComponenteSangue.h"
#include "PDSComponenteSom.h"
#include "PDSComponenteCorpo.h"
#include "PDSComponenteRastro.h"
#include "MotionWarpingComponent.h"
#include "PhysicsEngine/PhysicalAnimationComponent.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSModoDeLuta.h"
#include "PDSSubsistemaLuta.h"
#include "PunhosDeShaolin.h"
#include "Camera/PlayerCameraManager.h"
#include "EngineUtils.h"
#include "PDSDiretorDaFase.h"

// Só o que a troca de botões usa (o resto do arquivo não abre o namespace do núcleo).
using PDS::Regras::EBotaoDoJogo;
using PDS::Regras::EPerfilDeTeclas;
using PDS::Regras::FTeclas;
using PDS::Regras::FTeclasDoPerfil;
using PDS::Regras::FTeclasFixasDoPerfil;
using PDS::Regras::NumeroDeBotoes;
using PDS::Regras::TeclaComoBotao;

APDSLutador::APDSLutador()
{
    PrimaryActorTick.bCanEverTick = false;

    GetCapsuleComponent()->InitCapsuleSize(35.f, 90.f);

    // O corpo vira para onde anda; a câmera não segue a rotação do controle.
    bUseControllerRotationYaw = false;
    bUseControllerRotationPitch = false;
    bUseControllerRotationRoll = false;
    UCharacterMovementComponent* Movimento = GetCharacterMovement();
    Movimento->bOrientRotationToMovement = true;
    Movimento->RotationRate = FRotator(0.f, 900.f, 0.f);
    Movimento->MaxWalkSpeed = 450.f;
    Movimento->BrakingDecelerationWalking = 2400.f;
    Movimento->BrakingFrictionFactor = 1.f;
    Movimento->JumpZVelocity = 700.f;
    Movimento->AirControl = 0.35f;

    // Câmera do gênero: alta e afastada, olhando a arena de lado e de cima, em rotação fixa no mundo.
    BracoDaCamera = CreateDefaultSubobject<USpringArmComponent>(TEXT("BracoDaCamera"));
    BracoDaCamera->SetupAttachment(RootComponent);
    BracoDaCamera->SetUsingAbsoluteRotation(true);
    BracoDaCamera->SetRelativeRotation(FRotator(-28.f, -90.f, 0.f));
    BracoDaCamera->TargetArmLength = 900.f;
    BracoDaCamera->bDoCollisionTest = false;
    BracoDaCamera->bEnableCameraLag = true;
    BracoDaCamera->CameraLagSpeed = 6.f;

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(BracoDaCamera, USpringArmComponent::SocketName);
    Camera->bUsePawnControlRotation = false;
    Camera->SetFieldOfView(55.f);

    Combate = CreateDefaultSubobject<UPDSComponenteCombate>(TEXT("Combate"));
    Sangue = CreateDefaultSubobject<UPDSComponenteSangue>(TEXT("Sangue"));
    Som = CreateDefaultSubobject<UPDSComponenteSom>(TEXT("Som"));
    Corpo = CreateDefaultSubobject<UPDSComponenteCorpo>(TEXT("Corpo"));
    Rastro = CreateDefaultSubobject<UPDSComponenteRastro>(TEXT("Rastro"));
    AjusteDoGolpe = CreateDefaultSubobject<UMotionWarpingComponent>(TEXT("AjusteDoGolpe"));
    AnimacaoFisica = CreateDefaultSubobject<UPhysicalAnimationComponent>(TEXT("AnimacaoFisica"));
}

void APDSLutador::AplicarTabela()
{
    const UWorld* Mundo = GetWorld();
    const UPDSSubsistemaLuta* Luta = Mundo ? Mundo->GetSubsystem<UPDSSubsistemaLuta>() : nullptr;
    const PDS::Regras::FLutador* Linha = Luta ? Luta->AcharLutador(Combate->Lutador) : nullptr;
    if (!Linha)
    {
        UE_LOG(LogPunhos, Error, TEXT("%s: o lutador '%s' não está em Data/Lutadores.csv; fica com a vida de fábrica."),
            *GetName(), *Combate->Lutador.ToString());
        return;
    }
    Combate->VidaMaxima = Linha->Vida;
}

void APDSLutador::BeginPlay()
{
    // A tabela vem antes do BeginPlay do componente, que enche a vida.
    AplicarTabela();
    Super::BeginPlay();
    // A luz dos lutadores do mapa (canal 1) pega só no corpo e no que ele carrega: de noite, o vulto se lê contra o pátio sem
    // clarear o pátio junto.
    ForEachComponent<UPrimitiveComponent>(false, [](UPrimitiveComponent* Peca)
    {
        Peca->SetLightingChannels(Peca->LightingChannels.bChannel0, true, Peca->LightingChannels.bChannel2);
    });
}

void APDSLutador::NotifyControllerChanged()
{
    Super::NotifyControllerChanged();
    // Aqui e não no BeginPlay: o lutador que o modo de jogo faz nascer só ganha o controle depois do BeginPlay.
    LigarMapas();
    // Todos, e não só este: quando chega o segundo, o primeiro também passa a usar a cor dele.
    for (APDSLutador* Monge : TActorRange<APDSLutador>(GetWorld()))
    {
        Monge->PintarNaCorDoJogador();
    }
    if (UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this))
    {
        Instancia->AoMudarOpcoes.AddUniqueDynamic(this, &APDSLutador::PintarNaCorDoJogador);
    }
}

void APDSLutador::PintarNaCorDoJogador()
{
    APlayerController* Controle = Cast<APlayerController>(GetController());
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (!Controle || !Instancia)
    {
        return;
    }
    // Quem joga sozinho fica com as cores do traje: a do jogador só serve para cada um se achar entre os outros.
    int32 Monges = 0;
    for (const APDSLutador* Monge : TActorRange<APDSLutador>(GetWorld()))
    {
        Monges += Monge->IsPlayerControlled() ? 1 : 0;
    }
    FLinearColor Cor = Instancia->GetCorDoJogador(UGameplayStatics::GetPlayerControllerID(Controle));
    Cor.A = Monges > 1 ? 1.f : 0.f;
    ForEachComponent<UPrimitiveComponent>(false, [&Cor](UPrimitiveComponent* Peca)
    {
        Peca->SetVectorParameterForCustomPrimitiveData(TEXT("CorDoJogador"), FVector4(Cor));
    });
}

void APDSLutador::FellOutOfWorld(const UDamageType& TipoDoDano)
{
    TActorIterator<APDSDiretorDaFase> Diretor(GetWorld());
    if (Diretor)
    {
        Diretor->TrazerDeVolta(this);
        return;
    }
    Super::FellOutOfWorld(TipoDoDano);
}

void APDSLutador::UnPossessed()
{
    // Antes do Super, que solta o controle: as cópias do mapa são deste lutador e não podem ficar no jogador local
    // (o monge que renasce ligaria as dele por cima, e a tecla antiga continuaria valendo).
    DesligarMapas();
    Super::UnPossessed();
}

void APDSLutador::DesligarMapas()
{
    const APlayerController* Controle = Cast<APlayerController>(GetController());
    UEnhancedInputLocalPlayerSubsystem* Subsistema = Controle && Controle->GetLocalPlayer()
        ? ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(Controle->GetLocalPlayer()) : nullptr;
    if (!Subsistema)
    {
        return;
    }
    for (UInputMappingContext* Mapa : { MapaDeControles.Get(), MapaDasSetas.Get(), MapaDoWasd.Get() })
    {
        if (Mapa) { Subsistema->RemoveMappingContext(Mapa); }
    }
    for (UInputMappingContext* Mapa : MapasLigados)
    {
        if (Mapa) { Subsistema->RemoveMappingContext(Mapa); }
    }
    MapasLigados.Reset();
}

void APDSLutador::AnotarPadroesEm(UPDSInstanciaDoJogo* Instancia) const
{
    // O padrão de cada perfil sai dos assets (a tela de opções mostra a tecla certa mesmo sem nada trocado).
    AnotarPadroes(Instancia, MapaDeControles, EPerfilDeTeclas::Controle, false);
    AnotarPadroes(Instancia, MapaDeControles, EPerfilDeTeclas::Teclado, false);
    AnotarPadroes(Instancia, MapaDasSetas, EPerfilDeTeclas::Setas, false);
    AnotarPadroes(Instancia, MapaDoWasd, EPerfilDeTeclas::Wasd, true);
}

void APDSLutador::LigarMapas()
{
    const APlayerController* Controle = Cast<APlayerController>(GetController());
    UEnhancedInputLocalPlayerSubsystem* Subsistema = Controle && Controle->GetLocalPlayer()
        ? ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(Controle->GetLocalPlayer()) : nullptr;
    if (!Subsistema)
    {
        return;
    }
    DesligarMapas();
    UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (Instancia)
    {
        AnotarPadroesEm(Instancia);
    }
    const bool bDividido = Instancia && Instancia->TecladoDividido() && MapaDasSetas && MapaDoWasd;
    const int32 Indice = UGameplayStatics::GetPlayerControllerID(const_cast<APlayerController*>(Controle));
    if (!bDividido)
    {
        if (UInputMappingContext* Mapa = MapaComTeclas(MapaDeControles, false, true, EPerfilDeTeclas::Controle))
        {
            Subsistema->AddMappingContext(Mapa, 0);
            MapasLigados.Add(Mapa);
        }
        else
        {
            // Sem isto o monge fica parado sem dizer por quê: falta pôr o IMC_Luta no Mapa De Controles do BP.
            UE_LOG(LogPunhos, Warning, TEXT("%s sem Mapa De Controles: os botões não chegam ao monge."), *GetName());
        }
        return;
    }
    // Teclado dividido: o 1 fica com as setas e repassa o WASD; o 2 não recebe nada direto (o teclado é do 1).
    if (Indice == 0)
    {
        UInputMappingContext* Setas = MapaComTeclas(MapaDasSetas, false, false, EPerfilDeTeclas::Setas);
        UInputMappingContext* Wasd = MapaComTeclas(MapaDoWasd, true, false, EPerfilDeTeclas::Wasd);
        Subsistema->AddMappingContext(Setas, 0);
        Subsistema->AddMappingContext(Wasd, 0);
        MapasLigados.Add(Setas);
        MapasLigados.Add(Wasd);
    }
}

void APDSLutador::VestirTraje(FName Traje)
{
    // Sem tabela (NAME_None) ou o mesmo de antes: nada a trocar.
    if (Traje.IsNone() || Traje == TrajeVestido)
    {
        return;
    }
    TrajeVestido = Traje;
    AoVestirTraje(Traje);
}

UInputAction* APDSLutador::AcaoDoBotao(EBotaoDoJogo Botao, bool bWasd) const
{
    const FPDSAcoes& W = AcoesDoWasd;
    switch (Botao)
    {
    case EBotaoDoJogo::Soco: return bWasd ? W.Soco.Get() : AcaoSoco.Get();
    case EBotaoDoJogo::Chute: return bWasd ? W.Chute.Get() : AcaoChute.Get();
    case EBotaoDoJogo::Especial: return bWasd ? W.Especial.Get() : AcaoEspecial.Get();
    case EBotaoDoJogo::Defender: return bWasd ? W.Defender.Get() : AcaoDefender.Get();
    case EBotaoDoJogo::Pular: return bWasd ? W.Pular.Get() : AcaoPular.Get();
    case EBotaoDoJogo::Agarrar: return bWasd ? W.Agarrar.Get() : AcaoAgarrar.Get();
    case EBotaoDoJogo::Furia: return bWasd ? W.Furia.Get() : AcaoFuria.Get();
    }
    return nullptr;
}

void APDSLutador::AnotarPadroes(UPDSInstanciaDoJogo* Instancia, const UInputMappingContext* Mapa, EPerfilDeTeclas Perfil, bool bWasd) const
{
    if (!Mapa || !Instancia)
    {
        return;
    }
    const bool bDoControle = Perfil == EPerfilDeTeclas::Controle;
    FTeclasDoPerfil Padrao;
    for (int32 b = 0; b < NumeroDeBotoes; ++b)
    {
        const UInputAction* Acao = AcaoDoBotao(static_cast<EBotaoDoJogo>(b), bWasd);
        for (const FEnhancedActionKeyMapping& Ligacao : Mapa->GetMappings())
        {
            if (Acao && Ligacao.Action == Acao && Ligacao.Key.IsGamepadKey() == bDoControle)
            {
                // O gatilho analógico do mapa conta como o botão do gatilho (é o que o seletor de tecla devolve).
                Padrao.Tecla[b] = TeclaComoBotao(TCHAR_TO_UTF8(*Ligacao.Key.GetFName().ToString()));
                break;
            }
        }
    }
    Instancia->AnotarPadraoDasTeclas(Perfil, Padrao);

    // As que não trocam (andar, golpe direcional, provocar), só para o desenho das marcas nas dicas.
    FTeclasFixasDoPerfil Fixas;
    const auto Juntar = [&](const UInputAction* Acao, std::vector<std::string>& Saida)
    {
        for (const FEnhancedActionKeyMapping& Ligacao : Mapa->GetMappings())
        {
            if (Acao && Ligacao.Action == Acao && Ligacao.Key.IsGamepadKey() == bDoControle)
            {
                Saida.push_back(TCHAR_TO_UTF8(*Ligacao.Key.GetFName().ToString()));
            }
        }
    };
    Juntar(bWasd ? AcoesDoWasd.Mover.Get() : AcaoMover.Get(), Fixas.Mover);
    Juntar(bWasd ? nullptr : AcaoDirecional.Get(), Fixas.Direcional);
    Juntar(bWasd ? AcoesDoWasd.Provocar.Get() : AcaoProvocar.Get(), Fixas.Provocar);
    // Toda outra ação da luta no mapa (provocar e o que vier) ocupa a tecla dela: a troca não a dá a um botão. Ficam
    // de fora os 7 botões e as ações da pausa ("Trigger when Paused": confirmar na pausa é o pulo, voltar é outro
    // botão; o mudo e a pausa têm teclas reservadas no núcleo). Vale também para o lutador padrão, sem controle.
    TArray<const UInputAction*, TInlineAllocator<16>> DosBotoes;
    for (int32 b = 0; b < NumeroDeBotoes; ++b)
    {
        DosBotoes.Add(AcaoDoBotao(static_cast<EBotaoDoJogo>(b), false));
        DosBotoes.Add(AcaoDoBotao(static_cast<EBotaoDoJogo>(b), true));
    }
    for (const FEnhancedActionKeyMapping& Ligacao : Mapa->GetMappings())
    {
        const UInputAction* Acao = Ligacao.Action.Get();
        if (Acao && !Acao->bTriggerWhenPaused && !DosBotoes.Contains(Acao) && Ligacao.Key.IsGamepadKey() == bDoControle)
        {
            Fixas.Ocupadas.push_back(TeclaComoBotao(TCHAR_TO_UTF8(*Ligacao.Key.GetFName().ToString())));
        }
    }
    Instancia->AnotarTeclasFixas(Perfil, Fixas);
}

UInputMappingContext* APDSLutador::MapaComTeclas(UInputMappingContext* Base, bool bWasd, bool bControleETeclado, EPerfilDeTeclas Perfil)
{
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (!Base || !Instancia)
    {
        return Base;
    }
    // O mapa do jogo junto tem o controle e o teclado; os do teclado dividido, um perfil cada.
    TArray<EPerfilDeTeclas, TInlineAllocator<2>> Perfis;
    if (bControleETeclado)
    {
        Perfis = { EPerfilDeTeclas::Controle, EPerfilDeTeclas::Teclado };
    }
    else
    {
        Perfis = { Perfil };
    }
    const FTeclas& Teclas = Instancia->GetTeclas();
    bool bAlgumMudado = false;
    for (EPerfilDeTeclas P : Perfis)
    {
        bAlgumMudado = bAlgumMudado || Teclas.Perfis[static_cast<int32>(P)].Mudado;
    }
    // Confirmar e voltar dos menus na posição da plataforma (na Nintendo, confirmar é o da direita).
    const APDSControleDoJogador* Dono = Cast<APDSControleDoJogador>(GetController());
    const UInputAction* Confirmar = Dono ? Dono->AcaoConfirmarNaPausa.Get() : nullptr;
    const UInputAction* Voltar = Dono ? Dono->AcaoVoltarNaPausa.Get() : nullptr;
    const bool bTrocarMenu = UPDSInstanciaDoJogo::ConfirmarADireitaNaPlataforma() && (Confirmar || Voltar);
    if (!bAlgumMudado && !bTrocarMenu)
    {
        return Base;
    }
    // Cópia só deste lutador: o asset fica como está (e o "voltar ao padrão" é só ligar o asset de novo). Sem as
    // marcas do asset: uma cópia "Standalone" não seria recolhida e prenderia o mundo do Play no editor.
    UInputMappingContext* Copia = DuplicateObject<UInputMappingContext>(Base, this);
    Copia->ClearFlags(RF_Standalone | RF_Public | RF_Transactional);
    if (bTrocarMenu)
    {
        // Junta primeiro e troca depois: confirmar e voltar trocam de tecla entre si.
        TArray<FEnhancedActionKeyMapping> DoMenu;
        for (const FEnhancedActionKeyMapping& Ligacao : Copia->GetMappings())
        {
            if ((Ligacao.Action == Confirmar || Ligacao.Action == Voltar) && Ligacao.Key.IsGamepadKey())
            {
                DoMenu.Add(Ligacao);
            }
        }
        for (const FEnhancedActionKeyMapping& Ligacao : DoMenu)
        {
            Copia->UnmapKey(Ligacao.Action, Ligacao.Key);
        }
        for (const FEnhancedActionKeyMapping& Ligacao : DoMenu)
        {
            const std::string Nome = PDS::Regras::TeclaDoMenuNaPlataforma(TCHAR_TO_UTF8(*Ligacao.Key.GetFName().ToString()), true);
            const FKey Tecla(FName(UTF8_TO_TCHAR(Nome.c_str())));
            FEnhancedActionKeyMapping& Nova = Copia->MapKey(Ligacao.Action, Tecla);
            // A ligação inteira (gatilhos, modificadores e o resto), só com a tecla trocada.
            Nova = Ligacao;
            Nova.Key = Tecla;
        }
    }
    for (EPerfilDeTeclas P : Perfis)
    {
        const FTeclasDoPerfil& Deste = Teclas.Perfis[static_cast<int32>(P)];
        if (!Deste.Mudado)
        {
            continue;
        }
        const bool bDoControle = P == EPerfilDeTeclas::Controle;
        const FTeclasDoPerfil& DoPadrao = Instancia->GetPadroesDasTeclas().Perfis[static_cast<int32>(P)];
        for (int32 b = 0; b < NumeroDeBotoes; ++b)
        {
            UInputAction* Acao = AcaoDoBotao(static_cast<EBotaoDoJogo>(b), bWasd);
            // O botão que ficou no padrão fica com as ligações do asset (todas: LeftShift e RightShift, o eixo do
            // gatilho), sem passar por aqui.
            if (!Acao || Deste.Tecla[b].empty() || Deste.Tecla[b] == DoPadrao.Tecla[b])
            {
                continue;
            }
            // Tira as teclas do mesmo tipo (controle ou teclado) deste botão e põe a do jogador.
            // A ligação nova herda os gatilhos (segurar, tocar) e modificadores da primeira que sai.
            TArray<FKey, TInlineAllocator<4>> Antigas;
            TArray<TObjectPtr<UInputTrigger>> Gatilhos;
            TArray<TObjectPtr<UInputModifier>> Modificadores;
            for (const FEnhancedActionKeyMapping& Ligacao : Copia->GetMappings())
            {
                if (Ligacao.Action == Acao && Ligacao.Key.IsGamepadKey() == bDoControle)
                {
                    if (Antigas.IsEmpty())
                    {
                        Gatilhos = Ligacao.Triggers;
                        Modificadores = Ligacao.Modifiers;
                    }
                    Antigas.Add(Ligacao.Key);
                }
            }
            for (const FKey& Antiga : Antigas)
            {
                Copia->UnmapKey(Acao, Antiga);
            }
            FEnhancedActionKeyMapping& Nova = Copia->MapKey(Acao, FKey(FName(UTF8_TO_TCHAR(Deste.Tecla[b].c_str()))));
            Nova.Triggers = Gatilhos;
            Nova.Modifiers = Modificadores;
        }
    }
    return Copia;
}

void APDSLutador::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    UEnhancedInputComponent* Entrada = Cast<UEnhancedInputComponent>(PlayerInputComponent);
    if (!Entrada)
    {
        return;
    }
    if (AcaoMover)
    {
        Entrada->BindAction(AcaoMover, ETriggerEvent::Triggered, this, &APDSLutador::Mover);
        Entrada->BindAction(AcaoMover, ETriggerEvent::Completed, this, &APDSLutador::SoltouMover);
    }
    if (AcaoAgarrar)
    {
        Entrada->BindAction(AcaoAgarrar, ETriggerEvent::Started, this, &APDSLutador::ApertouAgarrar);
        Entrada->BindAction(AcaoAgarrar, ETriggerEvent::Completed, this, &APDSLutador::SoltouAgarrar);
    }
    if (AcaoProvocar) { Entrada->BindAction(AcaoProvocar, ETriggerEvent::Started, this, &APDSLutador::ApertouProvocar); }
    if (AcaoSoco) { Entrada->BindAction(AcaoSoco, ETriggerEvent::Started, this, &APDSLutador::ApertouSoco); }
    if (AcaoChute) { Entrada->BindAction(AcaoChute, ETriggerEvent::Started, this, &APDSLutador::ApertouChute); }
    if (AcaoEspecial) { Entrada->BindAction(AcaoEspecial, ETriggerEvent::Started, this, &APDSLutador::ApertouEspecial); }
    if (AcaoDefender)
    {
        Entrada->BindAction(AcaoDefender, ETriggerEvent::Started, this, &APDSLutador::ComecouDefesa);
        Entrada->BindAction(AcaoDefender, ETriggerEvent::Completed, this, &APDSLutador::SoltouDefesa);
    }
    if (AcaoPular) { Entrada->BindAction(AcaoPular, ETriggerEvent::Started, this, &APDSLutador::ApertouPulo); }
    if (AcaoFuria)
    {
        Entrada->BindAction(AcaoFuria, ETriggerEvent::Started, this, &APDSLutador::ComecouFuria);
        Entrada->BindAction(AcaoFuria, ETriggerEvent::Completed, this, &APDSLutador::SoltouFuria);
    }

    if (AcaoDirecional)
    {
        Entrada->BindAction(AcaoDirecional, ETriggerEvent::Triggered, this, &APDSLutador::Direcional);
        Entrada->BindAction(AcaoDirecional, ETriggerEvent::Completed, this, &APDSLutador::SoltouDirecional);
    }

    const FPDSAcoes& W = AcoesDoWasd;
    if (W.Mover)
    {
        Entrada->BindAction(W.Mover, ETriggerEvent::Triggered, this, &APDSLutador::VizinhoMover);
        Entrada->BindAction(W.Mover, ETriggerEvent::Completed, this, &APDSLutador::VizinhoSoltouMover);
    }
    if (W.Soco) { Entrada->BindAction(W.Soco, ETriggerEvent::Started, this, &APDSLutador::VizinhoSoco); }
    if (W.Chute) { Entrada->BindAction(W.Chute, ETriggerEvent::Started, this, &APDSLutador::VizinhoChute); }
    if (W.Especial) { Entrada->BindAction(W.Especial, ETriggerEvent::Started, this, &APDSLutador::VizinhoEspecial); }
    if (W.Defender)
    {
        Entrada->BindAction(W.Defender, ETriggerEvent::Started, this, &APDSLutador::VizinhoComecouDefesa);
        Entrada->BindAction(W.Defender, ETriggerEvent::Completed, this, &APDSLutador::VizinhoSoltouDefesa);
    }
    if (W.Pular) { Entrada->BindAction(W.Pular, ETriggerEvent::Started, this, &APDSLutador::VizinhoPulo); }
    if (W.Provocar) { Entrada->BindAction(W.Provocar, ETriggerEvent::Started, this, &APDSLutador::VizinhoProvocar); }
    if (W.Agarrar)
    {
        Entrada->BindAction(W.Agarrar, ETriggerEvent::Started, this, &APDSLutador::VizinhoAgarrar);
        Entrada->BindAction(W.Agarrar, ETriggerEvent::Completed, this, &APDSLutador::VizinhoSoltouAgarrar);
    }
    if (W.Furia)
    {
        Entrada->BindAction(W.Furia, ETriggerEvent::Started, this, &APDSLutador::VizinhoComecouFuria);
        Entrada->BindAction(W.Furia, ETriggerEvent::Completed, this, &APDSLutador::VizinhoSoltouFuria);
    }
}

APDSLutador* APDSLutador::Vizinho() const
{
    APDSLutador* Outro = Cast<APDSLutador>(UGameplayStatics::GetPlayerPawn(this, 1));
    return Outro != this ? Outro : nullptr;
}

void APDSLutador::VizinhoMover(const FInputActionValue& Valor) { if (APDSLutador* V = Vizinho()) { V->Mover(Valor); } }
void APDSLutador::VizinhoSoltouMover() { if (APDSLutador* V = Vizinho()) { V->SoltouMover(); } }
void APDSLutador::VizinhoChute() { if (APDSLutador* V = Vizinho()) { V->ApertouChute(); } }
void APDSLutador::VizinhoEspecial() { if (APDSLutador* V = Vizinho()) { V->ApertouEspecial(); } }
void APDSLutador::VizinhoComecouDefesa() { if (APDSLutador* V = Vizinho()) { V->ComecouDefesa(); } }
void APDSLutador::VizinhoSoltouDefesa() { if (APDSLutador* V = Vizinho()) { V->SoltouDefesa(); } }
void APDSLutador::VizinhoPulo() { if (APDSLutador* V = Vizinho()) { V->ApertouPulo(); } }
void APDSLutador::VizinhoProvocar() { if (APDSLutador* V = Vizinho()) { V->ApertouProvocar(); } }
void APDSLutador::VizinhoAgarrar() { if (APDSLutador* V = Vizinho()) { V->ApertouAgarrar(); } }
void APDSLutador::VizinhoComecouFuria() { if (APDSLutador* V = Vizinho()) { V->ComecouFuria(); } }
void APDSLutador::VizinhoSoltouFuria() { if (APDSLutador* V = Vizinho()) { V->SoltouFuria(); } }
void APDSLutador::VizinhoSoltouAgarrar() { if (APDSLutador* V = Vizinho()) { V->SoltouAgarrar(); } }

void APDSLutador::ComecouFuria()
{
    if (AdiantarFala()) { return; }
    if (Combate) { Combate->DefinirFuria(true); }
}

void APDSLutador::SoltouFuria()
{
    if (Combate) { Combate->DefinirFuria(false); }
}

void APDSLutador::VizinhoSoco()
{
    if (APDSLutador* V = Vizinho())
    {
        V->ApertouSoco();
        return;
    }
    // O jogador 2 ainda fora: o soco dele (J) o faz entrar, como no protótipo.
    if (APDSModoDeLuta* Modo = GetWorld()->GetAuthGameMode<APDSModoDeLuta>())
    {
        Modo->EntrarNaLuta(1);
    }
}

void APDSLutador::Mover(const FInputActionValue& Valor)
{
    if (!Combate)
    {
        return;
    }
    if (CenaRodando())
    {
        Combate->DefinirEmpurrao(0.f);     // segurando o analógico na cena, não sai dela correndo
        // No santuário, o peteleco no analógico de andar escolhe a melhoria (o vizinho do teclado não tem direcional).
        const FVector2D Agora = Valor.Get<FVector2D>();
        const PDS::Regras::FPlano Antes{ static_cast<float>(UltimoAndarNaCena.X), static_cast<float>(UltimoAndarNaCena.Y) };
        const PDS::Regras::FPlano Depois{ static_cast<float>(Agora.X), static_cast<float>(Agora.Y) };
        UltimoAndarNaCena = Agora;
        if (PDS::Regras::PetelecoNoAnalogico(Antes, Depois))
        {
            AdiantarFala(EPDSToqueNaHistoria::Andar, Agora);
        }
        return;
    }
    UltimoAndarNaCena = FVector2D::ZeroVector;
    const FVector2D Eixo = Valor.Get<FVector2D>();
    const FVector NoChao = DirecaoNoChao(Eixo);
    // A mira vale mesmo parado (segurando alguém, o analógico escolhe para onde arremessar).
    Combate->DefinirMira(NoChao);
    // Até o fim, corre (o componente decide quando pode).
    Combate->DefinirEmpurrao(static_cast<float>(Eixo.Size()));
    if (!Combate->PodeAndar())
    {
        return;
    }
    AddMovementInput(NoChao.GetSafeNormal(), static_cast<float>(NoChao.Size()));
}

FVector APDSLutador::DirecaoNoChao(const FVector2D& Eixo) const
{
    // A direção é relativa à câmera: "para cima" no analógico é "para dentro da tela".
    // A câmera do grupo pelo giro do trilho (a volta da câmera lenta do chefe não gira os controles no meio do
    // passo); sem diretor, a câmera que se vê, ou a do próprio lutador.
    const APlayerController* Controle = Cast<APlayerController>(GetController());
    float Giro = 0.f;
    if (!APDSDiretorDaFase::GiroDoTrilho(this, Giro))
    {
        Giro = static_cast<float>(Controle && Controle->PlayerCameraManager
            ? Controle->PlayerCameraManager->GetCameraRotation().Yaw : BracoDaCamera->GetComponentRotation().Yaw);
    }
    const FRotator GiroDaCamera(0.f, Giro, 0.f);
    const FVector ParaDentro = FRotationMatrix(GiroDaCamera).GetUnitAxis(EAxis::X);
    const FVector ParaDireita = FRotationMatrix(GiroDaCamera).GetUnitAxis(EAxis::Y);
    return ParaDentro * Eixo.Y + ParaDireita * Eixo.X;
}

void APDSLutador::Direcional(const FInputActionValue& Valor)
{
    const FVector2D Eixo = Valor.Get<FVector2D>();
    const PDS::Regras::FPlano Antes{ static_cast<float>(UltimoDirecional.X), static_cast<float>(UltimoDirecional.Y) };
    const PDS::Regras::FPlano Agora{ static_cast<float>(Eixo.X), static_cast<float>(Eixo.Y) };
    UltimoDirecional = Eixo;
    if (!PDS::Regras::PetelecoNoAnalogico(Antes, Agora))
    {
        return;
    }
    if (AdiantarFala(EPDSToqueNaHistoria::Direcional, Eixo)) { return; }
    if (Combate && !CenaRodando())
    {
        Combate->GolpeNaDirecao(DirecaoNoChao(Eixo));
    }
}

bool APDSLutador::CenaRodando() const
{
    const UWorld* Mundo = GetWorld();
    const UPDSSubsistemaLuta* Luta = Mundo ? Mundo->GetSubsystem<UPDSSubsistemaLuta>() : nullptr;
    return Luta && (Luta->CenaFinalRodando() || Luta->HistoriaRodando());
}

bool APDSLutador::BotaoDaCena(EPDSBotaoDoFim Botao)
{
    UWorld* Mundo = GetWorld();
    UPDSSubsistemaLuta* Luta = Mundo ? Mundo->GetSubsystem<UPDSSubsistemaLuta>() : nullptr;
    const EPDSToqueNaHistoria Toque = Botao == EPDSBotaoDoFim::Soco ? EPDSToqueNaHistoria::Confirmar
        : Botao == EPDSBotaoDoFim::Agarrar ? EPDSToqueNaHistoria::SeguirOuVoltar : EPDSToqueNaHistoria::Qualquer;
    return Luta && (Luta->ApertarNaHistoria(this, Toque) || Luta->ApertarNaCenaFinal(this, Botao));
}

bool APDSLutador::AdiantarFala(EPDSToqueNaHistoria Toque, FVector2D Direcao)
{
    // Na cena da história qualquer botão adianta a fala; os da cena final do chefe têm papel e ficam no BotaoDaCena.
    UWorld* Mundo = GetWorld();
    UPDSSubsistemaLuta* Luta = Mundo ? Mundo->GetSubsystem<UPDSSubsistemaLuta>() : nullptr;
    return Luta && Luta->ApertarNaHistoria(this, Toque, Direcao);
}

void APDSLutador::SoltouDirecional()
{
    UltimoDirecional = FVector2D::ZeroVector;
}

void APDSLutador::SoltouMover()
{
    UltimoAndarNaCena = FVector2D::ZeroVector;
    if (Combate) { Combate->DefinirMira(FVector::ZeroVector); Combate->DefinirEmpurrao(0.f); }
}

void APDSLutador::ApertouAgarrar()
{
    // Segurar vale antes da cena: segurar o agarrar por 1 s pula a cena da história.
    if (Combate)
    {
        Combate->DefinirSegurandoAgarrar(true);
    }
    if (BotaoDaCena(EPDSBotaoDoFim::Agarrar))
    {
        return;
    }
    // Perto do companheiro caído, o botão é só para segurar e levantá-lo: nada de arremessar a arma, pegar item ou
    // socar no lugar (o agarrão do preso na mão, Agarrando, ainda arremessa).
    if (Combate && Combate->GetEstado() != EPDSEstado::Agarrando && Combate->TemCompanheiroCaidoPerto())
    {
        return;
    }
    if (Combate)
    {
        Combate->Agarrar();
    }
}

void APDSLutador::SoltouAgarrar()
{
    if (Combate) { Combate->DefinirSegurandoAgarrar(false); }
}

void APDSLutador::ApertouSoco()
{
    if (BotaoDaCena(EPDSBotaoDoFim::Soco)) { return; }
    if (Combate) { Combate->Soco(); }
}

void APDSLutador::ApertouChute()
{
    if (BotaoDaCena(EPDSBotaoDoFim::Chute)) { return; }
    if (Combate) { Combate->Chute(); }
}

void APDSLutador::ApertouEspecial()
{
    if (BotaoDaCena(EPDSBotaoDoFim::Poder)) { return; }
    if (Combate) { Combate->Especial(); }
}

void APDSLutador::ComecouDefesa()
{
    if (BotaoDaCena(EPDSBotaoDoFim::Defesa)) { return; }
    if (Combate) { Combate->DefinirDefesa(true); }
}

void APDSLutador::SoltouDefesa()
{
    if (Combate) { Combate->DefinirDefesa(false); }
}

void APDSLutador::ApertouProvocar()
{
    if (Combate && !CenaRodando())
    {
        Combate->Provocar();
    }
}

void APDSLutador::ApertouPulo()
{
    if (AdiantarFala(EPDSToqueNaHistoria::Confirmar)) { return; }
    if (Combate && Combate->PodeAndar() && !CenaRodando())
    {
        // Como no protótipo, o pulo sai na velocidade do analógico mesmo saindo parado de um golpe: o chute aéreo logo
        // depois do soco3 precisa alcançar o lançado (o malabarismo).
        UCharacterMovementComponent* Movimento = GetCharacterMovement();
        const FVector Para = Combate->GetMira().GetClampedToMaxSize(1.f);
        if (Movimento && CanJump() && Para.Size2D() >= 0.3f)
        {
            const float Rapidez = FMath::Max(static_cast<float>(Movimento->Velocity.Size2D()), Movimento->MaxWalkSpeed * static_cast<float>(Para.Size2D()));
            const FVector Plano = Para.GetSafeNormal2D() * Rapidez;
            Movimento->Velocity.X = Plano.X;
            Movimento->Velocity.Y = Plano.Y;
        }
        Jump();
    }
}
