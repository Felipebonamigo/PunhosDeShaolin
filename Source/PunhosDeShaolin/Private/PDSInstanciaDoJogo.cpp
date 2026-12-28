// PUNHOS DE SHAOLIN — a instância do jogo. Ver PDSInstanciaDoJogo.h.
#include "PDSInstanciaDoJogo.h"
#include "Async/Async.h"
#include "Async/TaskGraphInterfaces.h"
#include "Containers/Ticker.h"
#include "PlatformFeatures.h"
#include "SaveGameSystem.h"
#include "PDSCaminhoDoMestre.h"

#include "Blueprint/UserWidget.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Framework/Application/IInputProcessor.h"
#include "Framework/Application/SlateApplication.h"
#include "GameMapsSettings.h"
#include "Input/Events.h"
#include "GenericPlatform/GenericPlatformInputDeviceMapper.h"
#include "GameFramework/GameUserSettings.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/InputDeviceSubsystem.h"
#include "Engine/LocalPlayer.h"
#include "HAL/PlatformInput.h"
#include "NiagaraComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/CoreDelegates.h"
#include "Misc/FileHelper.h"
#include "OnlineSubsystem.h"
#include "OnlineSubsystemUtils.h"
#include "Interfaces/OnlineAchievementsInterface.h"
#include "Interfaces/OnlineIdentityInterface.h"
#include "Misc/Parse.h"
#include "Misc/CommandLine.h"
#include "HAL/FileManager.h"
#include "Misc/Paths.h"
#include "MoviePlayer.h"
#include "PDSComponenteCombate.h"
#include "PDSDiretorDaFase.h"
#include "PDSIds.h"
#include "PDSLutador.h"
#include "PDSSubsistemaLuta.h"
#include "PDSTabelas.h"
#include "PunhosDeShaolin.h"
#include "Sound/SoundClass.h"
#include "Sound/SoundMix.h"

using namespace PDS::Regras;

namespace
{
// Só para ensaio e gravação (o console não existe no jogo de loja): até 4 jogadores sem os aparelhos na mão.
TAutoConsoleVariable<int32> CVarPDSControles(
    TEXT("pds.Controles"), -1,
    TEXT("Ensaio: finge este número de controles ligados (0 = só o teclado); -1 conta os de verdade."),
    ECVF_Cheat);

ENivelDeDificuldade ParaNivel(EPDSDificuldade Dificuldade)
{
    switch (Dificuldade)
    {
    case EPDSDificuldade::Facil: return ENivelDeDificuldade::Facil;
    case EPDSDificuldade::Dificil: return ENivelDeDificuldade::Dificil;
    default: return ENivelDeDificuldade::Normal;
    }
}

EPDSDificuldade ParaDificuldade(ENivelDeDificuldade Nivel)
{
    switch (Nivel)
    {
    case ENivelDeDificuldade::Facil: return EPDSDificuldade::Facil;
    case ENivelDeDificuldade::Dificil: return EPDSDificuldade::Dificil;
    case ENivelDeDificuldade::Normal: break;
    }
    return EPDSDificuldade::Normal;
}

// Os dois enums têm a mesma ordem, item a item (o teste do núcleo conta NumeroDeItensDoMenu): trocar dois de lugar
// num só trocaria o que cada botão faz.
static_assert(static_cast<int>(EPDSItemDoMenu::Trajes) + 1 == PDS::Regras::NumeroDeItensDoMenu,
    "EPDSItemDoMenu tem de espelhar PDS::Regras::EItemDoMenu");
static_assert(static_cast<int>(EPDSItemDoMenu::NovoJogo) == static_cast<int>(EItemDoMenu::NovoJogo),
    "EPDSItemDoMenu::NovoJogo");
static_assert(static_cast<int>(EPDSItemDoMenu::Continuar) == static_cast<int>(EItemDoMenu::Continuar),
    "EPDSItemDoMenu::Continuar");
static_assert(static_cast<int>(EPDSItemDoMenu::Opcoes) == static_cast<int>(EItemDoMenu::Opcoes),
    "EPDSItemDoMenu::Opcoes");
static_assert(static_cast<int>(EPDSItemDoMenu::Sair) == static_cast<int>(EItemDoMenu::Sair),
    "EPDSItemDoMenu::Sair");
static_assert(static_cast<int>(EPDSItemDoMenu::EscolherFase) == static_cast<int>(EItemDoMenu::EscolherFase),
    "EPDSItemDoMenu::EscolherFase");
static_assert(static_cast<int>(EPDSItemDoMenu::Sobrevivencia) == static_cast<int>(EItemDoMenu::Sobrevivencia),
    "EPDSItemDoMenu::Sobrevivencia");
static_assert(static_cast<int>(EPDSItemDoMenu::DesafioDoDia) == static_cast<int>(EItemDoMenu::DesafioDoDia),
    "EPDSItemDoMenu::DesafioDoDia");
static_assert(static_cast<int>(EPDSItemDoMenu::DesafioDosQuatro) == static_cast<int>(EItemDoMenu::DesafioDosQuatro),
    "EPDSItemDoMenu::DesafioDosQuatro");
static_assert(static_cast<int>(EPDSItemDoMenu::Conquistas) == static_cast<int>(EItemDoMenu::Conquistas),
    "EPDSItemDoMenu::Conquistas");
static_assert(static_cast<int>(EPDSItemDoMenu::Bestiario) == static_cast<int>(EItemDoMenu::Bestiario),
    "EPDSItemDoMenu::Bestiario");
static_assert(static_cast<int>(EPDSItemDoMenu::Estatisticas) == static_cast<int>(EItemDoMenu::Estatisticas),
    "EPDSItemDoMenu::Estatisticas");
static_assert(static_cast<int>(EPDSItemDoMenu::Creditos) == static_cast<int>(EItemDoMenu::Creditos),
    "EPDSItemDoMenu::Creditos");
static_assert(static_cast<int>(EPDSItemDoMenu::SalaDeTreino) == static_cast<int>(EItemDoMenu::SalaDeTreino),
    "EPDSItemDoMenu::SalaDeTreino");
static_assert(static_cast<int>(EPDSItemDoMenu::Placar) == static_cast<int>(EItemDoMenu::Placar),
    "EPDSItemDoMenu::Placar");
static_assert(static_cast<int>(EPDSItemDoMenu::Trajes) == static_cast<int>(EItemDoMenu::Trajes),
    "EPDSItemDoMenu::Trajes");

EPDSItemDoMenu ParaItem(EItemDoMenu Item)
{
    return static_cast<EPDSItemDoMenu>(static_cast<uint8>(Item));
}

// Jogador da Unreal (0 a 3) para o do núcleo (1 a 4).
int NoNucleo(int32 Jogador)
{
    return static_cast<int>(Jogador) + 1;
}

// A gravação em segundo plano sem resposta por mais que isto (s) conta como falha.
constexpr double TempoLimiteDaGravacao = 10.0;
// A espera da gravação na hora já está atendendo o relógio central (não o atende de dentro dele).
bool bAtendendoORelogio = false;
} // namespace

namespace
{
// Ouve as teclas, os controles e os cliques antes da interface e do jogo, e passa à instância: a tela da escolha ouve
// cada aparelho por aqui, e a instância anota se o jogador 0 está no teclado ou no controle 0.
class FPDSOuvidoDasTeclas final : public IInputProcessor
{
public:
    explicit FPDSOuvidoDasTeclas(UPDSInstanciaDoJogo* Dona) : Instancia(Dona) {}

    virtual void Tick(const float DeltaTime, FSlateApplication& SlateApp, TSharedRef<ICursor> Cursor) override {}

    virtual bool HandleKeyDownEvent(FSlateApplication& SlateApp, const FKeyEvent& InKeyEvent) override
    {
        UPDSInstanciaDoJogo* Dona = Instancia.Get();
        return Dona && Dona->OuviuTecla(InKeyEvent);
    }

    virtual bool HandleKeyUpEvent(FSlateApplication& SlateApp, const FKeyEvent& InKeyEvent) override
    {
        if (UPDSInstanciaDoJogo* Dona = Instancia.Get())
        {
            Dona->SoltouTecla(InKeyEvent);
        }
        return false;
    }

    virtual bool HandleAnalogInputEvent(FSlateApplication& SlateApp, const FAnalogInputEvent& InAnalogInputEvent) override
    {
        UPDSInstanciaDoJogo* Dona = Instancia.Get();
        return Dona && Dona->OuviuEixo(InAnalogInputEvent);
    }

    virtual bool HandleMouseButtonDownEvent(FSlateApplication& SlateApp, const FPointerEvent& MouseEvent) override
    {
        if (UPDSInstanciaDoJogo* Dona = Instancia.Get())
        {
            Dona->OuviuClique();
        }
        return false;
    }

private:
    TWeakObjectPtr<UPDSInstanciaDoJogo> Instancia;
};
} // namespace

void UPDSInstanciaDoJogo::Init()
{
    Super::Init();
    // O idioma dos textos de tela montados no núcleo (combo, lista de golpes, nomes das teclas...), antes de tudo.
    PDSPrepararTextosDaTela();
    if (FSlateApplication::IsInitialized())
    {
        Ouvido = MakeShared<FPDSOuvidoDasTeclas>(this);
        FSlateApplication::Get().RegisterInputPreProcessor(Ouvido);
    }
    // Sem salvo (primeira vez) o texto fica vazio e o núcleo devolve o progresso padrão, com as opções do perfil da
    // plataforma (no portátil, texto maior). Isto também escolhe o perfil e o põe no log logo na abertura.
    Progresso = ProgressoAoAbrir(LerTextoSalvo(LeituraDoSalvo), PerfilDeDesempenho());
    PDS_AVISO_DE_IR_PARA_O_FUNDO().AddUObject(this, &UPDSInstanciaDoJogo::QuandoForParaOFundo);
    PrepararConquistasDaPlataforma();
    RelogioDoSalvo = FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateUObject(this, &UPDSInstanciaDoJogo::PassarTempoDoSalvo), 0.1f);
    // O desenho dos botões: no console já se sabe a família; no PC, ela segue o último aparelho de cada jogador. E
    // confirmar nos menus fica onde a plataforma manda (na Nintendo, o da direita).
    TeclasFixas.ConfirmarADireita = ConfirmarADireitaNaPlataforma();
    for (int32 Jogador = 0; Jogador < PDS::Regras::MaximoDeJogadores; ++Jogador)
    {
        FamiliaVista[Jogador] = CalcularFamiliaDeBotoes(Jogador);
        UltimoControle[Jogador] = FamiliaVista[Jogador];
    }
    if (UInputDeviceSubsystem* Aparelhos = UInputDeviceSubsystem::Get())
    {
        Aparelhos->OnInputHardwareDeviceChanged.AddDynamic(this, &UPDSInstanciaDoJogo::QuandoMudouOAparelho);
    }
    if (LutadorDasTeclasPadrao)
    {
        GetDefault<APDSLutador>(LutadorDasTeclasPadrao)->AnotarPadroesEm(this);
    }
    else
    {
        UE_LOG(LogPunhos, Warning, TEXT("LutadorDasTeclasPadrao vazio: as teclas padrão só aparecem nas opções depois da primeira luta."));
    }

    // As melhorias que a experiência compra.
    FString TextoDasMelhorias;
    std::vector<std::string> Erros;
    if (PDSCarregarTabela(TextoDasMelhorias, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Melhorias.csv"))))
    {
        Melhorias = LerMelhorias(std::string(TCHAR_TO_UTF8(*TextoDasMelhorias)), Erros);
    }
    else
    {
        Erros.push_back("não consegui ler Data/Melhorias.csv: o santuário fica vazio");
    }
    for (const std::string& Erro : Erros)
    {
        UE_LOG(LogPunhos, Error, TEXT("Melhorias.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }

    // A árvore de habilidades.
    FString TextoDasHabilidades;
    Erros.clear();
    if (PDSCarregarTabela(TextoDasHabilidades, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Habilidades.csv"))))
    {
        Habilidades = LerHabilidades(std::string(TCHAR_TO_UTF8(*TextoDasHabilidades)), Erros);
    }
    else
    {
        Erros.push_back("não consegui ler Data/Habilidades.csv: o santuário fica sem habilidades");
    }
    for (const std::string& Erro : Erros)
    {
        UE_LOG(LogPunhos, Error, TEXT("Habilidades.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }
    FString TextoDosNumeros;
    Erros.clear();
    if (PDSCarregarTabela(TextoDosNumeros, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("NumerosDasHabilidades.csv"))))
    {
        NumerosDasHabilidades = LerNumerosDasHabilidades(std::string(TCHAR_TO_UTF8(*TextoDosNumeros)), Erros);
    }
    else
    {
        Erros.push_back("não consegui ler Data/NumerosDasHabilidades.csv: as habilidades usam os números do código");
    }
    for (const std::string& Erro : Erros)
    {
        UE_LOG(LogPunhos, Error, TEXT("NumerosDasHabilidades.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }

    // As conquistas.
    FString TextoDasConquistas;
    std::vector<std::string> ErrosDasConquistas;
    if (PDSCarregarTabela(TextoDasConquistas, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Conquistas.csv"))))
    {
        TabelaDeConquistas = LerConquistas(std::string(TCHAR_TO_UTF8(*TextoDasConquistas)), ErrosDasConquistas);
    }
    else
    {
        ErrosDasConquistas.push_back("não consegui ler Data/Conquistas.csv: o jogo fica sem conquistas");
    }
    for (const std::string& Erro : ErrosDasConquistas)
    {
        UE_LOG(LogPunhos, Error, TEXT("Conquistas.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }

    // As dicas que ensinam jogando.
    FString TextoDasDicas;
    std::vector<std::string> ErrosDasDicas;
    if (PDSCarregarTabela(TextoDasDicas, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Dicas.csv"))))
    {
        TabelaDeDicas = LerDicas(std::string(TCHAR_TO_UTF8(*TextoDasDicas)), ErrosDasDicas);
    }
    else
    {
        ErrosDasDicas.push_back("não consegui ler Data/Dicas.csv: o jogo fica sem dicas");
    }
    for (const std::string& Erro : ErrosDasDicas)
    {
        UE_LOG(LogPunhos, Error, TEXT("Dicas.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }

    // As frases da tela de carregamento, e os avisos de quando um mapa começa e acaba de carregar.
    FString TextoDoCarregamento;
    std::vector<std::string> ErrosDoCarregamento;
    if (PDSCarregarTabela(TextoDoCarregamento, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Carregamento.csv"))))
    {
        FrasesDeCarregamento = LerFrasesDeCarregamento(std::string(TCHAR_TO_UTF8(*TextoDoCarregamento)), ErrosDoCarregamento);
    }
    else
    {
        ErrosDoCarregamento.push_back("não consegui ler Data/Carregamento.csv: a tela de carregamento fica sem frase");
    }
    for (const std::string& Erro : ErrosDoCarregamento)
    {
        UE_LOG(LogPunhos, Error, TEXT("Carregamento.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }
    FCoreUObjectDelegates::PreLoadMap.AddUObject(this, &UPDSInstanciaDoJogo::QuandoComecarACarregar);
    FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(this, &UPDSInstanciaDoJogo::QuandoTerminarDeCarregar);

    // Os trajes dos monges. Sem a tabela, todo mundo joga com o traje do Blueprint.
    FString TextoDosTrajes;
    std::vector<std::string> ErrosDosTrajes;
    if (PDSCarregarTabela(TextoDosTrajes, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Trajes.csv"))))
    {
        TabelaDeTrajes = LerTrajes(std::string(TCHAR_TO_UTF8(*TextoDosTrajes)), ErrosDosTrajes);
    }
    else
    {
        ErrosDosTrajes.push_back("não consegui ler Data/Trajes.csv: os monges ficam com o traje padrão");
    }
    for (const std::string& Erro : ErrosDosTrajes)
    {
        UE_LOG(LogPunhos, Error, TEXT("Trajes.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }

    // Os modificadores do desafio do dia. Sem a tabela, o desafio do dia não abre.
    FString TextoDosModificadores;
    std::vector<std::string> ErrosDosModificadores;
    if (PDSCarregarTabela(TextoDosModificadores, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Modificadores.csv"))))
    {
        TabelaDeModificadores = LerModificadores(std::string(TCHAR_TO_UTF8(*TextoDosModificadores)), ErrosDosModificadores);
    }
    else
    {
        ErrosDosModificadores.push_back("não consegui ler Data/Modificadores.csv: o desafio do dia fica fechado");
    }
    for (const std::string& Erro : ErrosDosModificadores)
    {
        UE_LOG(LogPunhos, Error, TEXT("Modificadores.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }

    // Os créditos: a equipe e os recursos de terceiros (gerados de docs/licencas.csv).
    std::vector<std::vector<FLinhaDosCreditos>> ListasDosCreditos;
    for (const TCHAR* Arquivo : { TEXT("Creditos.csv"), TEXT("CreditosDeTerceiros.csv") })
    {
        FString TextoDosCreditos;
        std::vector<std::string> ErrosDosCreditos;
        if (PDSCarregarTabela(TextoDosCreditos, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), Arquivo)))
        {
            ListasDosCreditos.push_back(LerCreditos(std::string(TCHAR_TO_UTF8(*TextoDosCreditos)), ErrosDosCreditos));
        }
        else
        {
            ErrosDosCreditos.push_back("não consegui ler o arquivo");
        }
        for (const std::string& Erro : ErrosDosCreditos)
        {
            UE_LOG(LogPunhos, Error, TEXT("%s: %s"), Arquivo, UTF8_TO_TCHAR(Erro.c_str()));
        }
    }
    ItensDosCreditos = MontarCreditos(ListasDosCreditos);

    // O bestiário: as fichas e, de Data/Lutadores.csv, o nome e se é chefe.
    FString TextoDosLutadores;
    std::vector<std::string> ErrosDoBestiario;
    if (PDSCarregarTabela(TextoDosLutadores, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Lutadores.csv"))))
    {
        std::vector<std::string> ErrosDosLutadores;     // já aparecem no log pelo subsistema da luta
        LutadoresDoBestiario = LerLutadores(std::string(TCHAR_TO_UTF8(*TextoDosLutadores)), ErrosDosLutadores);
    }
    std::vector<std::string> IdsDosLutadores;
    for (const FLutador& L : LutadoresDoBestiario)
    {
        IdsDosLutadores.push_back(L.Id);
    }
    FString TextoDoBestiario;
    if (PDSCarregarTabela(TextoDoBestiario, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Bestiario.csv"))))
    {
        TabelaDoBestiario = LerBestiario(std::string(TCHAR_TO_UTF8(*TextoDoBestiario)), IdsDosLutadores, ErrosDoBestiario);
    }
    else
    {
        ErrosDoBestiario.push_back("não consegui ler Data/Bestiario.csv: o bestiário fica vazio");
    }
    for (const std::string& Erro : ErrosDoBestiario)
    {
        UE_LOG(LogPunhos, Error, TEXT("Bestiario.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }

    // As relíquias escondidas. Sem a tabela, nenhuma relíquia guarda.
    std::vector<std::string> ErrosDasReliquias;
    FString TextoDasReliquias;
    if (PDSCarregarTabela(TextoDasReliquias, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Reliquias.csv"))))
    {
        TabelaDeReliquias = LerReliquias(std::string(TCHAR_TO_UTF8(*TextoDasReliquias)), ErrosDasReliquias);
    }
    else
    {
        ErrosDasReliquias.push_back("não consegui ler Data/Reliquias.csv: as relíquias não guardam");
    }
    for (const std::string& Erro : ErrosDasReliquias)
    {
        UE_LOG(LogPunhos, Error, TEXT("Reliquias.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }
    // Um id que saiu da tabela sai do progresso (só com a tabela lida: sem ela, nada se perde).
    if (!TabelaDeReliquias.empty())
    {
        PodarReliquias(Progresso.Reliquias, TabelaDeReliquias);
    }

    // As metas de tempo das medalhas. Sem a tabela, o tempo ainda vira recorde, só sem medalha.
    FString TextoDasMedalhas;
    std::vector<std::string> ErrosDasMedalhas;
    if (PDSCarregarTabela(TextoDasMedalhas, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Medalhas.csv"))))
    {
        MetasDasFases = LerMedalhas(std::string(TCHAR_TO_UTF8(*TextoDasMedalhas)), ErrosDasMedalhas);
    }
    else
    {
        ErrosDasMedalhas.push_back("não consegui ler Data/Medalhas.csv: as fases ficam sem medalha");
    }
    for (const std::string& Erro : ErrosDasMedalhas)
    {
        UE_LOG(LogPunhos, Error, TEXT("Medalhas.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }
    // As metas mudaram desde o salvo (o PC afinou a tabela): o melhor tempo guardado pode valer uma medalha melhor.
    if (SubirMedalhasPelasMetas(Progresso.RecordesDasFases, MetasDasFases))
    {
        Salvar();
    }
}

void UPDSInstanciaDoJogo::OnStart()
{
    Super::OnStart();
    AplicarOpcoes();
}

UPDSInstanciaDoJogo* UPDSInstanciaDoJogo::Obter(const UObject* Contexto)
{
    return Cast<UPDSInstanciaDoJogo>(UGameplayStatics::GetGameInstance(Contexto));
}

bool UPDSInstanciaDoJogo::CaminhoDoMestreLiberado() const
{
    return PDS::Regras::CaminhoDoMestreLiberado(Progresso);
}

bool UPDSInstanciaDoJogo::MestreNestaFase(const UObject* Contexto)
{
    const UPDSInstanciaDoJogo* Instancia = Obter(Contexto);
    return Instancia && Instancia->Progresso.CaminhoDoMestre && !Instancia->bFaseAvulsa && !Instancia->bDesafioDoDia
        && !Instancia->bDesafioDosQuatro && Instancia->FaseAtual >= 1 && Instancia->FaseAtual <= UltimaFase;
}

EPDSDificuldade UPDSInstanciaDoJogo::DificuldadeAtual(const UObject* Contexto)
{
    const UPDSInstanciaDoJogo* Instancia = Obter(Contexto);
    return Instancia ? Instancia->GetDificuldade() : EPDSDificuldade::Normal;
}

const FString UPDSInstanciaDoJogo::NomeDoSalvo = TEXT("Progresso");
const FString UPDSInstanciaDoJogo::NomeDaReserva = TEXT("ProgressoReserva");

bool UPDSInstanciaDoJogo::EhPC()
{
#if PLATFORM_DESKTOP
    // -SimularConsole na linha de comando mostra no PC o menu e as opções do console (para conferir sem kit).
    return !FParse::Param(FCommandLine::Get(), TEXT("SimularConsole"));
#else
    return false;
#endif
}

FString UPDSInstanciaDoJogo::CaminhoDoProgresso() const
{
    return FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("Progresso.txt"));
}

namespace
{
// Só vale o texto que chegou ao fim (a última linha "fim=1"): o pedaço de uma gravação cortada no meio também tem
// "chave=valor", mas perderia as conquistas e as estatísticas do fim do texto; aí vale a reserva.
bool PareceProgresso(const TArray<uint8>& Bytes)
{
    return Bytes.Num() > 0
        && ProgressoInteiro(std::string(reinterpret_cast<const char*>(Bytes.GetData()), static_cast<size_t>(Bytes.Num())));
}
} // namespace

int32 UPDSInstanciaDoJogo::UsuarioDoSalvo()
{
    // O dono do salvo é o usuário que abriu o jogo (nos consoles, o usuário inicial; não necessariamente o índice 0).
    const FPlatformUserId Primeiro = IPlatformInputDeviceMapper::Get().GetPrimaryPlatformUser();
    const int32 Indice = FPlatformMisc::GetUserIndexForPlatformUser(Primeiro);
    return Indice >= 0 ? Indice : 0;
}

std::string UPDSInstanciaDoJogo::LerTextoSalvo(EResultadoDaLeitura& Resultado) const
{
    // O salvo da plataforma (o espaço de salvamento do PC, do PlayStation e do Xbox), do usuário que joga. Se o
    // principal estiver vazio ou cortado (o jogo caiu no meio da gravação), a reserva, gravada logo depois dele.
    const int32 Usuario = UsuarioDoSalvo();
    const FString Nomes[] = {NomeDoSalvo, NomeDaReserva};
    TArray<uint8> PrimeiroVeio;     // o primeiro que veio com bytes (o principal, senão a reserva), para a cópia
    Resultado = EResultadoDaLeitura::Novo;
    for (int32 Tentativa = 0; Tentativa < 3; ++Tentativa)
    {
        if (Tentativa > 0)
        {
            FPlatformProcess::Sleep(0.2f);   // o erro de leitura da plataforma pode ser passageiro
        }
        std::vector<FLeituraDoArquivo> Arquivos;
        for (const FString& Nome : Nomes)
        {
            FLeituraDoArquivo Arquivo;
            TArray<uint8> Bytes;
            Arquivo.Existe = UGameplayStatics::DoesSaveGameExist(Nome, Usuario);
            Arquivo.Leu = Arquivo.Existe && UGameplayStatics::LoadDataFromSlot(Bytes, Nome, Usuario);
            Arquivo.Parece = Arquivo.Leu && PareceProgresso(Bytes);
            if (Arquivo.Parece)
            {
                Resultado = EResultadoDaLeitura::Lido;
                return std::string(reinterpret_cast<const char*>(Bytes.GetData()), static_cast<size_t>(Bytes.Num()));
            }
            if (Arquivo.Leu && Bytes.Num() > 0 && PrimeiroVeio.Num() == 0)
            {
                PrimeiroVeio = Bytes;
            }
            Arquivos.push_back(Arquivo);
        }
        Resultado = AvaliarLeitura(Arquivos);
        if (!LerDeNovo(Resultado))
        {
            break;
        }
    }
    if (Resultado == EResultadoDaLeitura::Falhou)
    {
        UE_LOG(LogPunhos, Error, TEXT("O salvo existe, mas não foi lido: o jogo segue com o padrão e não grava por cima."));
        return std::string();
    }
    if (Resultado == EResultadoDaLeitura::Estragado)
    {
        // Uma cópia do que veio, para não perder de vez (e para entender o que houve); depois, do padrão. A cópia de
        // um estrago anterior não é apagada: vai para o primeiro nome livre. Sem a cópia, nada se grava por cima.
        if (PrimeiroVeio.Num() > 0)
        {
            FString NomeDaCopia;
            for (int32 Numero = 1; Numero <= 9 && NomeDaCopia.IsEmpty(); ++Numero)
            {
                const FString Tentado = NomeDoSalvo + TEXT("_Estragado") + (Numero > 1 ? FString::FromInt(Numero) : FString());
                if (!UGameplayStatics::DoesSaveGameExist(Tentado, Usuario))
                {
                    NomeDaCopia = Tentado;
                }
            }
            if (NomeDaCopia.IsEmpty() || !UGameplayStatics::SaveDataToSlot(PrimeiroVeio, NomeDaCopia, Usuario))
            {
                UE_LOG(LogPunhos, Error, TEXT("O salvo veio estragado e a cópia não foi gravada: o jogo segue com o padrão e não grava por cima."));
                Resultado = EResultadoDaLeitura::Falhou;
                return std::string();
            }
            UE_LOG(LogPunhos, Warning, TEXT("O salvo e a reserva vieram estragados: o jogo começa do padrão (cópia em %s)."), *NomeDaCopia);
        }
        else
        {
            UE_LOG(LogPunhos, Warning, TEXT("O salvo e a reserva vieram vazios: o jogo começa do padrão."));
        }
        return std::string();
    }
#if PLATFORM_DESKTOP
    // O arquivo de texto de antes (só no PC): lido uma vez; o primeiro Salvar o renomeia para .migrado.
    FString Antigo;
    if (FFileHelper::LoadFileToString(Antigo, *CaminhoDoProgresso()))
    {
        return std::string(TCHAR_TO_UTF8(*Antigo));
    }
#endif
    return std::string();
}

bool UPDSInstanciaDoJogo::SalvoNaoFoiLido() const
{
    return LeituraDoSalvo == EResultadoDaLeitura::Falhou;
}

bool UPDSInstanciaDoJogo::SalvoEstavaEstragado() const
{
    return LeituraDoSalvo == EResultadoDaLeitura::Estragado && !bAvisoDeEstragadoVisto;
}

void UPDSInstanciaDoJogo::AvisoDeEstragadoVisto()
{
    bAvisoDeEstragadoVisto = true;
}

void UPDSInstanciaDoJogo::Salvar() const
{
    if (bDesligando || !PodeGravarPorCima(LeituraDoSalvo))
    {
        return;     // o Shutdown já grava na hora; ou o salvo que existe não foi lido e não se grava por cima dele
    }
    const std::string Texto = EscreverProgresso(Progresso);
    if (PedirGravacao(Gravacao, Texto, FPlatformTime::Seconds()))
    {
        GravarEmSegundoPlano(Texto);
    }
}

void UPDSInstanciaDoJogo::SalvarNaHora(bool bReabrir) const
{
    if (!PodeGravarPorCima(LeituraDoSalvo))
    {
        return;
    }
    // Fecha a fila e espera a gravação em curso terminar (até 1 s), atendendo as respostas que chegam na thread do
    // jogo: gravar por cima de uma em curso poderia misturar os arquivos, ou deixar a velha por cima.
    FecharFila(Gravacao);
    const double Limite = FPlatformTime::Seconds() + 1.0;
    while (Gravacao.Gravando && FPlatformTime::Seconds() < Limite)
    {
        FTaskGraphInterface::Get().ProcessThreadUntilIdle(ENamedThreads::GameThread);
        // No PC, a resposta do SaveGameAsync genérico volta pelo relógio central (FTSTicker), não pela fila da thread do
        // jogo: sem atendê-lo aqui, a espera sempre gastava 1 s e não gravava. Nunca de dentro dele mesmo.
        if (!bAtendendoORelogio)
        {
            TGuardValue<bool> Atendendo(bAtendendoORelogio, true);
            FTSTicker::GetCoreTicker().Tick(0.f);
        }
        if (Gravacao.Gravando)
        {
            FPlatformProcess::Sleep(0.005f);
        }
    }
    const std::string Texto = EscreverProgresso(Progresso);
    if (Gravacao.Gravando)
    {
        // A em curso não terminou: não grava por cima. Se o jogo segue, o texto novo entra na fila depois dela.
        UE_LOG(LogPunhos, Warning, TEXT("A gravação em segundo plano não terminou a tempo: %s."),
            bReabrir ? TEXT("o progresso novo vai depois dela") : TEXT("o progresso desde a última gravação pode se perder"));
        if (bReabrir)
        {
            Gravacao.Fechada = false;
            PedirGravacao(Gravacao, Texto, FPlatformTime::Seconds());
        }
        return;
    }
    const bool bDeuCerto = GravarBytesNaHora(Texto);
    GravouNaHora(Gravacao, FPlatformTime::Seconds(), bDeuCerto, bReabrir);
    if (bDeuCerto)
    {
        TirarOArquivoAntigo();
    }
}

bool UPDSInstanciaDoJogo::GravarBytesNaHora(const std::string& Texto) const
{
    TArray<uint8> Bytes;
    Bytes.Append(reinterpret_cast<const uint8*>(Texto.data()), static_cast<int32>(Texto.size()));
    const int32 Usuario = UsuarioDoSalvo();
    // Duas cópias, uma depois da outra: se o jogo cair no meio de uma, a outra está inteira.
    const bool bPrincipal = UGameplayStatics::SaveDataToSlot(Bytes, NomeDoSalvo, Usuario);
    const bool bReserva = UGameplayStatics::SaveDataToSlot(Bytes, NomeDaReserva, Usuario);
    if (!bPrincipal || !bReserva)
    {
        UE_LOG(LogPunhos, Error, TEXT("Não consegui gravar o progresso (%s: %d, %s: %d)."), *NomeDoSalvo, bPrincipal ? 1 : 0,
            *NomeDaReserva, bReserva ? 1 : 0);
    }
    return bPrincipal && bReserva;
}

void UPDSInstanciaDoJogo::GravarEmSegundoPlano(const std::string& Texto) const
{
    // Pelo SaveGameAsync da plataforma (o mesmo caminho do AsyncSaveGameToSlot da Unreal): no PC, a implementação
    // genérica grava numa tarefa de trabalho; nos consoles, a API nativa de cada um. O usuário é resolvido aqui, na
    // thread do jogo. A resposta volta na thread do jogo; a instância pode já ter ido embora (jogo fechando).
    ISaveGameSystem* Sistema = IPlatformFeaturesModule::Get().GetSaveGameSystem();
    if (!Sistema)
    {
        QuandoGravou(GravarBytesNaHora(Texto));
        return;
    }
    TSharedRef<TArray<uint8>> Bytes = MakeShared<TArray<uint8>>();
    Bytes->Append(reinterpret_cast<const uint8*>(Texto.data()), static_cast<int32>(Texto.size()));
    const FPlatformUserId Usuario = FPlatformMisc::GetPlatformUserForUserIndex(UsuarioDoSalvo());
    const TWeakObjectPtr<const UPDSInstanciaDoJogo> Fraco(this);
    const FString Reserva = NomeDaReserva;
    const double Inicio = FPlatformTime::Seconds();
    InicioDaGravacaoEmCurso = Inicio;
    const auto Responder = [Fraco, Inicio](bool bDeuCerto)
    {
        const auto NaThreadDoJogo = [Fraco, Inicio, bDeuCerto]()
        {
            UE_LOG(LogPunhos, Log, TEXT("Progresso gravado em segundo plano em %.0f ms (%s)."),
                (FPlatformTime::Seconds() - Inicio) * 1000.0, bDeuCerto ? TEXT("certo") : TEXT("falhou"));
            // A que passou do tempo limite já foi dada por falha: a resposta atrasada não termina a gravação seguinte.
            const UPDSInstanciaDoJogo* Instancia = Fraco.Get();
            if (Instancia && Instancia->InicioDaGravacaoEmCurso == Inicio)
            {
                Instancia->InicioDaGravacaoEmCurso = -1.0;
                Instancia->QuandoGravou(bDeuCerto);
            }
        };
        if (IsInGameThread())
        {
            NaThreadDoJogo();
        }
        else
        {
            AsyncTask(ENamedThreads::GameThread, NaThreadDoJogo);
        }
    };
    // As duas cópias, uma depois da outra (a reserva só começa quando a principal terminou).
    Sistema->SaveGameAsync(false, *NomeDoSalvo, Usuario, Bytes,
        [Sistema, Bytes, Reserva, Responder](const FString& Nome, FPlatformUserId Quem, bool bPrincipal)
        {
            Sistema->SaveGameAsync(false, *Reserva, Quem, Bytes,
                [Responder, bPrincipal, Nome](const FString& NomeDaCopia, FPlatformUserId, bool bCopia)
                {
                    if (!bPrincipal || !bCopia)
                    {
                        UE_LOG(LogPunhos, Error, TEXT("Não consegui gravar o progresso em segundo plano (%s: %d, %s: %d)."),
                            *Nome, bPrincipal ? 1 : 0, *NomeDaCopia, bCopia ? 1 : 0);
                    }
                    Responder(bPrincipal && bCopia);
                });
        });
}

bool UPDSInstanciaDoJogo::PassarTempoDoSalvo(float DeltaSeconds)
{
    // O respiro antes de tentar de novo uma gravação que falhou.
    std::string Proximo;
    // A plataforma que não responde não deixa o aviso de "salvando" na tela para sempre, nem a fila parada: passou do
    // tempo limite, vale como falha (a nova tentativa vem depois do respiro).
    if (Gravacao.Gravando && InicioDaGravacaoEmCurso >= 0.0
        && FPlatformTime::Seconds() - InicioDaGravacaoEmCurso > TempoLimiteDaGravacao)
    {
        UE_LOG(LogPunhos, Warning, TEXT("A gravação em segundo plano passou de %.0f s sem resposta: conta como falha."),
            TempoLimiteDaGravacao);
        InicioDaGravacaoEmCurso = -1.0;
        QuandoGravou(false);
    }
    if (!bDesligando && PassarTempoDaGravacao(Gravacao, FPlatformTime::Seconds(), Proximo))
    {
        GravarEmSegundoPlano(Proximo);
    }
    return true;
}

void UPDSInstanciaDoJogo::QuandoGravou(bool bDeuCerto) const
{
    std::string Proximo;
    if (TerminouGravacao(Gravacao, bDeuCerto, FPlatformTime::Seconds(), Proximo))
    {
        GravarEmSegundoPlano(Proximo);
    }
    if (bDeuCerto)
    {
        TirarOArquivoAntigo();
    }
}

void UPDSInstanciaDoJogo::TirarOArquivoAntigo() const
{
#if PLATFORM_DESKTOP
    // Gravou no lugar novo: o arquivo de antes sai do caminho (senão ele voltaria se o salvo fosse apagado).
    const FString Antigo = CaminhoDoProgresso();
    if (IFileManager::Get().FileExists(*Antigo))
    {
        IFileManager::Get().Move(*(Antigo + TEXT(".migrado")), *Antigo, true);
    }
#endif
}

bool UPDSInstanciaDoJogo::MostrandoAvisoDeSalvando() const
{
    return AvisoDeSalvandoVisivel(Gravacao, FPlatformTime::Seconds());
}

bool UPDSInstanciaDoJogo::MostrandoErroAoSalvar() const
{
    return AvisoDeErroVisivel(Gravacao, FPlatformTime::Seconds());
}

// ── Menu ─────────────────────────────────────────────────────────────────────────────────

TArray<EPDSItemDoMenu> UPDSInstanciaDoJogo::GetItensDoMenu() const
{
    TArray<EPDSItemDoMenu> Itens;
    const EPlataforma Plataforma = EhPC() ? EPlataforma::PC : EPlataforma::Console;
    for (const EItemDoMenu Item : ItensDoMenu(Progresso, Plataforma))
    {
        Itens.Add(ParaItem(Item));
    }
    return Itens;
}

FText UPDSInstanciaDoJogo::GetNomeDoItemDoMenu(EPDSItemDoMenu Item)
{
    return FText::FromString(PDSTextoDaTela(NomeDoItemDoMenu(static_cast<EItemDoMenu>(static_cast<uint8>(Item)))));
}

EPDSDificuldade UPDSInstanciaDoJogo::GetDificuldade() const
{
    return ParaDificuldade(Progresso.Dificuldade);
}

void UPDSInstanciaDoJogo::PrepararEscolha(int32 Inicio, EPDSArena Arena)
{
    Escolha = FEscolha();
    FaseDeInicio = Inicio;
    bPrologoPendente = false;     // só o Novo jogo liga (depois desta chamada)
    bNovoJogoPendente = false;
    FaseVencidaAgora = 0;
    bFaseAvulsa = false;
    // Uma escolha nova é uma partida nova: o modo da arena de antes não passa para ela.
    bDesafioDoDia = false;
    bDesafioDosQuatro = false;
    ArenaDaEscolha = Arena;
    DiaDaEscolha = Hoje();
    for (bool& Tem : bTemSalvo) { Tem = false; }
    bVenceu = false;
    bEscolhaAberta = true;
    for (bool& Inclinado : bEixoDaEscolhaInclinado) { Inclinado = false; }
    AplicarControles();
    AoMudarEscolha.Broadcast();
}

void UPDSInstanciaDoJogo::NovoJogo(EPDSDificuldade Nivel, bool bCaminhoDoMestre)
{
    // A dificuldade e a volta nova só se gravam no ComecarLuta: voltar da escolha ao menu não apaga a volta salva.
    PrepararEscolha(1);
    NivelDoNovoJogo = ParaNivel(Nivel);
    bMestreDoNovoJogo = bCaminhoDoMestre;
    bNovoJogoPendente = true;
    bPrologoPendente = true;
}

bool UPDSInstanciaDoJogo::EscolherParaArena(EPDSArena Arena)
{
    if (Arena == EPDSArena::Nenhuma
        || (Arena == EPDSArena::DesafioDoDia && TabelaDeModificadores.empty())
        || (Arena == EPDSArena::DesafioDosQuatro && !DesafioDosQuatroLiberado()))
    {
        return false;
    }
    PrepararEscolha(Arena == EPDSArena::SalaDeTreino ? 0 : FaseDaSobrevivencia, Arena);
    return true;
}

bool UPDSInstanciaDoJogo::ConsumirPrologo()
{
    const bool bTinha = bPrologoPendente && !bFaseAvulsa;
    bPrologoPendente = false;
    return bTinha;
}

void UPDSInstanciaDoJogo::Continuar()
{
    // Sem volta para continuar (a última fase foi vencida, ou nem passou da 1), o menu nem mostra o item.
    const int32 Fase = FaseParaContinuar(Progresso);
    if (Fase >= 1)
    {
        PrepararEscolha(Fase);
    }
}

void UPDSInstanciaDoJogo::Sair()
{
    // Nos consoles quem fecha o jogo é o sistema (o menu nem mostra "Sair").
#if PLATFORM_DESKTOP
    UKismetSystemLibrary::QuitGame(this, nullptr, EQuitPreference::Quit, false);
#endif
}

void UPDSInstanciaDoJogo::ApagarProgresso()
{
    PDS::Regras::ApagarProgresso(Progresso);
    Salvar();
}

// ── Escolha ──────────────────────────────────────────────────────────────────────────────

void UPDSInstanciaDoJogo::MudarMonge(int32 Jogador, int32 Passo)
{
    PDS::Regras::MudarMonge(Escolha, NoNucleo(Jogador), Passo >= 0 ? 1 : -1);
    AoMudarEscolha.Broadcast();
}

void UPDSInstanciaDoJogo::AlternarAprendiz(int32 Jogador)
{
    PDS::Regras::AlternarAprendiz(Escolha, NoNucleo(Jogador));
    AoMudarEscolha.Broadcast();
}

bool UPDSInstanciaDoJogo::AlternarAprendizNaLuta(int32 Jogador)
{
    const bool bLigado = PDS::Regras::AlternarAprendizNaLuta(Escolha, NoNucleo(Jogador));
    AoMudarEscolha.Broadcast();
    return bLigado;
}

bool UPDSInstanciaDoJogo::EhAprendiz(int32 Jogador) const
{
    return PDS::Regras::EhAprendiz(Escolha, NoNucleo(Jogador));
}

void UPDSInstanciaDoJogo::MudarTraje(int32 Jogador, int32 Passo)
{
    PDS::Regras::MudarTraje(Escolha, NoNucleo(Jogador), Passo >= 0 ? 1 : -1, TabelaDeTrajes, Progresso.Conquistas.Ganhas);
    AoMudarEscolha.Broadcast();
}

FName UPDSInstanciaDoJogo::GetTrajeDoJogador(int32 Jogador) const
{
    const FTraje* Traje = TrajeDoJogador(Escolha, NoNucleo(Jogador), TabelaDeTrajes);
    return Traje ? FName(UTF8_TO_TCHAR(Traje->Id.c_str())) : NAME_None;
}

FText UPDSInstanciaDoJogo::GetNomeDoTrajeDoJogador(int32 Jogador) const
{
    const FTraje* Traje = TrajeDoJogador(Escolha, NoNucleo(Jogador), TabelaDeTrajes);
    return Traje ? FText::FromString(UTF8_TO_TCHAR(Traje->Nome.c_str())) : FText::GetEmpty();
}

TArray<FPDSTraje> UPDSInstanciaDoJogo::GetTrajesDoMonge(FName Monge) const
{
    TArray<FPDSTraje> Saida;
    const FText Escondido = FText::FromString(TEXT("???"));
    for (const FTraje& Traje : TrajesDoMonge(TabelaDeTrajes, std::string(TCHAR_TO_UTF8(*Monge.ToString()))))
    {
        FPDSTraje Novo;
        Novo.Id = FName(UTF8_TO_TCHAR(Traje.Id.c_str()));
        Novo.bLiberado = TrajeLiberado(Traje, Progresso.Conquistas.Ganhas);
        Novo.Nome = FText::FromString(UTF8_TO_TCHAR(Traje.Nome.c_str()));
        Novo.Descricao = FText::FromString(UTF8_TO_TCHAR(Traje.Descricao.c_str()));
        const FConquista* Conquista = nullptr;
        for (const FConquista& C : TabelaDeConquistas)
        {
            if (MesmoId(C.Id, Traje.Conquista))
            {
                Conquista = &C;
            }
        }
        if (Conquista)
        {
            // O nome e o que fazer: "Cem Sombras: derrote 100 inimigos".
            const std::string Como = Conquista->Descricao.empty() ? Conquista->Nome : Conquista->Nome + ": " + Conquista->Descricao;
            Novo.ComoLiberar = FText::FromString(UTF8_TO_TCHAR(Como.c_str()));
            // Conquista oculta ainda não ganha: o traje não entrega o final.
            if (Conquista->Oculta && !Novo.bLiberado)
            {
                Novo.Nome = Escondido;
                Novo.Descricao = Escondido;
                Novo.ComoLiberar = Escondido;
            }
        }
        Saida.Add(Novo);
    }
    return Saida;
}

void UPDSInstanciaDoJogo::ConfirmarMonge(int32 Jogador)
{
    PDS::Regras::ConfirmarMonge(Escolha, NoNucleo(Jogador));
    AoMudarEscolha.Broadcast();
}

bool UPDSInstanciaDoJogo::EntrarJogador(int32 Jogador)
{
    return EntrarJogadorCom(Jogador, false);
}

bool UPDSInstanciaDoJogo::EntrarJogadorCom(int32 Jogador, bool bNovatoNoControleZero)
{
    if (JogadorEntrou(Jogador))
    {
        return true;
    }
    // Precisa haver controle (ou teclado dividido) para ele, contando com ele dentro.
    if (!PodeJogarCom(Jogador, bNovatoNoControleZero))
    {
        return false;
    }
    // O arranjo de quem entra (com o novato no controle 0, o teclado fica sozinho com o 0); depois, com dois ou mais
    // dentro, o AplicarControles o mantém.
    if (TemTecladoParaJogar())
    {
        Arranjo = ArranjoDosControles(GetControlesConectados(), JogadoresNaEscolha(Escolha), Arranjo, bNovatoNoControleZero);
    }
    PDS::Regras::EntrarJogador(Escolha, NoNucleo(Jogador));
    AplicarControles();
    AoMudarEscolha.Broadcast();
    return JogadorEntrou(Jogador);
}

bool UPDSInstanciaDoJogo::VoltarNaEscolha(int32 Jogador)
{
    const bool bFica = PDS::Regras::VoltarNaEscolha(Escolha, NoNucleo(Jogador));
    AplicarControles();
    AoMudarEscolha.Broadcast();
    if (!bFica)
    {
        bEscolhaAberta = false;
        AoSairDaEscolha.Broadcast();
    }
    return bFica;
}

bool UPDSInstanciaDoJogo::JogadorEntrou(int32 Jogador) const
{
    return Jogador >= 0 && Jogador < MaximoDeJogadores && Escolha.Entrou[Jogador];
}

int32 UPDSInstanciaDoJogo::GetJogadoresNaEscolha() const
{
    return JogadoresNaEscolha(Escolha);
}

bool UPDSInstanciaDoJogo::EntrarNaLuta(int32 Jogador, bool bNoControleDoUm)
{
    if (bNoControleDoUm && (Jogador != 1 || !PodeEntrarNoControleDoUm()))
    {
        return false;
    }
    if (!EntrarJogadorCom(Jogador, bNoControleDoUm))
    {
        return false;
    }
    PDS::Regras::ConfirmarMonge(Escolha, NoNucleo(Jogador));
    return true;
}

// ── Controles ────────────────────────────────────────────────────────────────────────────

EPerfilDeDesempenho UPDSInstanciaDoJogo::PerfilDeDesempenho()
{
    static const EPerfilDeDesempenho Escolhido = []()
    {
        EPerfilDeDesempenho Perfil = PerfilDaPlataforma(TCHAR_TO_UTF8(*UGameplayStatics::GetPlatformName()));
        FString Pedido;
        if (FParse::Value(FCommandLine::Get(), TEXT("-Perfil="), Pedido))
        {
            EPerfilDeDesempenho Lido = Perfil;
            if (LerPerfilDeDesempenho(TCHAR_TO_UTF8(*Pedido.ToLower()), Lido))
            {
                Perfil = Lido;
            }
            else
            {
                UE_LOG(LogPunhos, Warning, TEXT("-Perfil=%s não existe (completo ou portatil); fica o da plataforma."), *Pedido);
            }
        }
        UE_LOG(LogPunhos, Log, TEXT("Perfil de desempenho: %s."), UTF8_TO_TCHAR(NomeDoPerfilDeDesempenho(Perfil)));
        return Perfil;
    }();
    return Escolhido;
}

const FLimitesDeEfeitos& UPDSInstanciaDoJogo::LimitesDeEfeitos()
{
    static const FLimitesDeEfeitos Limites = LimitesDoPerfil(PerfilDeDesempenho());
    return Limites;
}

UNiagaraComponent* UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraComponent* Efeito)
{
    if (Efeito)
    {
        Efeito->SetVariableFloat(TEXT("EscalaDeEfeitos"), GetEscalaDeEfeitos());
    }
    return Efeito;
}

float UPDSInstanciaDoJogo::GetEscalaDeEfeitos()
{
    return LimitesDeEfeitos().EscalaDeEfeitos;
}

bool UPDSInstanciaDoJogo::ConfirmarADireitaNaPlataforma()
{
    return FParse::Param(FCommandLine::Get(), TEXT("ConfirmarADireita"))
        || ConfirmarFicaADireita(TCHAR_TO_UTF8(*FPlatformInput::GetGamepadAcceptKey().GetFName().ToString()));
}

bool UPDSInstanciaDoJogo::TemTecladoParaJogar()
{
    // Só no PC. O -SimularConsole não simula os controles: no PC o teclado continua valendo (só o menu e as opções
    // ficam como no console).
#if PLATFORM_DESKTOP
    return true;
#else
    return false;
#endif
}

int32 UPDSInstanciaDoJogo::GetControlesConectados() const
{
    if (const int32 Fingidos = CVarPDSControles.GetValueOnGameThread(); Fingidos >= 0)
    {
        return Fingidos;
    }
    // No PC, todo aparelho conectado menos o padrão (teclado e mouse). No console a distribuição não usa esta conta
    // (ver JogadoresComControle).
    IPlatformInputDeviceMapper& Mapa = IPlatformInputDeviceMapper::Get();
    TArray<FInputDeviceId> Aparelhos;
    Mapa.GetAllConnectedInputDevices(Aparelhos);
    const FInputDeviceId Padrao = Mapa.GetDefaultInputDevice();
    int32 Controles = 0;
    // No Windows o controle N costuma ficar com o aparelho N e o usuário N: o controle 0 divide o aparelho 0 com o
    // teclado e não entra na conta acima. Se todo aparelho conectado segue essa regra e há controle ligado, ele conta.
    bool bIdsDosUsuarios = true;
    for (const FInputDeviceId& Aparelho : Aparelhos)
    {
        if (Aparelho == Padrao)
        {
            continue;
        }
        ++Controles;
        const int32 IndiceDoDono = FPlatformMisc::GetUserIndexForPlatformUser(Mapa.GetUserForInputDevice(Aparelho));
        bIdsDosUsuarios = bIdsDosUsuarios && IndiceDoDono == Aparelho.GetId();
    }
    const int32 ForaOPadrao = Controles;
    const bool bAlgumControle = FSlateApplication::IsInitialized() && FSlateApplication::Get().IsGamepadAttached();
    if (bIdsDosUsuarios && bAlgumControle)
    {
        ++Controles;
    }
    // A conta vai ao log quando muda: no PC, conferir com 0, 1 e 2 controles (PC-10).
    if (Controles != ControlesNoLog)
    {
        ControlesNoLog = Controles;
        UE_LOG(LogPunhos, Log, TEXT("Controles conectados: %d (aparelhos fora o padrão: %d; ids iguais aos dos usuários: %s; algum controle ligado: %s)."),
            Controles, ForaOPadrao, bIdsDosUsuarios ? TEXT("sim") : TEXT("não"), bAlgumControle ? TEXT("sim") : TEXT("não"));
    }
    return Controles;
}

std::vector<bool> UPDSInstanciaDoJogo::JogadoresComControle() const
{
    // No console: quem tem algum aparelho conectado no usuário da plataforma dele (o do LocalPlayer, se já existe;
    // senão o usuário de mesmo índice). Todos os aparelhos do usuário, contando só os conectados.
    IPlatformInputDeviceMapper& Mapa = IPlatformInputDeviceMapper::Get();
    std::vector<bool> ComControle;
    for (int32 Jogador = 0; Jogador < PDS::Regras::MaximoDeJogadores; ++Jogador)
    {
        const ULocalPlayer* Local = GetLocalPlayerByIndex(Jogador);
        const FPlatformUserId Usuario = Local ? Local->GetPlatformUserId() : FPlatformMisc::GetPlatformUserForUserIndex(Jogador);
        TArray<FInputDeviceId> Aparelhos;
        Mapa.GetAllInputDevicesForUser(Usuario, Aparelhos);
        bool bConectado = false;
        for (const FInputDeviceId Aparelho : Aparelhos)
        {
            bConectado = bConectado || Mapa.GetInputDeviceConnectionState(Aparelho) == EInputDeviceConnectionState::Connected;
        }
        ComControle.push_back(bConectado);
    }
    return ComControle;
}

FDistribuicao UPDSInstanciaDoJogo::Distribuir(int32 Jogadores, EArranjoDosControles Com) const
{
    return TemTecladoParaJogar() ? DistribuirControles(GetControlesConectados(), Jogadores, Com)
                                 : DistribuirControlesNoConsole(JogadoresComControle(), Jogadores);
}

EArranjoDosControles UPDSInstanciaDoJogo::ArranjoAgora() const
{
    return ArranjoDosControles(GetControlesConectados(), JogadoresNaEscolha(Escolha), Arranjo, false);
}

void UPDSInstanciaDoJogo::AplicarControles()
{
    // Com o 0 sozinho o arranjo segue os controles conectados; com mais gente, fica o da partida (regra do núcleo).
    if (TemTecladoParaJogar())
    {
        Arranjo = ArranjoAgora();
    }
    const FDistribuicao Distribuicao = Distribuir(JogadoresNaEscolha(Escolha), Arranjo);
    const bool bEraDividido = bTecladoDividido;
    bTecladoDividido = !Distribuicao.Jogadores.empty() && Distribuicao.Jogadores[0].Teclado == ETeclado::Setas;
    // "Skip Assigning Gamepad to Player 1": o controle 0 vai para o jogador 1 (o teclado fica sozinho com o 0).
    GetMutableDefault<UGameMapsSettings>()->bOffsetPlayerGamepadIds = Distribuicao.ControlesDepoisDoTeclado;
    // Quem joga com o quê mudou: o desenho dos botões de cada um pode ter mudado junto.
    DistribuicaoDosControles = Distribuicao;
    RecalcularFamilias();
    // O perfil de teclas dos jogadores 1 e 2 mudou (setas e WASD, ou o teclado inteiro): as marcas das dicas também.
    if (bTecladoDividido != bEraDividido)
    {
        AoMudarTeclas.Broadcast();
    }
}

bool UPDSInstanciaDoJogo::PodeJogar(int32 Jogador) const
{
    return PodeJogarCom(Jogador, false);
}

bool UPDSInstanciaDoJogo::PodeJogarCom(int32 Jogador, bool bNovatoNoControleZero) const
{
    const int32 Dentro = JogadoresNaEscolha(Escolha);
    const int32 Contando = JogadorEntrou(Jogador) ? Dentro : Dentro + 1;
    const EArranjoDosControles Com = TemTecladoParaJogar()
        ? ArranjoDosControles(GetControlesConectados(), Dentro, Arranjo, bNovatoNoControleZero) : Arranjo;
    const FDistribuicao Distribuicao = Distribuir(FMath::Max(Contando, Jogador + 1), Com);
    return Jogador >= 0 && static_cast<size_t>(Jogador) < Distribuicao.Jogadores.size()
        && Distribuicao.Jogadores[static_cast<size_t>(Jogador)].Pode;
}

bool UPDSInstanciaDoJogo::PodeEntrarNoControleDoUm() const
{
    return TemTecladoParaJogar() && UmEstaNoTeclado() && JogadoresNaEscolha(Escolha) == 1 && JogadorEntrou(0)
        && !JogadorEntrou(1) && ArranjoAgora() == EArranjoDosControles::ControleNoUm;
}

int32 UPDSInstanciaDoJogo::GetJogadorDoAparelhoQueCaiu(FPlatformUserId Usuario) const
{
    if (!TemTecladoParaJogar())
    {
        return -1;
    }
    // No PC, o controle N é do usuário N; o jogador que joga com ele sai da distribuição da partida.
    const int32 Controle = FPlatformMisc::GetUserIndexForPlatformUser(Usuario);
    for (int32 Jogador = 0; Jogador < static_cast<int32>(DistribuicaoDosControles.Jogadores.size()); ++Jogador)
    {
        if (DistribuicaoDosControles.Jogadores[static_cast<size_t>(Jogador)].Controle == Controle)
        {
            return Jogador;
        }
    }
    return -1;
}

// ── O ouvido das teclas ──────────────────────────────────────────────────────────────────

int32 UPDSInstanciaDoJogo::JogadorDoAparelho(int32 Usuario, bool bDoControle, bool bDoWasd) const
{
    if (!TemTecladoParaJogar())
    {
        // No console cada controle é de um usuário, e o jogador N é o usuário N (DistribuirControlesNoConsole).
        return Usuario >= 0 && Usuario < PDS::Regras::MaximoDeJogadores ? Usuario : -1;
    }
    const EArranjoDosControles Agora = ArranjoAgora();
    if (!bDoControle)
    {
        return Agora == EArranjoDosControles::Dividido && bDoWasd ? 1 : 0;
    }
    if (Agora == EArranjoDosControles::Dividido)
    {
        return -1;      // os dois no teclado: controle ligado depois espera a próxima partida
    }
    const int32 Jogador = Usuario + (Agora == EArranjoDosControles::TecladoSozinho ? 1 : 0);
    return Usuario >= 0 && Jogador < PDS::Regras::MaximoDeJogadores ? Jogador : -1;
}

bool UPDSInstanciaDoJogo::OuviuTecla(const FKeyEvent& Evento)
{
    const FKey Tecla = Evento.GetKey();
    const bool bDoControle = Tecla.IsGamepadKey();
    const int32 Usuario = static_cast<int32>(Evento.GetUserIndex());
    const FTeclaNaEscolha DaTecla = TeclaNaEscolha(TCHAR_TO_UTF8(*Tecla.GetFName().ToString()), TeclasFixas.ConfirmarADireita);
    // O confirmar seguro de qualquer aparelho (os créditos andam mais rápido).
    if (DaTecla.Comando == EComandoDaEscolha::Confirmar)
    {
        ConfirmarSegurados.AddUnique(TPair<int32, FKey>(Usuario, Tecla));
    }
    FTeclaNaEscolha Lida;
    if (bEscolhaAberta && !Evento.IsRepeat())
    {
        Lida = DaTecla;
    }
    // Quem chega e confirma no controle 0, com o 0 no teclado: vale o que o 0 usava antes desta tecla.
    const bool bNovato = bDoControle && Usuario == 0 && Lida.Comando == EComandoDaEscolha::Confirmar
        && PodeEntrarNoControleDoUm();
    if (Usuario == 0)
    {
        const double Agora = FPlatformTime::Seconds();
        if (!bDoControle)
        {
            UltimaTeclaDoTeclado = Agora;
        }
        else if (Tecla != EKeys::Gamepad_Special_Right)
        {
            UltimoUsoDoControleZero = Agora;
        }
    }
    // As iniciais do placar na tela: as letras de qualquer jogador (segurar o direcional passa as letras).
    if (bIniciaisNaTela && bEscrevendoIniciais && DaTecla.Comando != EComandoDaEscolha::Nenhum)
    {
        return ComandarIniciais(JogadorDoAparelho(Usuario, bDoControle, DaTecla.DoWasd), DaTecla.Comando, Evento.IsRepeat());
    }
    if (Lida.Comando == EComandoDaEscolha::Nenhum)
    {
        return false;
    }
    return ComandarEscolha(bNovato ? 1 : JogadorDoAparelho(Usuario, bDoControle, Lida.DoWasd), Lida.Comando, bNovato);
}

void UPDSInstanciaDoJogo::SoltouTecla(const FKeyEvent& Evento)
{
    ConfirmarSegurados.Remove(TPair<int32, FKey>(static_cast<int32>(Evento.GetUserIndex()), Evento.GetKey()));
}

bool UPDSInstanciaDoJogo::OuviuEixo(const FAnalogInputEvent& Evento)
{
    const FKey Tecla = Evento.GetKey();
    const int32 Usuario = static_cast<int32>(Evento.GetUserIndex());
    const float Valor = Evento.GetAnalogValue();
    if (Usuario == 0 && Tecla.IsGamepadKey() && FMath::Abs(Valor) >= 0.5f)
    {
        UltimoUsoDoControleZero = FPlatformTime::Seconds();
    }
    const bool bNasIniciais = bIniciaisNaTela && bEscrevendoIniciais;
    if ((!bEscolhaAberta && !bNasIniciais) || Tecla != EKeys::Gamepad_LeftX || Usuario < 0
        || Usuario >= PDS::Regras::MaximoDeJogadores)
    {
        return false;
    }
    // O analógico troca o monge uma vez por inclinada: precisa voltar ao meio para trocar de novo.
    bool& Inclinado = bEixoDaEscolhaInclinado[Usuario];
    if (FMath::Abs(Valor) < 0.3f)
    {
        Inclinado = false;
        return false;
    }
    if (Inclinado || FMath::Abs(Valor) < 0.6f)
    {
        return false;
    }
    Inclinado = true;
    const EComandoDaEscolha Comando = Valor > 0.f ? EComandoDaEscolha::Direita : EComandoDaEscolha::Esquerda;
    if (bNasIniciais)
    {
        return ComandarIniciais(JogadorDoAparelho(Usuario, true, false), Comando, false);
    }
    return ComandarEscolha(JogadorDoAparelho(Usuario, true, false), Comando, false);
}

void UPDSInstanciaDoJogo::OuviuClique()
{
    UltimaTeclaDoTeclado = FPlatformTime::Seconds();
}

bool UPDSInstanciaDoJogo::ComandarEscolha(int32 Jogador, EComandoDaEscolha Comando, bool bNovatoNoControleZero)
{
    if (Jogador < 0 || Jogador >= PDS::Regras::MaximoDeJogadores)
    {
        return false;
    }
    if (Comando == EComandoDaEscolha::Confirmar)
    {
        // Quem está fora entra; quem está dentro confirma o monge.
        if (!JogadorEntrou(Jogador))
        {
            EntrarJogadorCom(Jogador, bNovatoNoControleZero);
        }
        else
        {
            ConfirmarMonge(Jogador);
        }
        return true;
    }
    if (Comando == EComandoDaEscolha::Voltar)
    {
        if (JogadorEntrou(Jogador))
        {
            VoltarNaEscolha(Jogador);
        }
        return true;
    }
    // Trocar o monge e o traje: só quem está dentro e ainda não confirmou (as regras já ignoram o resto).
    if (!JogadorEntrou(Jogador))
    {
        return true;
    }
    switch (Comando)
    {
    case EComandoDaEscolha::Esquerda:    MudarMonge(Jogador, -1); break;
    case EComandoDaEscolha::Direita:     MudarMonge(Jogador, 1); break;
    case EComandoDaEscolha::TrajeAcima:  MudarTraje(Jogador, -1); break;
    case EComandoDaEscolha::TrajeAbaixo: MudarTraje(Jogador, 1); break;
    case EComandoDaEscolha::Aprendiz:    AlternarAprendiz(Jogador); break;
    default: break;
    }
    return true;
}

bool UPDSInstanciaDoJogo::EscolhaPronta() const
{
    return PDS::Regras::EscolhaPronta(Escolha);
}

FName UPDSInstanciaDoJogo::GetMonge(int32 Jogador) const
{
    const std::string Monge = MongeDoJogador(Escolha, NoNucleo(Jogador));
    return Monge.empty() ? NAME_None : FName(UTF8_TO_TCHAR(Monge.c_str()));
}

const FLutador* UPDSInstanciaDoJogo::AcharLutadorDaTabela(FName IdDoLutador) const
{
    // Sem diferenciar maiúsculas: os ids da tabela têm maiúscula no meio ("loboRaiz", "mestreSombra").
    const std::string Id(TCHAR_TO_UTF8(*IdDoLutador.ToString()));
    for (const FLutador& L : LutadoresDoBestiario)
    {
        if (MesmoId(L.Id, Id))
        {
            return &L;
        }
    }
    return nullptr;
}

FText UPDSInstanciaDoJogo::GetNomeDoLutador(FName IdDoLutador) const
{
    const FLutador* L = AcharLutadorDaTabela(IdDoLutador);
    return L ? FText::FromString(UTF8_TO_TCHAR(L->Nome.c_str())) : FText::GetEmpty();
}

FText UPDSInstanciaDoJogo::GetTituloDoLutador(FName IdDoLutador) const
{
    const FLutador* L = AcharLutadorDaTabela(IdDoLutador);
    return L ? FText::FromString(UTF8_TO_TCHAR(L->Titulo.c_str())) : FText::GetEmpty();
}

bool UPDSInstanciaDoJogo::JogadorConfirmou(int32 Jogador) const
{
    return JogadorEntrou(Jogador) && Escolha.Confirmou[Jogador];
}

bool UPDSInstanciaDoJogo::ComecarLuta()
{
    if (!EscolhaPronta())
    {
        return false;
    }
    // A escolha fecha aqui, mesmo se a fase não abrir: o ouvido das teclas não pode ficar com o Enter do menu.
    bEscolhaAberta = false;
    // A escolha aberta para uma arena abre a arena. Uma partida é o que começa aqui, pela escolha dos monges: o "de
    // novo" e o Recomeçar continuam a mesma, e a sala de treino não é partida.
    const EPDSArena Arena = ArenaDaEscolha;
    ArenaDaEscolha = EPDSArena::Nenhuma;
    if (Arena == EPDSArena::SalaDeTreino)
    {
        return AbrirSalaDeTreino();
    }
    if (Arena != EPDSArena::Nenhuma)
    {
        const bool bAbriu = Arena == EPDSArena::Sobrevivencia ? AbrirSobrevivencia()
            : Arena == EPDSArena::DesafioDoDia ? AbrirDesafioDoDiaEm(DiaDaEscolha)
            : AbrirDesafioDosQuatro();
        if (bAbriu)
        {
            ++Progresso.Estatisticas.Partidas;
        }
        return bAbriu;
    }
    if (bNovoJogoPendente)
    {
        bNovoJogoPendente = false;
        Progresso.Dificuldade = NivelDoNovoJogo;
        ComecarVolta(Progresso, bMestreDoNovoJogo);
        ExperienciaDaUltimaFase = 0;
    }
    ++Progresso.Estatisticas.Partidas;
    Salvar();
    return AbrirFase(FaseDeInicio);
}

// ── Fases ────────────────────────────────────────────────────────────────────────────────

bool UPDSInstanciaDoJogo::AbrirFase(int32 Fase)
{
    FString Mapa;
    if (!PrepararFase(Fase, Mapa))
    {
        return false;
    }
    UGameplayStatics::OpenLevel(this, FName(*Mapa));
    return true;
}

bool UPDSInstanciaDoJogo::EntrarNaProximaFase()
{
    FString Mapa;
    if (ProximaFase <= 0 || !PrepararFase(ProximaFase, Mapa))
    {
        return false;
    }
    // Nenhum mapa abre: a tela de carregamento não é deste momento.
    bMostrarCarregamento = false;
    return true;
}

bool UPDSInstanciaDoJogo::PrepararFase(int32 Fase, FString& Mapa)
{
    const FString Caminho = FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Fases.csv"));
    FString Texto;
    if (!PDSCarregarTabela(Texto, Caminho))
    {
        UE_LOG(LogPunhos, Error, TEXT("Não consegui ler %s."), *Caminho);
        return false;
    }
    std::vector<std::string> Erros;
    const std::vector<FFase> Fases = LerFases(std::string(TCHAR_TO_UTF8(*Texto)), Erros);
    for (const std::string& Erro : Erros)
    {
        UE_LOG(LogPunhos, Error, TEXT("Fases.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }
    const FFase* Linha = AcharFase(Fases, Fase);
    if (!Linha || Linha->Mapa.empty())
    {
        UE_LOG(LogPunhos, Error, TEXT("A fase %d não tem mapa em Data/Fases.csv."), Fase);
        return false;
    }
    // Recomeçar a fase que acabou de ser vencida: cada um volta ao que trouxe para ela.
    if (FaseVencidaAgora > 0 && Fase == FaseVencidaAgora && Fase == FaseAtual)
    {
        for (int32 i = 0; i < MaximoDeJogadores; ++i)
        {
            Salvos[i] = SalvosDaEntrada[i];
            bTemSalvo[i] = bTemSalvoDaEntrada[i];
        }
        bVenceu = false;
    }
    // O caminho (experiência, finalizados, poupados) também volta ao da entrada a cada recomeço da mesma fase, vencida
    // ou não: senão a experiência da vitória e os destinos da tentativa perdida contam duas vezes. Entrar numa fase
    // nova (ou vir do menu) guarda o caminho de agora como o da entrada.
    if (FaseAtual > 0 && Fase == FaseAtual && bTemCaminhoDaEntrada)
    {
        Progresso.Caminho = CaminhoDaEntrada;
        if (!bFaseAvulsa && Progresso.FaseDaVolta == 0 && FaseVencidaAgora == Fase)
        {
            // A última fase, recomeçada: a volta ainda não acabou. A avulsa não tem volta (vencê-la de novo não
            // reabre o Continuar de uma história já vencida).
            Progresso.FaseDaVolta = Fase;
        }
    }
    else
    {
        CaminhoDaEntrada = Progresso.Caminho;
        bTemCaminhoDaEntrada = true;
    }
    FaseVencidaAgora = 0;
    FaseAtual = Fase;
    FecharIniciais();
    bEntradaParaMostrar = false;     // outra partida começou: o menu não mostra o placar da de antes
    LimparMostrador(MostradorDeDicas);
    AplicarControles();
    SortearFraseDoCarregamento(Fase, UTF8_TO_TCHAR(Linha->Nome.c_str()));
    Mapa = UTF8_TO_TCHAR(Linha->Mapa.c_str());
    return true;
}

void UPDSInstanciaDoJogo::IrParaMenu()
{
    // Sair no meio de uma fase não vencida (pela pausa ou no fim de jogo): o caminho volta ao da entrada. O "Continuar"
    // recomeça a fase do começo, e os finalizados e poupados da tentativa largada não contam para o final.
    if (FaseAtual > 0 && FaseVencidaAgora != FaseAtual && bTemCaminhoDaEntrada)
    {
        Progresso.Caminho = CaminhoDaEntrada;
    }
    bTemCaminhoDaEntrada = false;
    FaseAtual = 0;
    bEscolhaAberta = false;
    bDesafioDoDia = false;
    bDesafioDosQuatro = false;
    bFaseAvulsa = false;
    ArenaDaEscolha = EPDSArena::Nenhuma;
    FecharIniciais();
    LimparMostrador(MostradorDeDicas);
    ComecarCreditos();
    // O menu carrega sem a tela (é leve, e não há fase para contar).
    bMostrarCarregamento = false;
    // Quem sai pela pausa leva o que a fase somou (tempo, itens, quedas, inimigos) até o arquivo.
    Salvar();
    UGameplayStatics::OpenLevel(this, MapaDoMenu);
}

void UPDSInstanciaDoJogo::FecharIniciais()
{
    // Saiu do mapa com a tela de iniciais aberta: fica o que já estava escrito, e a edição não passa para a próxima partida.
    if (!bEscrevendoIniciais)
    {
        return;
    }
    EscreverIniciaisNaLinha();
    if (IniciaisValidas(EditorDeIniciais.Letras))
    {
        Progresso.Placar.UltimasIniciais = EditorDeIniciais.Letras;
    }
    bEscrevendoIniciais = false;
    bIniciaisNaTela = false;
    DonoDasIniciais = -1;
    PosicaoEmEdicao = -1;
    EditorDeIniciais = FEditorDeIniciais();
    Salvar();
}

bool UPDSInstanciaDoJogo::RegistrarFaseConcluida(int32 Fase, const TArray<APDSLutador*>& Jogadores, const TArray<int32>& Vidas,
    bool bContinuou)
{
    // Os pontos feitos nesta fase (o que cada um tem agora menos o que trouxe) viram experiência do grupo. Quem
    // continuou (PC-58) voltou com 0 pontos: tudo o que tem agora foi feito nesta fase.
    int64 PontosNaFase = 0;
    for (int32 i = 0; i < Jogadores.Num() && i < MaximoDeJogadores; ++i)
    {
        if (Jogadores[i] && Jogadores[i]->Combate)
        {
            const int64 Trouxe = (bTemSalvo[i] && !bContinuou) ? Salvos[i].Pontos : 0;
            PontosNaFase += FMath::Max<int64>(0, Jogadores[i]->Combate->GetPontos() - Trouxe);
        }
    }
    const FRegrasDaPartida DaPartida = RegrasDaPartida(bFaseAvulsa);
    ExperienciaDaUltimaFase = DaPartida.ContaNoCaminho ? GanharExperiencia(Progresso.Caminho, PontosNaFase) : 0;

    // Ninguém caiu na fase nem terminou com menos vidas do que trouxe: fase sem perder vida (continuar é ter perdido
    // todas). As quedas contam também: quem entrou com 0 vidas e foi levantado não perde vida, mas caiu.
    bool bSemPerderVida = !bContinuou;
    for (int32 i = 0; i < Jogadores.Num() && i < MaximoDeJogadores; ++i)
    {
        const int32 Trouxe = bTemSalvo[i] ? Salvos[i].Vidas : VidasIniciais;
        if (Jogadores[i] && Vidas.IsValidIndex(i) && Vidas[i] < Trouxe)
        {
            bSemPerderVida = false;
        }
        if (Jogadores[i] && Jogadores[i]->Combate && Jogadores[i]->Combate->Ficha.Quedas > 0)
        {
            bSemPerderVida = false;
        }
    }
    if (bSemPerderVida)
    {
        SomarMedida(Progresso.Conquistas, "fasesSemMorrer", 1);
    }

    for (int32 i = 0; i < MaximoDeJogadores; ++i)
    {
        SalvosDaEntrada[i] = Salvos[i];
        bTemSalvoDaEntrada[i] = bTemSalvo[i];
    }
    FaseVencidaAgora = Fase;
    for (bool& Tem : bTemSalvo) { Tem = false; }
    for (int32 i = 0; i < Jogadores.Num() && i < MaximoDeJogadores; ++i)
    {
        const APDSLutador* Jogador = Jogadores[i];
        if (!Jogador || !Jogador->Combate)
        {
            continue;
        }
        FJogadorSalvo& Salvo = Salvos[i];
        Salvo.Vidas = Vidas.IsValidIndex(i) ? Vidas[i] : VidasIniciais;
        Salvo.Chi = Jogador->Combate->GetChi();
        Salvo.Vida = Jogador->Combate->GetVida();
        Salvo.Pontos = Jogador->Combate->GetPontos();
        bTemSalvo[i] = true;
    }

    ++Progresso.Estatisticas.FasesConcluidas;
    const bool bUltima = Fase >= UltimaFase;
    if (!DaPartida.AvancaNaHistoria)
    {
        // Avulsa: volta ao menu, sem levar nada para outra fase.
        for (bool& Tem : bTemSalvo) { Tem = false; }
        ProximaFase = 0;
    }
    else if (bUltima)
    {
        ++Progresso.Estatisticas.Vitorias;
        int64 Melhor = 0;
        for (int32 i = 0; i < MaximoDeJogadores; ++i)
        {
            Melhor = bTemSalvo[i] ? FMath::Max<int64>(Melhor, Salvos[i].Pontos) : Melhor;
        }
        RegistrarRecorde(Progresso, Melhor);
        // O placar é do grupo: a soma de todos.
        int64 DoGrupo = 0;
        for (int32 i = 0; i < MaximoDeJogadores; ++i)
        {
            DoGrupo += bTemSalvo[i] ? Salvos[i].Pontos : 0;
        }
        AnotarNoPlacar(EPDSModoDoPlacar::Historia, DoGrupo, UltimaFase);
        ProximaFase = 0;
        bVenceu = true;
        TerminarVolta(Progresso);
        SomarMedida(Progresso.Conquistas, FinalDaHistoria(Progresso.Caminho) == EFinal::Raiva ? "final.raiva" : "final.disciplina", 1);
        if (Progresso.Dificuldade == ENivelDeDificuldade::Dificil)
        {
            SomarMedida(Progresso.Conquistas, "vitoria.dificil", 1);
        }
        if (Progresso.CaminhoDoMestre)
        {
            SomarMedida(Progresso.Conquistas, "vitoria.mestre", 1);
        }
    }
    else
    {
        RegistrarFaseAlcancada(Progresso, Fase + 1);
        ProximaFase = Fase + 1;
    }
    ConferirAgora();
    Salvar();
    return bUltima && DaPartida.ContaVitoria;     // avulsa: a última fase não toca o final
}

void UPDSInstanciaDoJogo::IrParaProximaFase()
{
    if (ProximaFase > 0 && AbrirFase(ProximaFase))
    {
        return;
    }
    IrParaMenu();
}

bool UPDSInstanciaDoJogo::RegistrarFimDeJogo(int64 Pontos)
{
    for (bool& Tem : bTemSalvo) { Tem = false; }
    const bool bRecorde = RegistrarRecorde(Progresso, Pontos);
    Salvar();
    return bRecorde;
}

int32 UPDSInstanciaDoJogo::AnotarNoPlacar(EPDSModoDoPlacar Modo, int64 Pontos, int32 Alcance)
{
    // Uma edição ainda aberta (não devia haver) fecha antes: a posição dela mudaria com a linha nova, e as iniciais
    // dela são as últimas usadas da linha nova.
    FecharIniciais();
    FLinhaDoPlacar Linha;
    Linha.Iniciais = Progresso.Placar.UltimasIniciais;
    Linha.Pontos = Pontos;
    Linha.Alcance = FMath::Max(0, Alcance);
    Linha.Jogadores = FMath::Clamp(JogadoresNaEscolha(Escolha), 1, MaximoDeJogadores);
    for (int32 Jogador = 1; Jogador <= MaximoDeJogadores; ++Jogador)
    {
        const std::string Monge = MongeDoJogador(Escolha, Jogador);
        if (!Monge.empty())
        {
            Linha.Monges += (Linha.Monges.empty() ? "" : "+") + Monge;
        }
    }
    const int32 Posicao = InserirNoPlacar(Progresso.Placar, static_cast<EModoDoPlacar>(Modo), Linha);
    if (Posicao < 0)
    {
        return -1;
    }
    // Sem tela que ouça (o WBP_Iniciais ainda não montado), a linha fica com as últimas iniciais: quem espera as
    // iniciais (a ida ao menu depois da vitória) não espera para sempre.
    EditorDeIniciais = ComecarIniciais(Progresso.Placar.UltimasIniciais);
    bEscrevendoIniciais = AoEntrarNoPlacar.IsBound();
    bIniciaisNaTela = false;
    DonoDasIniciais = -1;
    ModoEmEdicao = Modo;
    PosicaoEmEdicao = Posicao;
    bEntradaParaMostrar = true;
    ModoParaMostrar = Modo;
    PosicaoParaMostrar = Posicao;
    Salvar();
    AoEntrarNoPlacar.Broadcast(Modo, Posicao);
    return Posicao;
}

TArray<FPDSLinhaDoPlacar> UPDSInstanciaDoJogo::GetPlacar(EPDSModoDoPlacar Modo) const
{
    TArray<FPDSLinhaDoPlacar> Saida;
    for (const FLinhaDoPlacar& Linha : Progresso.Placar.Linhas[static_cast<int32>(Modo)])
    {
        FPDSLinhaDoPlacar Nova;
        Nova.Iniciais = UTF8_TO_TCHAR(Linha.Iniciais.c_str());
        Nova.Pontos = Linha.Pontos;
        Nova.Alcance = Linha.Alcance;
        Nova.Jogadores = Linha.Jogadores;
        TArray<FString> Partes;
        FString(UTF8_TO_TCHAR(Linha.Monges.c_str())).ParseIntoArray(Partes, TEXT("+"));
        for (const FString& Parte : Partes)
        {
            Nova.Monges.Add(FName(*Parte));
        }
        Saida.Add(Nova);
    }
    return Saida;
}

FString UPDSInstanciaDoJogo::GetIniciaisEmEdicao() const
{
    return UTF8_TO_TCHAR(EditorDeIniciais.Letras.c_str());
}

void UPDSInstanciaDoJogo::EscreverIniciaisNaLinha()
{
    std::vector<FLinhaDoPlacar>& Linhas = Progresso.Placar.Linhas[static_cast<int32>(ModoEmEdicao)];
    if (PosicaoEmEdicao >= 0 && PosicaoEmEdicao < static_cast<int32>(Linhas.size()))
    {
        Linhas[static_cast<size_t>(PosicaoEmEdicao)].Iniciais = EditorDeIniciais.Letras;
    }
}

void UPDSInstanciaDoJogo::MudarLetraDoPlacar(int32 Passo)
{
    if (!bEscrevendoIniciais)
    {
        return;
    }
    MudarLetra(EditorDeIniciais, Passo >= 0 ? 1 : -1);
    AoMudarIniciais.Broadcast();
}

bool UPDSInstanciaDoJogo::ConfirmarLetraDoPlacar()
{
    if (!bEscrevendoIniciais)
    {
        return true;
    }
    ConfirmarLetra(EditorDeIniciais);
    if (EditorDeIniciais.Pronto)
    {
        // Só agora as letras vão para a linha: fechar o jogo no meio (o salvo do Shutdown) deixa as de antes.
        EscreverIniciaisNaLinha();
        bEscrevendoIniciais = false;
        bIniciaisNaTela = false;
        DonoDasIniciais = -1;
        Progresso.Placar.UltimasIniciais = EditorDeIniciais.Letras;
        Salvar();
    }
    AoMudarIniciais.Broadcast();
    return !bEscrevendoIniciais;
}

void UPDSInstanciaDoJogo::VoltarLetraDoPlacar()
{
    if (bEscrevendoIniciais)
    {
        VoltarLetra(EditorDeIniciais);
        AoMudarIniciais.Broadcast();
    }
}

void UPDSInstanciaDoJogo::MostrarIniciais()
{
    if (!bEscrevendoIniciais)
    {
        return;
    }
    bIniciaisNaTela = true;
    InicioDasIniciais = FPlatformTime::Seconds();
    DonoDasIniciais = -1;
}

bool UPDSInstanciaDoJogo::ConsumirEntradaNoPlacar(EPDSModoDoPlacar& Modo, int32& Posicao)
{
    Modo = ModoParaMostrar;
    Posicao = PosicaoParaMostrar;
    const bool bTinha = bEntradaParaMostrar;
    bEntradaParaMostrar = false;
    return bTinha;
}

bool UPDSInstanciaDoJogo::ComandarIniciais(int32 Jogador, EComandoDaEscolha Comando, bool bRepeticao)
{
    // O primeiro meio segundo da tela não conta (nem escolhe quem escreve).
    constexpr double EsperaDasIniciais = 0.5;
    if (Jogador < 0 || Jogador >= PDS::Regras::MaximoDeJogadores
        || FPlatformTime::Seconds() - InicioDasIniciais < EsperaDasIniciais)
    {
        return true;
    }
    // Um escreve por vez: o primeiro que mexe fica com as letras até o fim.
    if (DonoDasIniciais < 0)
    {
        DonoDasIniciais = Jogador;
    }
    if (Jogador != DonoDasIniciais)
    {
        return true;
    }
    switch (Comando)
    {
    case EComandoDaEscolha::Confirmar:
        if (!bRepeticao)
        {
            ConfirmarLetraDoPlacar();
        }
        break;
    case EComandoDaEscolha::Voltar:
        if (!bRepeticao)
        {
            VoltarLetraDoPlacar();
        }
        break;
    case EComandoDaEscolha::TrajeAcima:
    case EComandoDaEscolha::Direita:     MudarLetraDoPlacar(1); break;
    case EComandoDaEscolha::TrajeAbaixo:
    case EComandoDaEscolha::Esquerda:    MudarLetraDoPlacar(-1); break;
    default: break;
    }
    return true;
}

EPDSMedalha UPDSInstanciaDoJogo::RegistrarTempoDaFase(int32 Fase, float Tempo, int64 Pontos, bool& bRecorde)
{
    // "Recorde!" só quando bate um tempo de antes: a primeira vitória numa fase não tem o que bater.
    const FRecordeDaFase* Antes = RecordeDaFase(Progresso.RecordesDasFases, Fase);
    const bool bTinhaTempo = Antes && Antes->MelhorTempo > 0.f;
    const FFaseAnotada Anotada = AnotarFase(Progresso.RecordesDasFases, MetasDasFases, Fase, Tempo, Pontos);
    bRecorde = Anotada.TempoNovo && bTinhaTempo;
    Salvar();
    ConferirAgora();
    return static_cast<EPDSMedalha>(Anotada.Medalha);
}

float UPDSInstanciaDoJogo::GetMelhorTempoDaFase(int32 Fase) const
{
    const FRecordeDaFase* Recorde = RecordeDaFase(Progresso.RecordesDasFases, Fase);
    return Recorde ? Recorde->MelhorTempo : 0.f;
}

int64 UPDSInstanciaDoJogo::GetMelhoresPontosDaFase(int32 Fase) const
{
    const FRecordeDaFase* Recorde = RecordeDaFase(Progresso.RecordesDasFases, Fase);
    return Recorde ? Recorde->MelhorPontos : 0;
}

EPDSMedalha UPDSInstanciaDoJogo::GetMedalhaDaFase(int32 Fase) const
{
    const FRecordeDaFase* Recorde = RecordeDaFase(Progresso.RecordesDasFases, Fase);
    return Recorde ? static_cast<EPDSMedalha>(Recorde->Medalha) : EPDSMedalha::Nenhuma;
}

float UPDSInstanciaDoJogo::GetMetaDaMedalha(int32 Fase, EPDSMedalha Medalha) const
{
    const FMetaDaFase* Meta = AcharMeta(MetasDasFases, Fase);
    if (!Meta)
    {
        return 0.f;
    }
    switch (Medalha)
    {
    case EPDSMedalha::Ouro: return Meta->Ouro;
    case EPDSMedalha::Prata: return Meta->Prata;
    case EPDSMedalha::Bronze: return Meta->Bronze;
    case EPDSMedalha::Nenhuma: break;
    }
    return 0.f;
}

EPDSMedalha UPDSInstanciaDoJogo::GetMedalhaDoTempo(int32 Fase, float Tempo) const
{
    const FMetaDaFase* Meta = AcharMeta(MetasDasFases, Fase);
    return Meta ? static_cast<EPDSMedalha>(PDS::Regras::MedalhaDoTempo(*Meta, Tempo)) : EPDSMedalha::Nenhuma;
}

EPDSResultadoDaTroca UPDSInstanciaDoJogo::TrocarTecla(EPDSPerfilDeTeclas Perfil, EPDSBotaoDoJogo Botao, FKey Tecla)
{
    // Sem o padrão do perfil não dá para ver conflito (a tecla nova acabaria em dois botões): não troca.
    bool bTemPadrao = false;
    for (const std::string& Padrao : PadroesDasTeclas.Perfis[static_cast<int32>(Perfil)].Tecla)
    {
        bTemPadrao = bTemPadrao || !Padrao.empty();
    }
    if (!bTemPadrao)
    {
        return EPDSResultadoDaTroca::NaoServe;
    }
    // O gatilho analógico vale como o botão do gatilho; e as fixas (andar, provocar, o mudo, o outro lado do teclado
    // dividido) não entram: o soco no T também provocaria.
    const std::string Nova = TeclaComoBotao(TCHAR_TO_UTF8(*Tecla.GetFName().ToString()));
    const EResultadoDaTroca Fixa = ConferirTeclaFixa(TeclasFixas, static_cast<EPerfilDeTeclas>(Perfil), Nova);
    if (Fixa != EResultadoDaTroca::Trocou)
    {
        return static_cast<EPDSResultadoDaTroca>(Fixa);
    }
    const EResultadoDaTroca Resultado = PDS::Regras::TrocarTecla(Progresso.Teclas, PadroesDasTeclas, static_cast<EPerfilDeTeclas>(Perfil),
        static_cast<EBotaoDoJogo>(Botao), Nova);
    if (Resultado == EResultadoDaTroca::Trocou || Resultado == EResultadoDaTroca::Permutou)
    {
        Salvar();
        if (UWorld* Mundo = GetWorld())
        {
            for (TActorIterator<APDSLutador> It(Mundo); It; ++It)
            {
                It->LigarMapas();
            }
        }
        AoMudarTeclas.Broadcast();
    }
    return static_cast<EPDSResultadoDaTroca>(Resultado);
}

FKey UPDSInstanciaDoJogo::GetTecla(EPDSPerfilDeTeclas Perfil, EPDSBotaoDoJogo Botao) const
{
    const std::string& Nome = TeclaEfetiva(Progresso.Teclas, PadroesDasTeclas, static_cast<EPerfilDeTeclas>(Perfil), static_cast<EBotaoDoJogo>(Botao));
    return Nome.empty() ? FKey() : FKey(FName(UTF8_TO_TCHAR(Nome.c_str())));
}

TArray<EPDSPerfilDeTeclas> UPDSInstanciaDoJogo::GetPerfisNasOpcoes() const
{
    TArray<EPDSPerfilDeTeclas> Saida;
    for (const EPerfilDeTeclas Perfil : PerfisNasOpcoes(TemTecladoParaJogar()))
    {
        Saida.Add(static_cast<EPDSPerfilDeTeclas>(Perfil));
    }
    return Saida;
}

bool UPDSInstanciaDoJogo::TeclasMudadas(EPDSPerfilDeTeclas Perfil) const
{
    return Progresso.Teclas.Perfis[static_cast<int32>(Perfil)].Mudado;
}

void UPDSInstanciaDoJogo::VoltarTeclasAoPadrao(EPDSPerfilDeTeclas Perfil)
{
    PDS::Regras::VoltarAoPadrao(Progresso.Teclas, static_cast<EPerfilDeTeclas>(Perfil));
    Salvar();
    if (UWorld* Mundo = GetWorld())
    {
        for (TActorIterator<APDSLutador> It(Mundo); It; ++It)
        {
            It->LigarMapas();
        }
    }
    AoMudarTeclas.Broadcast();
}

void UPDSInstanciaDoJogo::AnotarPadraoDasTeclas(EPerfilDeTeclas Perfil, const FTeclasDoPerfil& Padrao)
{
    PadroesDasTeclas.Perfis[static_cast<int>(Perfil)] = Padrao;
}

void UPDSInstanciaDoJogo::AnotarTeclasFixas(EPerfilDeTeclas Perfil, const FTeclasFixasDoPerfil& Fixas)
{
    TeclasFixas.Perfis[static_cast<int>(Perfil)] = Fixas;
}

static_assert(static_cast<int>(EPDSFamiliaDeBotoes::Nintendo) == static_cast<int>(EFamiliaDeBotoes::Nintendo)
    && static_cast<int>(EPDSFamiliaDeBotoes::Teclado) == static_cast<int>(EFamiliaDeBotoes::Teclado), "mesma ordem do núcleo");
static_assert(static_cast<int>(EPDSPerfilDeTeclas::Controle) == static_cast<int>(EPerfilDeTeclas::Controle)
    && static_cast<int>(EPDSPerfilDeTeclas::Wasd) == static_cast<int>(EPerfilDeTeclas::Wasd), "mesma ordem do núcleo");
static_assert(static_cast<int>(EPDSBotaoDoJogo::Soco) == static_cast<int>(EBotaoDoJogo::Soco)
    && static_cast<int>(EPDSBotaoDoJogo::Furia) == static_cast<int>(EBotaoDoJogo::Furia), "mesma ordem do núcleo");

EFamiliaDeBotoes UPDSInstanciaDoJogo::FamiliaDaColuna(EPDSPerfilDeTeclas Perfil, int32 Jogador) const
{
    const int32 Quem = FMath::Clamp(Jogador, 0, PDS::Regras::MaximoDeJogadores - 1);
    if (Perfil != EPDSPerfilDeTeclas::Controle)
    {
        return EFamiliaDeBotoes::Teclado;
    }
    std::vector<EFamiliaDeBotoes> DosOutros;
    for (int32 Outro = 0; Outro < PDS::Regras::MaximoDeJogadores; ++Outro)
    {
        if (Outro != Quem)
        {
            DosOutros.push_back(static_cast<EFamiliaDeBotoes>(CalcularFamiliaDeBotoes(Outro)));
        }
    }
    return FamiliaDoControleNasOpcoes(static_cast<EFamiliaDeBotoes>(CalcularFamiliaDeBotoes(Quem)),
        static_cast<EFamiliaDeBotoes>(UltimoControle[Quem]), DosOutros);
}

EPDSFamiliaDeBotoes UPDSInstanciaDoJogo::CalcularFamiliaDeBotoes(int32 Jogador) const
{
    const int32 Indice = FMath::Clamp(Jogador, 0, PDS::Regras::MaximoDeJogadores - 1);
    const std::string Plataforma = TCHAR_TO_UTF8(*UGameplayStatics::GetPlatformName());
    EFamiliaDeBotoes DoConsole;
    if (FamiliaDaPlataforma(Plataforma, DoConsole))
    {
        return static_cast<EPDSFamiliaDeBotoes>(DoConsole);
    }
    // Quem tem o quê sai da distribuição dos controles (a mesma de AplicarControles); antes dela, um jogador só, com
    // teclado e o controle 0.
    FControleDoJogador Quem;
    if (Indice < static_cast<int32>(DistribuicaoDosControles.Jogadores.size()))
    {
        Quem = DistribuicaoDosControles.Jogadores[Indice];
    }
    else if (Indice == 0)
    {
        Quem.Teclado = ETeclado::Inteiro;
        Quem.Controle = 0;
    }
    // O último aparelho do usuário da plataforma do controle dele (o teclado é do usuário 0). O "controles depois do
    // teclado" desloca só o ControllerId do viewport, não o usuário do aparelho: por isso não se usa o do LocalPlayer.
    bool bUsouAlgo = false;
    bool bAparelhoEhControle = false;
    std::string NomeDoAparelho;
    if (const UInputDeviceSubsystem* Aparelhos = UInputDeviceSubsystem::Get())
    {
        const int32 UsuarioDoAparelho = Quem.Controle >= 0 ? Quem.Controle : 0;
        const FHardwareDeviceIdentifier Ultimo =
            Aparelhos->GetMostRecentlyUsedHardwareDevice(FPlatformMisc::GetPlatformUserForUserIndex(UsuarioDoAparelho));
        bUsouAlgo = Ultimo.PrimaryDeviceType != EHardwareDevicePrimaryType::Unspecified;
        bAparelhoEhControle = Ultimo.PrimaryDeviceType == EHardwareDevicePrimaryType::Gamepad;
        NomeDoAparelho = TCHAR_TO_UTF8(*Ultimo.HardwareDeviceIdentifier.ToString());
    }
    return static_cast<EPDSFamiliaDeBotoes>(FamiliaDoJogador(Quem, bUsouAlgo, NomeDoAparelho, bAparelhoEhControle,
        static_cast<EFamiliaDeBotoes>(FamiliaVista[Indice])));
}

EPDSPerfilDeTeclas UPDSInstanciaDoJogo::GetPerfilDoJogador(int32 Jogador) const
{
    // O controle conta como perfil do controle (o núcleo só faz essa troca nas marcas, pela família).
    if (CalcularFamiliaDeBotoes(FMath::Clamp(Jogador, 0, PDS::Regras::MaximoDeJogadores - 1)) != EPDSFamiliaDeBotoes::Teclado)
    {
        return EPDSPerfilDeTeclas::Controle;
    }
    return static_cast<EPDSPerfilDeTeclas>(PerfilDoJogador(Jogador));
}

bool UPDSInstanciaDoJogo::TemGolpeDirecional(int32 Jogador) const
{
    // As teclas do IA_Direcional que o lutador leu do mapa do perfil (AnotarTeclasFixas, no BeginPlay de cada um).
    return !TeclasFixas.Perfis[static_cast<int>(GetPerfilDoJogador(Jogador))].Direcional.empty();
}

EPerfilDeTeclas UPDSInstanciaDoJogo::PerfilDoJogador(int32 Jogador) const
{
    Jogador = FMath::Clamp(Jogador, 0, PDS::Regras::MaximoDeJogadores - 1);
    if (bTecladoDividido && Jogador <= 1)
    {
        return Jogador == 0 ? EPerfilDeTeclas::Setas : EPerfilDeTeclas::Wasd;
    }
    return EPerfilDeTeclas::Teclado;    // o núcleo troca pelo do controle quando a família é de controle
}

EPDSFamiliaDeBotoes UPDSInstanciaDoJogo::GetFamiliaDeBotoes(int32 Jogador) const
{
    return CalcularFamiliaDeBotoes(Jogador);
}

void UPDSInstanciaDoJogo::QuandoMudouOAparelho(const FPlatformUserId Usuario, const FInputDeviceId Aparelho)
{
    RecalcularFamilias();
}

void UPDSInstanciaDoJogo::RecalcularFamilias()
{
    for (int32 Jogador = 0; Jogador < PDS::Regras::MaximoDeJogadores; ++Jogador)
    {
        const EPDSFamiliaDeBotoes Agora = CalcularFamiliaDeBotoes(Jogador);
        if (Agora != EPDSFamiliaDeBotoes::Teclado)
        {
            UltimoControle[Jogador] = Agora;
        }
        if (Agora != FamiliaVista[Jogador])
        {
            FamiliaVista[Jogador] = Agora;
            AoMudarFamiliaDeBotoes.Broadcast(Jogador, Agora);
        }
    }
}

bool UPDSInstanciaDoJogo::MarcarDesafioFeito(FName Id)
{
    if (!MarcarDesafio(Progresso.Desafios, std::string(TCHAR_TO_UTF8(*Id.ToString()))))
    {
        return false;
    }
    Salvar();
    ConferirAgora();
    return true;
}

FData UPDSInstanciaDoJogo::Hoje()
{
    // A data do relógio do PC: muda à meia-noite de quem joga.
    const FDateTime Agora = FDateTime::Now();
    FData Data;
    Data.Ano = Agora.GetYear();
    Data.Mes = Agora.GetMonth();
    Data.Dia = Agora.GetDay();
    return Data;
}

FData UPDSInstanciaDoJogo::DiaEmVista() const
{
    // Na partida, o dia que ela joga (mesmo depois da meia-noite); na escolha aberta para o desafio, o dia em que ela
    // abriu (o que o menu mostrou); fora disso, hoje.
    if (bDesafioDoDia)
    {
        return DiaDoDesafio;
    }
    if (bEscolhaAberta && ArenaDaEscolha == EPDSArena::DesafioDoDia)
    {
        return DiaDaEscolha;
    }
    return Hoje();
}

bool UPDSInstanciaDoJogo::AbrirDesafioDoDia()
{
    return AbrirDesafioDoDiaEm(Hoje());
}

bool UPDSInstanciaDoJogo::AbrirDesafioDoDiaEm(const FData& Dia)
{
    if (TabelaDeModificadores.empty())
    {
        return false;
    }
    EfeitoDoDia = SomarModificadores(ModificadoresDoDia(TabelaDeModificadores, Dia));
    if (!AbrirSobrevivencia())
    {
        return false;
    }
    bDesafioDoDia = true;
    DiaDoDesafio = Dia;
    // O AbrirSobrevivencia sorteou com a bandeira ainda desligada: de novo, entre as frases do desafio.
    SortearFraseDoCarregamento(FaseDaSobrevivencia, NomeDaFaseCarregando.ToString());
    return true;
}

TArray<FPDSModificador> UPDSInstanciaDoJogo::GetModificadoresDeHoje() const
{
    TArray<FPDSModificador> Saida;
    for (const FModificador& M : ModificadoresDoDia(TabelaDeModificadores, DiaEmVista()))
    {
        FPDSModificador Novo;
        Novo.Id = FName(UTF8_TO_TCHAR(M.Id.c_str()));
        Novo.Nome = FText::FromString(UTF8_TO_TCHAR(M.Nome.c_str()));
        Novo.Descricao = FText::FromString(UTF8_TO_TCHAR(M.Descricao.c_str()));
        Saida.Add(Novo);
    }
    return Saida;
}

int64 UPDSInstanciaDoJogo::GetRecordeDeHojeEmOndas() const
{
    return RecordeDeHoje(Progresso.DesafioDoDia, DiaEmVista()).Ondas;
}

int64 UPDSInstanciaDoJogo::GetRecordeDeHojeEmPontos() const
{
    return RecordeDeHoje(Progresso.DesafioDoDia, DiaEmVista()).Pontos;
}

bool UPDSInstanciaDoJogo::AbrirSobrevivencia()
{
    bDesafioDoDia = false;
    bDesafioDosQuatro = false;
    bFaseAvulsa = false;
    // Ninguém traz vida nem pontos da história para a arena.
    for (bool& Tem : bTemSalvo) { Tem = false; }
    // A partida conta no ComecarLuta (o "de novo" da arena não é partida nova).
    return AbrirFase(FaseDaSobrevivencia);
}

bool UPDSInstanciaDoJogo::AbrirSalaDeTreino()
{
    bDesafioDoDia = false;
    bDesafioDosQuatro = false;
    bFaseAvulsa = false;
    for (bool& Tem : bTemSalvo) { Tem = false; }
    // A linha 0 de Data/Fases.csv: sem medalha, todos os poderes, os desafios de combo do PC-31.
    return AbrirFase(0);
}

bool UPDSInstanciaDoJogo::RegistrarSobrevivencia(int32 Vencidas, int64 Pontos)
{
    // O desafio do dia tem o recorde dele (as regras mudam todo dia: não entra no placar nem no recorde da arena).
    if (bDesafioDoDia)
    {
        const bool bDoDia = AnotarDesafioDoDia(Progresso.DesafioDoDia, DiaDoDesafio, Vencidas, Pontos);
        Salvar();
        ConferirAgora();
        return bDoDia;
    }
    const bool bRecorde = AnotarSobrevivencia(Progresso.Sobrevivencia, Vencidas, Pontos);
    AnotarNoPlacar(EPDSModoDoPlacar::Sobrevivencia, Pontos, Vencidas);
    Salvar();
    ConferirAgora();
    return bRecorde;
}

bool UPDSInstanciaDoJogo::PegarJogadorSalvo(int32 Jogador, FJogadorSalvo& Saida) const
{
    if (Jogador < 0 || Jogador >= MaximoDeJogadores || !bTemSalvo[Jogador])
    {
        return false;
    }
    Saida = Salvos[Jogador];
    return true;
}

void UPDSInstanciaDoJogo::ContarInimigo(bool bFinalizado, bool bFicouTonto, bool bNaHistoria)
{
    const EDestino Destino = DestinoDoInimigo(bFicouTonto, bFinalizado);
    // A fase avulsa e as arenas não decidem o final.
    const bool bContaNoCaminho = bNaHistoria && RegrasDaPartida(bFaseAvulsa).ContaNoCaminho;
    if (bContaNoCaminho)
    {
        RegistrarDestino(Progresso.Caminho, Destino);
    }
    // A dica fala do final da história: só onde o destino conta (na fase avulsa ela enganaria).
    if (Destino == EDestino::Poupado && bContaNoCaminho)
    {
        AvisarDica(TEXT("inimigoPoupado"));
    }
    // Só na memória: grava junto com o resto na próxima passagem de fase (o disco não precisa de um acesso por morte).
    ++Progresso.Estatisticas.Inimigos;
    if (bFinalizado)
    {
        ++Progresso.Estatisticas.Finalizacoes;
    }
    ConferirAgora();
}

// ── Conquistas ───────────────────────────────────────────────────────────────────────────

namespace
{
std::string NomeDaMedida(FName Nome)
{
    return std::string(TCHAR_TO_UTF8(*Nome.ToString()));
}

FText TextoDoNucleo(const std::string& Texto)
{
    return FText::FromString(UTF8_TO_TCHAR(Texto.c_str()));
}
} // namespace

FText UPDSInstanciaDoJogo::TrocarMarcasDeBotao(const FText& Texto, int32 Jogador) const
{
    const std::string Saida = PDS::Regras::TrocarMarcas(TCHAR_TO_UTF8(*Texto.ToString()),
        static_cast<EFamiliaDeBotoes>(CalcularFamiliaDeBotoes(Jogador)), PerfilDoJogador(Jogador), Progresso.Teclas,
        PadroesDasTeclas, TeclasFixas);
    return TextoDoNucleo(Saida);
}

FText UPDSInstanciaDoJogo::TrocarMarcasPorNomes(const FText& Texto, int32 Jogador) const
{
    const std::string Saida = PDS::Regras::TrocarMarcasPorNomes(TCHAR_TO_UTF8(*Texto.ToString()),
        static_cast<EFamiliaDeBotoes>(CalcularFamiliaDeBotoes(Jogador)), PerfilDoJogador(Jogador), Progresso.Teclas,
        PadroesDasTeclas, TeclasFixas);
    return TextoDoNucleo(Saida);
}

FText UPDSInstanciaDoJogo::GetDesenhoDoBotao(EPDSPerfilDeTeclas Perfil, EPDSBotaoDoJogo Botao, int32 Jogador) const
{
    return TextoDoNucleo(DesenhoDoBotao(FamiliaDaColuna(Perfil, Jogador),
        static_cast<EPerfilDeTeclas>(Perfil), static_cast<EBotaoDoJogo>(Botao), Progresso.Teclas, PadroesDasTeclas));
}

FText UPDSInstanciaDoJogo::GetNomeDoBotao(EPDSPerfilDeTeclas Perfil, EPDSBotaoDoJogo Botao, int32 Jogador) const
{
    return TextoDoNucleo(NomeDoBotaoNoAparelho(FamiliaDaColuna(Perfil, Jogador),
        static_cast<EPerfilDeTeclas>(Perfil), static_cast<EBotaoDoJogo>(Botao), Progresso.Teclas, PadroesDasTeclas));
}

void UPDSInstanciaDoJogo::ConferirAgora()
{
    const std::vector<std::string> Novas = ConferirConquistasDoProgresso(TabelaDeConquistas, Progresso);
    if (Novas.empty())
    {
        return;
    }
    for (const std::string& Id : Novas)
    {
        const FConquista* Conquista = AcharConquista(TabelaDeConquistas, Id);
        AoGanharConquista.Broadcast(FName(UTF8_TO_TCHAR(Id.c_str())), Conquista ? TextoDoNucleo(Conquista->Nome) : FText::GetEmpty());
        DestravarNaPlataforma(Id);
    }
    // Conquista é rara: grava na hora (uma queda do jogo não a leva).
    Salvar();
}

IOnlineSubsystem* UPDSInstanciaDoJogo::ObterPlataforma() const
{
    // A do mundo: no editor, cada janela de PIE tem a sua.
    UWorld* Mundo = GetWorld();
    return Mundo ? Online::GetSubsystem(Mundo) : IOnlineSubsystem::Get();
}

void UPDSInstanciaDoJogo::PrepararConquistasDaPlataforma()
{
    if (bDesligando || bPlataformaPronta || bConsultandoAPlataforma || AvisoDeEntrada.IsValid())
    {
        return;
    }
    IOnlineSubsystem* Plataforma = ObterPlataforma();
    IOnlineIdentityPtr Identidade = Plataforma ? Plataforma->GetIdentityInterface() : nullptr;
    if (!Plataforma || !Identidade || !Plataforma->GetAchievementsInterface())
    {
        UE_LOG(LogPunhos, Log, TEXT("Sem conquistas da plataforma (sem Online Subsystem): ficam só no jogo."));
        return;
    }
    UsuarioDaPlataforma = UsuarioDoSalvo();
    const FUniqueNetIdPtr Id = Identidade->GetUniquePlayerId(UsuarioDaPlataforma);
    if (Id.IsValid())
    {
        QuandoEntrouNaPlataforma(UsuarioDaPlataforma, true, *Id, FString());
        return;
    }
    // Ainda sem usuário (o subsistema Null, ou o console antes de escolher o perfil): entra e continua depois.
    AvisoDeEntrada = Identidade->AddOnLoginCompleteDelegate_Handle(UsuarioDaPlataforma,
        FOnLoginCompleteDelegate::CreateUObject(this, &UPDSInstanciaDoJogo::QuandoEntrouNaPlataforma));
    if (!Identidade->AutoLogin(UsuarioDaPlataforma))
    {
        // Não começou (o Null sem -AUTH_LOGIN=, por exemplo): sem limpar, o aviso velho barraria toda nova tentativa.
        Identidade->ClearOnLoginCompleteDelegate_Handle(UsuarioDaPlataforma, AvisoDeEntrada);
        AvisoDeEntrada.Reset();
        UE_LOG(LogPunhos, Log, TEXT("Não entrei na plataforma (a entrada nem começou): tento de novo na próxima conquista."));
    }
}

void UPDSInstanciaDoJogo::QuandoEntrouNaPlataforma(int32 Usuario, bool bOk, const FUniqueNetId& Id, const FString& Erro)
{
    IOnlineSubsystem* Plataforma = ObterPlataforma();
    if (Plataforma && AvisoDeEntrada.IsValid())
    {
        if (IOnlineIdentityPtr Identidade = Plataforma->GetIdentityInterface())
        {
            Identidade->ClearOnLoginCompleteDelegate_Handle(Usuario, AvisoDeEntrada);
        }
    }
    AvisoDeEntrada.Reset();
    IOnlineAchievementsPtr Conquistas = Plataforma ? Plataforma->GetAchievementsInterface() : nullptr;
    if (bDesligando || !bOk || !Conquistas)
    {
        // Tenta de novo na próxima conquista ganha (DestravarNaPlataforma).
        UE_LOG(LogPunhos, Warning, TEXT("Não entrei na plataforma (%s): as conquistas ficam só no jogo por ora."), *Erro);
        return;
    }
    bConsultandoAPlataforma = true;
    Conquistas->QueryAchievements(Id, FOnQueryAchievementsCompleteDelegate::CreateUObject(this,
        &UPDSInstanciaDoJogo::QuandoConsultouConquistas));
}

void UPDSInstanciaDoJogo::QuandoConsultouConquistas(const FUniqueNetId& Id, const bool bOk)
{
    bConsultandoAPlataforma = false;
    if (bDesligando)
    {
        return;
    }
    if (!bOk)
    {
        // O Null só devolve conquistas cadastradas no ini dele: sem elas, a consulta falha, e está tudo bem.
        const IOnlineSubsystem* Plataforma = ObterPlataforma();
        const bool bNull = Plataforma && Plataforma->GetSubsystemName() == NULL_SUBSYSTEM;
        if (bNull)
        {
            UE_LOG(LogPunhos, Log, TEXT("Plataforma Null: sem conquistas cadastradas; ficam só no jogo."));
        }
        else
        {
            UE_LOG(LogPunhos, Warning, TEXT("A plataforma não devolveu as conquistas: tento de novo na próxima ganha."));
        }
        return;
    }
    bPlataformaPronta = true;
    // Regrava as ganhas: as que saíram sem internet (ou antes de entrar) sobem agora. Gravar de novo não faz mal.
    for (const std::string& Ganha : Progresso.Conquistas.Ganhas)
    {
        ConquistasParaAPlataforma.AddUnique(UTF8_TO_TCHAR(NomeDeApiDaConquista(Ganha).c_str()));
    }
    EnviarConquistasDaPlataforma();
}

void UPDSInstanciaDoJogo::DestravarNaPlataforma(const std::string& IdDaConquista)
{
    ConquistasParaAPlataforma.AddUnique(UTF8_TO_TCHAR(NomeDeApiDaConquista(IdDaConquista).c_str()));
    if (bPlataformaPronta)
    {
        EnviarConquistasDaPlataforma();
    }
    else
    {
        // A entrada ou a consulta tinham falhado: tenta de novo (as da fila sobem quando ficar pronta).
        PrepararConquistasDaPlataforma();
    }
}

void UPDSInstanciaDoJogo::EnviarConquistasDaPlataforma()
{
    IOnlineSubsystem* Plataforma = ObterPlataforma();
    IOnlineIdentityPtr Identidade = Plataforma ? Plataforma->GetIdentityInterface() : nullptr;
    IOnlineAchievementsPtr Conquistas = Plataforma ? Plataforma->GetAchievementsInterface() : nullptr;
    const FUniqueNetIdPtr Id = Identidade ? Identidade->GetUniquePlayerId(UsuarioDaPlataforma) : nullptr;
    if (bDesligando || !Conquistas || !Id.IsValid() || ConquistasParaAPlataforma.IsEmpty())
    {
        return;
    }
    FOnlineAchievementsWriteRef Escrita = MakeShared<FOnlineAchievementsWrite, ESPMode::ThreadSafe>();
    for (const FString& Nome : ConquistasParaAPlataforma)
    {
        Escrita->SetFloatStat(Nome, 100.f);     // 100% = destravada
    }
    const TArray<FString> Enviadas = MoveTemp(ConquistasParaAPlataforma);
    ConquistasParaAPlataforma.Reset();
    Conquistas->WriteAchievements(*Id, Escrita, FOnAchievementsWrittenDelegate::CreateUObject(this,
        &UPDSInstanciaDoJogo::QuandoGravouConquistas, Enviadas));
}

void UPDSInstanciaDoJogo::QuandoGravouConquistas(const FUniqueNetId& Id, bool bOk, TArray<FString> Enviadas)
{
    if (bOk)
    {
        UE_LOG(LogPunhos, Log, TEXT("Conquistas na plataforma: %s."), *FString::Join(Enviadas, TEXT(", ")));
        return;
    }
    // Sem rede, plataforma ocupada: voltam para a fila e sobem com a próxima (ou na próxima sessão).
    UE_LOG(LogPunhos, Warning, TEXT("A plataforma não gravou %s: fica para a próxima."), *FString::Join(Enviadas, TEXT(", ")));
    for (const FString& Nome : Enviadas)
    {
        ConquistasParaAPlataforma.AddUnique(Nome);
    }
}

void UPDSInstanciaDoJogo::QuandoForParaOFundo()
{
    // O console pode fechar o jogo dormindo sem avisar de novo: o progresso vai já.
    SalvarNaHora(true);
    // As teclas soltas enquanto dormia não chegam: os créditos não ficam acelerados para sempre.
    ConfirmarSegurados.Reset();
}

void UPDSInstanciaDoJogo::Medir(FName Medida, int64 Quanto)
{
    SomarMedida(Progresso.Conquistas, NomeDaMedida(Medida), Quanto);
    ConferirAgora();
}

void UPDSInstanciaDoJogo::AnotarMedidaMaxima(FName Medida, int64 Valor)
{
    AnotarMaximo(Progresso.Conquistas, NomeDaMedida(Medida), Valor);
    ConferirAgora();
}

void UPDSInstanciaDoJogo::SomarTempoJogado(float Segundos)
{
    // Um quadro só soma no máximo 0,25 s: o engasgo de carregar ou o PC que dormiu não viram horas de jogo.
    TempoJogadoQueSobra += FMath::Clamp(Segundos, 0.f, 0.25f);
    const int64 Inteiros = static_cast<int64>(TempoJogadoQueSobra);
    Progresso.Estatisticas.TempoJogado += Inteiros;
    TempoJogadoQueSobra -= static_cast<float>(Inteiros);
}

void UPDSInstanciaDoJogo::AnotarCombo(int32 Contagem)
{
    if (Contagem > Progresso.Estatisticas.MaiorCombo)
    {
        Progresso.Estatisticas.MaiorCombo = Contagem;
        ConferirAgora();
    }
}

namespace
{
// O mundo do contexto é a sala de treino (o diretor dela tem a fase 0): ali o boneco volta sempre e nada do que se
// faz nele conta para as conquistas (só os desafios, que a sala marca à parte).
bool ContextoNaSalaDeTreino(const UObject* Contexto)
{
    const UWorld* Mundo = Contexto ? Contexto->GetWorld() : nullptr;
    if (!Mundo)
    {
        return false;
    }
    const APDSDiretorDaFase* Diretor = APDSDiretorDaFase::Acordado(Mundo);
    return Diretor && Diretor->Fase == 0;
}
} // namespace

void UPDSInstanciaDoJogo::ContarItemPor(const UObject* Contexto)
{
    UPDSInstanciaDoJogo* Instancia = Obter(Contexto);
    if (Instancia && !ContextoNaSalaDeTreino(Contexto))
    {
        ++Instancia->Progresso.Estatisticas.Itens;
    }
}

void UPDSInstanciaDoJogo::ContarQuedaPor(const UObject* Contexto)
{
    UPDSInstanciaDoJogo* Instancia = Obter(Contexto);
    if (Instancia && !ContextoNaSalaDeTreino(Contexto))
    {
        ++Instancia->Progresso.Estatisticas.Mortes;
    }
}

void UPDSInstanciaDoJogo::MedirPor(const UObject* Contexto, FName Medida, int64 Quanto)
{
    UPDSInstanciaDoJogo* Instancia = Obter(Contexto);
    if (Instancia && !ContextoNaSalaDeTreino(Contexto))
    {
        Instancia->Medir(Medida, Quanto);
    }
}

void UPDSInstanciaDoJogo::AnotarMaximoPor(const UObject* Contexto, FName Medida, int64 Valor)
{
    UPDSInstanciaDoJogo* Instancia = Obter(Contexto);
    if (Instancia && !ContextoNaSalaDeTreino(Contexto))
    {
        Instancia->AnotarMedidaMaxima(Medida, Valor);
    }
}

TArray<FName> UPDSInstanciaDoJogo::GetConquistas() const
{
    TArray<FName> Ids;
    for (const FConquista& C : TabelaDeConquistas)
    {
        Ids.Add(FName(UTF8_TO_TCHAR(C.Id.c_str())));
    }
    return Ids;
}

FText UPDSInstanciaDoJogo::GetNomeDaConquista(FName Id) const
{
    const FConquista* C = AcharConquista(TabelaDeConquistas, NomeDaMedida(Id));
    if (!C)
    {
        return FText::GetEmpty();
    }
    if (C->Oculta && !ConquistaGanha(Progresso.Conquistas, C->Id))
    {
        return FText::FromString(TEXT("???"));
    }
    return TextoDoNucleo(C->Nome);
}

FText UPDSInstanciaDoJogo::GetDescricaoDaConquista(FName Id) const
{
    const FConquista* C = AcharConquista(TabelaDeConquistas, NomeDaMedida(Id));
    if (!C || (C->Oculta && !ConquistaGanha(Progresso.Conquistas, C->Id)))
    {
        return FText::GetEmpty();
    }
    return TextoDoNucleo(C->Descricao);
}

bool UPDSInstanciaDoJogo::EstaGanha(FName Id) const
{
    return ConquistaGanha(Progresso.Conquistas, NomeDaMedida(Id));
}

float UPDSInstanciaDoJogo::GetFracaoDaConquista(FName Id) const
{
    const FConquista* C = AcharConquista(TabelaDeConquistas, NomeDaMedida(Id));
    return C ? FracaoDaConquista(*C, Progresso.Conquistas, MedidasDoProgresso(Progresso)) : 0.f;
}

// ── Dicas ────────────────────────────────────────────────────────────────────────────────

void UPDSInstanciaDoJogo::AvisarDica(FName Gatilho, int32 Jogador, bool bUrgente)
{
    if (Progresso.Opcoes.Dicas)
    {
        const int Quem = (Jogador >= 0 && Jogador < MaximoDeJogadores) ? Jogador : -1;
        // A dica do golpe direcional só para quem tem o botão (no teclado ainda não há: sairia "[direcional]").
        if (Gatilho == FName(TEXT("cercado")) && !TemGolpeDirecional(Quem >= 0 ? Quem : 0))
        {
            return;
        }
        AvisarGatilho(TabelaDeDicas, Progresso.DicasVistas, MostradorDeDicas, NomeDaMedida(Gatilho), Quem, bUrgente);
    }
}

void UPDSInstanciaDoJogo::AvisarDicaPor(const UObject* Contexto, FName Gatilho, bool bUrgente)
{
    UPDSInstanciaDoJogo* Instancia = Obter(Contexto);
    if (!Instancia)
    {
        return;
    }
    // O jogador de quem disparou: componente -> ator -> pawn -> controle de jogador.
    const AActor* Ator = Cast<AActor>(Contexto);
    if (const UActorComponent* Componente = Cast<UActorComponent>(Contexto))
    {
        Ator = Componente->GetOwner();
    }
    int32 Jogador = -1;
    const APlayerController* Controle = Cast<APlayerController>(Ator);
    if (const APawn* Corpo = Cast<APawn>(Ator))
    {
        Controle = Cast<APlayerController>(Corpo->GetController());
    }
    if (Controle)
    {
        Jogador = UGameplayStatics::GetPlayerControllerID(const_cast<APlayerController*>(Controle));
    }
    Instancia->AvisarDica(Gatilho, Jogador, bUrgente);
}

void UPDSInstanciaDoJogo::PassarTempoDasDicas(float DeltaSeconds)
{
    // Desligadas, ou sem a faixa na tela (antes do PC-25, ou num mapa sem WBP_Dica): nada aparece, e nada conta como
    // vista (senão a dica se gastava sem ninguém a ler).
    if (!Progresso.Opcoes.Dicas || !AoMostrarDica.IsBound())
    {
        EsconderDicas();
        return;
    }
    for (const FEventoDaDica& Evento : AvancarDicas(TabelaDeDicas, Progresso.DicasVistas, MostradorDeDicas, DeltaSeconds))
    {
        const FName Id(UTF8_TO_TCHAR(Evento.Id.c_str()));
        if (Evento.Tipo == EEventoDaDica::Esconder)
        {
            AoEsconderDica.Broadcast(Id);
            continue;
        }
        const FDica* Dica = AcharDica(TabelaDeDicas, Evento.Id);
        AoMostrarDica.Broadcast(Id, Dica ? TextoDoNucleo(Dica->Texto) : FText::GetEmpty(), Dica ? Dica->Duracao : 0.f,
            Evento.Jogador);
    }
}

void UPDSInstanciaDoJogo::EsconderDicas()
{
    if (!MostradorDeDicas.Atual.empty())
    {
        AoEsconderDica.Broadcast(FName(UTF8_TO_TCHAR(MostradorDeDicas.Atual.c_str())));
    }
    LimparMostrador(MostradorDeDicas);
}

int32 UPDSInstanciaDoJogo::GetConquistasGanhas() const
{
    int32 Ganhas = 0;
    for (const FConquista& C : TabelaDeConquistas)
    {
        Ganhas += ConquistaGanha(Progresso.Conquistas, C.Id) ? 1 : 0;
    }
    return Ganhas;
}

// ── O caminho do monge ───────────────────────────────────────────────────────────────────

namespace
{
std::string ParaTexto(FName Nome)
{
    return std::string(TCHAR_TO_UTF8(*Nome.ToString()));
}
} // namespace

EPDSFinal UPDSInstanciaDoJogo::GetFinalDaHistoria() const
{
    return FinalDaHistoria(Progresso.Caminho) == EFinal::Raiva ? EPDSFinal::Raiva : EPDSFinal::Disciplina;
}

TArray<FName> UPDSInstanciaDoJogo::GetMelhorias() const
{
    TArray<FName> Ids;
    for (const FMelhoria& M : Melhorias)
    {
        Ids.Add(FName(UTF8_TO_TCHAR(M.Id.c_str())));
    }
    return Ids;
}

FText UPDSInstanciaDoJogo::GetNomeDaMelhoria(FName Melhoria) const
{
    const FMelhoria* M = AcharMelhoria(Melhorias, ParaTexto(Melhoria));
    return M ? FText::FromString(UTF8_TO_TCHAR(M->Nome.c_str())) : FText::GetEmpty();
}

FText UPDSInstanciaDoJogo::GetDescricaoDaMelhoria(FName Melhoria) const
{
    const FMelhoria* M = AcharMelhoria(Melhorias, ParaTexto(Melhoria));
    return M ? FText::FromString(UTF8_TO_TCHAR(TextoDaMelhoria(*M).c_str())) : FText::GetEmpty();
}

int32 UPDSInstanciaDoJogo::GetNivelDaMelhoria(FName Monge, FName Melhoria) const
{
    return NivelDaMelhoria(Progresso.Caminho, ParaTexto(Monge), ParaTexto(Melhoria));
}

int32 UPDSInstanciaDoJogo::GetNiveisDaMelhoria(FName Melhoria) const
{
    const FMelhoria* M = AcharMelhoria(Melhorias, ParaTexto(Melhoria));
    return M ? M->Niveis : 0;
}

int32 UPDSInstanciaDoJogo::GetCustoDaMelhoria(FName Monge, FName Melhoria) const
{
    const FMelhoria* M = AcharMelhoria(Melhorias, ParaTexto(Melhoria));
    return M ? CustoDoProximoNivel(*M, GetNivelDaMelhoria(Monge, Melhoria)) : -1;
}

bool UPDSInstanciaDoJogo::ComprarMelhoria(FName Monge, FName Melhoria)
{
    if (!PDS::Regras::ComprarMelhoria(Progresso.Caminho, Melhorias, ParaTexto(Monge), ParaTexto(Melhoria)))
    {
        return false;
    }
    Salvar();
    return true;
}

FBonusDoMonge UPDSInstanciaDoJogo::BonusDoMonge(FName Monge) const
{
    return PDS::Regras::BonusDoMonge(Progresso.Caminho, Melhorias, ParaTexto(Monge));
}

TArray<FName> UPDSInstanciaDoJogo::GetHabilidadesDoSantuario(int32 Jogador, int32 Santuario) const
{
    TArray<FName> Ids;
    for (const FHabilidade* H : HabilidadesDoSantuario(Habilidades, MongeDoJogador(Escolha, NoNucleo(Jogador)), Santuario))
    {
        Ids.Add(FName(UTF8_TO_TCHAR(H->Id.c_str())));
    }
    return Ids;
}

FText UPDSInstanciaDoJogo::GetNomeDaHabilidade(FName Habilidade) const
{
    const FHabilidade* H = AcharHabilidade(Habilidades, ParaTexto(Habilidade));
    return H ? FText::FromString(UTF8_TO_TCHAR(H->Nome.c_str())) : FText::GetEmpty();
}

FText UPDSInstanciaDoJogo::GetDescricaoDaHabilidade(FName Habilidade) const
{
    const FHabilidade* H = AcharHabilidade(Habilidades, ParaTexto(Habilidade));
    return H ? FText::FromString(UTF8_TO_TCHAR(H->Descricao.c_str())) : FText::GetEmpty();
}

FName UPDSInstanciaDoJogo::GetLadoDaHabilidade(FName Habilidade) const
{
    const FHabilidade* H = AcharHabilidade(Habilidades, ParaTexto(Habilidade));
    return H ? FName(UTF8_TO_TCHAR(H->Lado.c_str())) : NAME_None;
}

FName UPDSInstanciaDoJogo::GetHabilidadeEscolhida(int32 Jogador, int32 Santuario) const
{
    const FHabilidade* H = HabilidadeEscolhida(Progresso.Caminho, Habilidades, NoNucleo(Jogador),
        MongeDoJogador(Escolha, NoNucleo(Jogador)), Santuario);
    return H ? FName(UTF8_TO_TCHAR(H->Id.c_str())) : NAME_None;
}

int32 UPDSInstanciaDoJogo::GetSantuariosAbertos() const
{
    if (FaseAtual > UltimaFase)
    {
        return 0;   // as arenas não têm santuário (a Sobrevivência é a fase 10 da tabela)
    }
    return FMath::Clamp(FaseVencidaAgora > 0 ? FaseVencidaAgora : FaseAtual - 1, 0, NumeroDeSantuarios);
}

bool UPDSInstanciaDoJogo::EscolherHabilidade(int32 Jogador, FName Habilidade)
{
    const FHabilidade* H = AcharHabilidade(Habilidades, ParaTexto(Habilidade));
    if (!H || !MesmoId(H->Lutador, MongeDoJogador(Escolha, NoNucleo(Jogador)))
        || !PDS::Regras::EscolherHabilidade(Progresso.Caminho, Habilidades, NoNucleo(Jogador), H->Id, GetSantuariosAbertos()))
    {
        return false;
    }
    Salvar();
    return true;
}

bool UPDSInstanciaDoJogo::TemHabilidade(int32 Jogador, FName Habilidade) const
{
    // A Sobrevivência fica de fora pelo número da fase (no núcleo); os dois desafios, também por aqui.
    return !bDesafioDoDia && !bDesafioDosQuatro && PDS::Regras::TemHabilidade(Progresso.Caminho, Habilidades,
        NoNucleo(Jogador), MongeDoJogador(Escolha, NoNucleo(Jogador)), ParaTexto(Habilidade), FaseAtual);
}

bool UPDSInstanciaDoJogo::ConsumirVitoria()
{
    const bool bEra = bVenceu;
    bVenceu = false;
    return bEra;
}

// ── Opções ───────────────────────────────────────────────────────────────────────────────

namespace
{
FPDSOpcoes OpcoesParaATela(const FOpcoes& O)
{
    FPDSOpcoes Saida;
    Saida.Musica = O.Musica;
    Saida.Efeitos = O.Efeitos;
    Saida.bTremor = O.Tremor;
    Saida.bTelaCheia = O.TelaCheia;
    Saida.Qualidade = O.Qualidade == EQualidade::Media ? EPDSQualidade::Media : EPDSQualidade::Alta;
    Saida.bSangue = O.Sangue;
    Saida.bDicas = O.Dicas;
    Saida.TamanhoDoTexto = O.TamanhoDoTexto;
    Saida.Paleta = O.Paleta == EPaletaDosJogadores::Daltonismo ? EPDSPaletaDosJogadores::Daltonismo : EPDSPaletaDosJogadores::Padrao;
    Saida.bClaroes = O.Claroes;
    Saida.bCameraLenta = O.CameraLenta;
    Saida.Vibracao = O.Vibracao;
    Saida.bLegendasDeSom = O.LegendasDeSom;
    return Saida;
}
} // namespace

FPDSOpcoes UPDSInstanciaDoJogo::GetOpcoes() const
{
    return OpcoesParaATela(Progresso.Opcoes);
}

FPDSOpcoes UPDSInstanciaDoJogo::GetOpcoesPadrao() const
{
    return OpcoesParaATela(OpcoesPadraoDoPerfil(PerfilDeDesempenho()));
}

void UPDSInstanciaDoJogo::DefinirOpcoes(const FPDSOpcoes& Novas)
{
    FOpcoes& O = Progresso.Opcoes;
    const bool bSangueAntes = O.Sangue;
    const bool bTelaCheiaAntes = O.TelaCheia;
    const EQualidade QualidadeAntes = O.Qualidade;
    O.Musica = FMath::Clamp(Novas.Musica, 0.f, 1.f);
    O.Efeitos = FMath::Clamp(Novas.Efeitos, 0.f, 1.f);
    O.Tremor = Novas.bTremor;
    O.TelaCheia = Novas.bTelaCheia;
    O.Qualidade = Novas.Qualidade == EPDSQualidade::Media ? EQualidade::Media : EQualidade::Alta;
    O.Sangue = Novas.bSangue;
    const bool bDicasAntes = O.Dicas;
    O.Dicas = Novas.bDicas;
    O.TamanhoDoTexto = LimitarTamanhoDoTexto(Novas.TamanhoDoTexto);
    O.Paleta = Novas.Paleta == EPDSPaletaDosJogadores::Daltonismo ? EPaletaDosJogadores::Daltonismo : EPaletaDosJogadores::Padrao;
    O.Claroes = Novas.bClaroes;
    O.CameraLenta = Novas.bCameraLenta;
    O.Vibracao = FMath::Clamp(Novas.Vibracao, 0.f, 1.f);
    O.LegendasDeSom = Novas.bLegendasDeSom;
    // Arrastando a barra do volume, só o som muda: reaplicar a janela e a qualidade a cada passo engasga a tela.
    if (O.TelaCheia != bTelaCheiaAntes || O.Qualidade != QualidadeAntes)
    {
        AplicarOpcoes();
    }
    else
    {
        AplicarSom();
    }
    Salvar();
    // Desligou as dicas pela pausa: a da tela some já (o diretor não roda com o jogo pausado).
    if (bDicasAntes && !O.Dicas)
    {
        EsconderDicas();
    }
    // Desligou o sangue no meio da luta (pela pausa): o que já estava na tela some também.
    if (bSangueAntes && !O.Sangue)
    {
        if (UWorld* Mundo = GetWorld())
        {
            if (UPDSSubsistemaLuta* Luta = Mundo->GetSubsystem<UPDSSubsistemaLuta>())
            {
                Luta->LimparSangue();
            }
        }
    }
    AoMudarOpcoes.Broadcast();
}

FLinearColor UPDSInstanciaDoJogo::GetCorDoJogador(int32 Jogador) const
{
    const FCor Cor = PDS::Regras::CorDoJogador(Progresso.Opcoes.Paleta, Jogador);
    // A tabela é sRGB; o material quer linear.
    return FLinearColor::FromSRGBColor(FColor(static_cast<uint8>(FMath::RoundToInt(Cor.R * 255.f)),
        static_cast<uint8>(FMath::RoundToInt(Cor.G * 255.f)), static_cast<uint8>(FMath::RoundToInt(Cor.B * 255.f))));
}

EPDSFormaDoJogador UPDSInstanciaDoJogo::GetFormaDoJogador(int32 Jogador) const
{
    return static_cast<EPDSFormaDoJogador>(static_cast<uint8>(PDS::Regras::FormaDoJogador(Jogador)));
}

bool UPDSInstanciaDoJogo::QuerLegendasDeSom(const UObject* Contexto)
{
    const UPDSInstanciaDoJogo* Instancia = Obter(Contexto);
    return Instancia && Instancia->Progresso.Opcoes.LegendasDeSom;
}

bool UPDSInstanciaDoJogo::CameraLentaPermitida(const UObject* Contexto)
{
    const UPDSInstanciaDoJogo* Instancia = Obter(Contexto);
    return !Instancia || Instancia->QuerCameraLenta();
}

void UPDSInstanciaDoJogo::AlternarMudo()
{
    bMudo = !bMudo;
    // Só o som: reaplicar a janela e a qualidade no meio da luta engasga a tela.
    AplicarSom();
}

void UPDSInstanciaDoJogo::AplicarOpcoes()
{
#if !WITH_EDITOR && PLATFORM_DESKTOP
    const FOpcoes& O = Progresso.Opcoes;
    // No editor a janela e a qualidade são do editor: mexer nelas atrapalha quem está trabalhando. Nos consoles,
    // são da plataforma (perfis de cada aparelho): o menu de opções nem mostra (EhPC).
    if (UGameUserSettings* Ajustes = GEngine ? GEngine->GetGameUserSettings() : nullptr)
    {
        Ajustes->SetFullscreenMode(O.TelaCheia ? EWindowMode::WindowedFullscreen : EWindowMode::Windowed);
        // 3 = épico (o alvo de imagem), 2 = alto: a "Média" do protótipo para PCs mais fracos.
        Ajustes->SetOverallScalabilityLevel(O.Qualidade == EQualidade::Media ? 2 : 3);
        Ajustes->ApplySettings(false);
    }
#endif
    AplicarSom();
}

void UPDSInstanciaDoJogo::AplicarSom()
{
    const FOpcoes& O = Progresso.Opcoes;
    if (MixDasOpcoes)
    {
        if (ClasseDaMusica)
        {
            UGameplayStatics::SetSoundMixClassOverride(this, MixDasOpcoes, ClasseDaMusica, bMudo ? 0.f : O.Musica, 1.f, 0.f, true);
        }
        if (ClasseDosEfeitos)
        {
            UGameplayStatics::SetSoundMixClassOverride(this, MixDasOpcoes, ClasseDosEfeitos, bMudo ? 0.f : O.Efeitos, 1.f, 0.f, true);
        }
        // Tira antes de pôr: cada push empilha o mix de novo (e, se uma troca de mapa já o tirou, tirar não faz nada).
        UGameplayStatics::PopSoundMixModifier(this, MixDasOpcoes);
        UGameplayStatics::PushSoundMixModifier(this, MixDasOpcoes);
    }
}

void UPDSInstanciaDoJogo::AnotarNoBestiario(FName IdDoLutador)
{
    const std::string Id(TCHAR_TO_UTF8(*IdDoLutador.ToString()));
    const bool bNova = AnotarDerrota(Progresso.Bestiario, Id);
    // Só na memória, como as outras contagens: grava na próxima passagem de fase.
    if (const FFichaDoBestiario* Ficha = AcharFicha(TabelaDoBestiario, Id))
    {
        // A ficha nova vem primeiro, mesmo quando já chega com a dica (a do Feiticeiro, que pede uma derrota só): o
        // aviso diz "Novo no bestiário", e a ficha aberta já mostra a dica.
        if (bNova)
        {
            AoMudarBestiario.Broadcast(IdDoLutador, EPDSEstadoDaFicha::Revelada);
        }
        else if (DicaAcabouDeAparecer(*Ficha, Progresso.Bestiario))
        {
            AoMudarBestiario.Broadcast(IdDoLutador, EPDSEstadoDaFicha::ComDica);
        }
    }
    if (bNova)
    {
        ConferirAgora();
    }
}

TArray<FPDSFichaDoBestiario> UPDSInstanciaDoJogo::GetBestiario() const
{
    TArray<FPDSFichaDoBestiario> Saida;
    for (const FFichaDoBestiario& Ficha : TabelaDoBestiario)
    {
        FPDSFichaDoBestiario Nova;
        Nova.Id = FName(UTF8_TO_TCHAR(Ficha.Id.c_str()));
        Nova.Estado = static_cast<EPDSEstadoDaFicha>(EstadoDaFicha(Ficha, Progresso.Bestiario));
        Nova.Derrotas = DerrotasDe(Progresso.Bestiario, Ficha.Id);
        Nova.FaltamParaDica = static_cast<int32>(FMath::Max<int64>(0, Ficha.DerrotasParaDica - Nova.Derrotas));
        const FLutador* Lutador = nullptr;
        for (const FLutador& L : LutadoresDoBestiario)
        {
            if (L.Id == Ficha.Id) { Lutador = &L; break; }
        }
        Nova.bChefe = Lutador && Lutador->Chefe;
        if (Nova.Estado != EPDSEstadoDaFicha::Escondida)
        {
            Nova.Nome = FText::FromString(UTF8_TO_TCHAR((Lutador ? Lutador->Nome : Ficha.Id).c_str()));
            Nova.Descricao = FText::FromString(UTF8_TO_TCHAR(Ficha.Descricao.c_str()));
        }
        if (Nova.Estado == EPDSEstadoDaFicha::ComDica)
        {
            Nova.Dica = FText::FromString(UTF8_TO_TCHAR(Ficha.Dica.c_str()));
        }
        Saida.Add(Nova);
    }
    return Saida;
}

int32 UPDSInstanciaDoJogo::GetFichasReveladas() const
{
    return FichasReveladas(TabelaDoBestiario, Progresso.Bestiario);
}

bool UPDSInstanciaDoJogo::DesafioDosQuatroLiberado() const
{
    return PDS::Regras::DesafioDosQuatroLiberado(Progresso.Estatisticas.Vitorias);
}

bool UPDSInstanciaDoJogo::AbrirDesafioDosQuatro()
{
    if (!DesafioDosQuatroLiberado() || !AbrirSobrevivencia())
    {
        return false;
    }
    // Depois do AbrirSobrevivencia, que zera os modos da arena; o mapa só abre no tique seguinte. A frase sai de novo
    // com a bandeira ligada.
    bDesafioDosQuatro = true;
    SortearFraseDoCarregamento(FaseDaSobrevivencia, NomeDaFaseCarregando.ToString());
    return true;
}

bool UPDSInstanciaDoJogo::RegistrarDesafioDosQuatro(bool bVitoria, int32 Chefes, float Tempo)
{
    // "Melhor tempo!" só quando bate um tempo de antes, como nas fases: a primeira vitória não tem o que bater.
    const bool bTinhaTempo = Progresso.Quatro.MelhorTempo > 0;
    const bool bRecorde = PDS::Regras::RegistrarDesafioDosQuatro(Progresso.Quatro, bVitoria, Chefes, Tempo) && bTinhaTempo;
    Salvar();
    ConferirAgora();
    return bRecorde;
}

FName UPDSInstanciaDoJogo::GetChefeDoDesafio(int32 Numero) const
{
    const std::string Id = ChefeDoDesafio(Numero - 1);
    return Id.empty() ? NAME_None : FName(UTF8_TO_TCHAR(Id.c_str()));
}

TArray<FPDSItemDosCreditos> UPDSInstanciaDoJogo::GetCreditos() const
{
    TArray<FPDSItemDosCreditos> Saida;
    for (const FItemDosCreditos& Item : ItensDosCreditos)
    {
        FPDSItemDosCreditos Novo;
        Novo.bSecao = Item.Tipo == ETipoNosCreditos::Secao;
        Novo.Texto = FText::FromString(UTF8_TO_TCHAR(Item.Texto.c_str()));
        Novo.Papel = FText::FromString(UTF8_TO_TCHAR(Item.Papel.c_str()));
        Novo.Altura = Novo.bSecao ? AlturaDaSecao : AlturaDoNome;
        Saida.Add(Novo);
    }
    return Saida;
}

void UPDSInstanciaDoJogo::SortearFraseDoCarregamento(int32 Fase, const FString& NomeDaFase)
{
    NomeDaFaseCarregando = FText::FromString(NomeDaFase);
    bMostrarCarregamento = true;
    // O prólogo da história nova ainda vai contar o que as frases da fase 1 contam; os desafios abrem o mapa da
    // Sobrevivência (também no Recomeçar), e a frase dela não é a deles: nesses, só as que valem para todas.
    const bool bSoAsDeTodas = (bPrologoPendente && !bFaseAvulsa) || bDesafioDoDia || bDesafioDosQuatro;
    const FFraseDeCarregamento* Frase = EscolherFraseDeCarregamento(FrasesDeCarregamento, Fase, UltimaFraseDoCarregamento,
        static_cast<unsigned>(FMath::Rand()), bSoAsDeTodas);
    if (!Frase)
    {
        FraseDoCarregamento = FText::GetEmpty();
        bFraseDaHistoria = false;
        TempoDaFraseDoCarregamento = LeituraMinimaDoCarregamento;
        return;
    }
    UltimaFraseDoCarregamento = Frase->Id;
    FraseDoCarregamento = FText::FromString(UTF8_TO_TCHAR(Frase->Texto.c_str()));
    bFraseDaHistoria = Frase->Tipo == ETipoDaFrase::Historia;
    TempoDaFraseDoCarregamento = TempoDoCarregamento(Frase->Texto);
}

void UPDSInstanciaDoJogo::QuandoComecarACarregar(const FString& Mapa)
{
    // Outro mapa abrindo: a tela da escolha ficou para trás (o ouvido das teclas para de comandá-la).
    bEscolhaAberta = false;
    // No editor o MoviePlayer não roda; sem fase abrindo (o menu, o mapa recarregado à mão), sem tela.
    if (GIsEditor || !bMostrarCarregamento || !TelaDeCarregamento || !IsMoviePlayerEnabled())
    {
        return;
    }
    WidgetDeCarregamento = CreateWidget<UUserWidget>(this, TelaDeCarregamento);
    if (!WidgetDeCarregamento)
    {
        return;
    }
    FLoadingScreenAttributes Atributos;
    Atributos.WidgetLoadingScreen = WidgetDeCarregamento->TakeWidget();
    // Some sozinha quando o mapa termina, mas não antes do tempo de ler a frase.
    Atributos.bAutoCompleteWhenLoadingCompletes = true;
    Atributos.MinimumLoadingScreenDisplayTime = TempoDaFraseDoCarregamento;
    GetMoviePlayer()->SetupLoadingScreen(Atributos);
}

void UPDSInstanciaDoJogo::QuandoTerminarDeCarregar(UWorld* Mundo)
{
    // O MoviePlayer já soltou o widget; a instância solta o dela (a próxima fase cria outro). E a frase vale só
    // para este carregamento: o próximo que não passar por AbrirFase (recomeçar o treino, um Open Level de
    // Blueprint) vem sem tela, em vez de com a frase velha.
    WidgetDeCarregamento = nullptr;
    bMostrarCarregamento = false;
    // O volume das opções de novo: a troca de mapa pode ter tirado o mix (a música voltaria a 100%).
    AplicarSom();
}

void UPDSInstanciaDoJogo::Shutdown()
{
    if (Ouvido.IsValid() && FSlateApplication::IsInitialized())
    {
        FSlateApplication::Get().UnregisterInputPreProcessor(Ouvido);
    }
    Ouvido.Reset();
    FCoreUObjectDelegates::PreLoadMap.RemoveAll(this);
    FCoreUObjectDelegates::PostLoadMapWithWorld.RemoveAll(this);
    PDS_AVISO_DE_IR_PARA_O_FUNDO().RemoveAll(this);
    if (UInputDeviceSubsystem* Aparelhos = UInputDeviceSubsystem::Get())
    {
        Aparelhos->OnInputHardwareDeviceChanged.RemoveDynamic(this, &UPDSInstanciaDoJogo::QuandoMudouOAparelho);
    }
    // As respostas da plataforma que chegarem depois daqui não fazem mais nada.
    bDesligando = true;
    bPlataformaPronta = false;
    if (AvisoDeEntrada.IsValid())
    {
        if (IOnlineSubsystem* Plataforma = ObterPlataforma())
        {
            if (IOnlineIdentityPtr Identidade = Plataforma->GetIdentityInterface())
            {
                Identidade->ClearOnLoginCompleteDelegate_Handle(UsuarioDaPlataforma, AvisoDeEntrada);
            }
        }
    }
    // Fechar o jogo no meio da fase não perde as estatísticas da sessão.
    SalvarNaHora(false);
    FTSTicker::GetCoreTicker().RemoveTicker(RelogioDoSalvo);
    Super::Shutdown();
}

float UPDSInstanciaDoJogo::GetPosicaoDosCreditos(float AlturaDaTela) const
{
    return AlturaDaTela - RolagemDosCreditos.Subiu;
}

void UPDSInstanciaDoJogo::ComecarCreditos()
{
    RolagemDosCreditos = FRolagem();
    ConfirmarSegurados.Reset();
}

bool UPDSInstanciaDoJogo::AvancarCreditos(float Dt, bool bSegurando, float AlturaDaTela)
{
    return PDS::Regras::AvancarCreditos(RolagemDosCreditos, Dt, bSegurando, AlturaDosCreditos(ItensDosCreditos), AlturaDaTela);
}

FText UPDSInstanciaDoJogo::GetTextoDoRelogio(float Segundos)
{
    const double Ms = FMath::RoundToDouble(FMath::Max(0.0, static_cast<double>(Segundos)) * 1000.0);
    return FText::FromString(UTF8_TO_TCHAR(TextoDoRelogio(static_cast<long long>(Ms)).c_str()));
}

TArray<FPDSLinhaDeEstatistica> UPDSInstanciaDoJogo::GetEstatisticas() const
{
    FTotaisDasTabelas Totais;
    Totais.Conquistas = static_cast<int>(TabelaDeConquistas.size());
    Totais.Fichas = static_cast<int>(TabelaDoBestiario.size());
    Totais.FichasReveladas = FichasReveladas(TabelaDoBestiario, Progresso.Bestiario);
    TArray<FPDSLinhaDeEstatistica> Saida;
    for (const FLinhaDeEstatistica& Linha : LinhasDasEstatisticas(Progresso, Totais))
    {
        FPDSLinhaDeEstatistica Nova;
        // O grupo e o rótulo são textos inteiros do núcleo; o valor é montado lá e já vem no idioma do jogo.
        Nova.Grupo = FText::FromString(PDSTextoDaTela(Linha.Grupo));
        Nova.Rotulo = FText::FromString(PDSTextoDaTela(Linha.Rotulo));
        Nova.Valor = FText::FromString(UTF8_TO_TCHAR(Linha.Valor.c_str()));
        Saida.Add(Nova);
    }
    return Saida;
}

bool UPDSInstanciaDoJogo::EscolherFase(int32 Fase)
{
    if (!PodeEscolherFase(Progresso.FaseAlcancada, Fase))
    {
        return false;
    }
    PrepararEscolha(Fase);
    bFaseAvulsa = true;     // depois do PrepararEscolha, que zera
    return true;
}

TArray<FPDSFaseParaEscolher> UPDSInstanciaDoJogo::GetFasesParaEscolher() const
{
    TArray<FPDSFaseParaEscolher> Saida;
    FString Texto;
    if (!PDSCarregarTabela(Texto, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Fases.csv"))))
    {
        return Saida;
    }
    std::vector<std::string> Erros;
    const std::vector<FFase> Fases = LerFases(std::string(TCHAR_TO_UTF8(*Texto)), Erros);
    for (const FFaseParaEscolher& F : FasesParaEscolher(Fases, Progresso.FaseAlcancada, Progresso.RecordesDasFases))
    {
        FPDSFaseParaEscolher Nova;
        Nova.Numero = F.Numero;
        Nova.Nome = FText::FromString(UTF8_TO_TCHAR(F.Nome.c_str()));
        Nova.bLiberada = F.Liberada;
        Nova.Medalha = static_cast<EPDSMedalha>(F.Medalha);
        Nova.MelhorTempo = F.MelhorTempo;
        Saida.Add(Nova);
    }
    return Saida;
}

const FReliquia* UPDSInstanciaDoJogo::ReliquiaDoId(FName Id) const
{
    for (const FReliquia& Reliquia : TabelaDeReliquias)
    {
        if (FName(UTF8_TO_TCHAR(Reliquia.Id.c_str())) == Id)
        {
            return &Reliquia;
        }
    }
    return nullptr;
}

bool UPDSInstanciaDoJogo::GuardarReliquiaAchada(FName Id)
{
    const FReliquia* Reliquia = ReliquiaDoId(Id);
    if (!Reliquia)
    {
        UE_LOG(LogPunhos, Warning, TEXT("Relíquia %s não está em Data/Reliquias.csv"), *Id.ToString());
        return false;
    }
    // O id da tabela, com as maiúsculas dela.
    if (!GuardarReliquia(Progresso.Reliquias, Reliquia->Id))
    {
        return false;
    }
    AoAcharReliquia.Broadcast(Id, FText::FromString(UTF8_TO_TCHAR(Reliquia->Nome.c_str())));
    ConferirAgora();
    Salvar();
    return true;
}

bool UPDSInstanciaDoJogo::TemReliquiaAchada(FName Id) const
{
    const FReliquia* Reliquia = ReliquiaDoId(Id);
    return Reliquia && TemReliquia(Progresso.Reliquias, Reliquia->Id);
}

TArray<FPDSFichaDaReliquia> UPDSInstanciaDoJogo::GetReliquias() const
{
    TArray<FPDSFichaDaReliquia> Saida;
    for (const FReliquia& Reliquia : TabelaDeReliquias)
    {
        FPDSFichaDaReliquia& Nova = Saida.AddDefaulted_GetRef();
        Nova.Id = FName(UTF8_TO_TCHAR(Reliquia.Id.c_str()));
        Nova.Fase = Reliquia.Fase;
        Nova.bAchada = TemReliquia(Progresso.Reliquias, Reliquia.Id);
        if (Nova.bAchada)
        {
            Nova.Nome = FText::FromString(UTF8_TO_TCHAR(Reliquia.Nome.c_str()));
            Nova.Texto = FText::FromString(UTF8_TO_TCHAR(Reliquia.Texto.c_str()));
        }
    }
    return Saida;
}

int32 UPDSInstanciaDoJogo::GetReliquiasAchadas(int32 Fase) const
{
    return ReliquiasAchadas(TabelaDeReliquias, Progresso.Reliquias, Fase);
}

int32 UPDSInstanciaDoJogo::GetTotalDeReliquias(int32 Fase) const
{
    return ReliquiasNaFase(TabelaDeReliquias, Fase);
}
