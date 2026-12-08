// PUNHOS DE SHAOLIN — a instância do jogo. Ver PDSInstanciaDoJogo.h.
#include "PDSInstanciaDoJogo.h"

#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/GameUserSettings.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "PDSComponenteCombate.h"
#include "PDSLutador.h"
#include "PunhosDeShaolin.h"
#include "Sound/SoundClass.h"
#include "Sound/SoundMix.h"

using namespace PDS::Regras;

namespace
{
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

EPDSItemDoMenu ParaItem(EItemDoMenu Item)
{
    switch (Item)
    {
    case EItemDoMenu::Continuar: return EPDSItemDoMenu::Continuar;
    case EItemDoMenu::Opcoes: return EPDSItemDoMenu::Opcoes;
    case EItemDoMenu::Sair: return EPDSItemDoMenu::Sair;
    case EItemDoMenu::NovoJogo: break;
    }
    return EPDSItemDoMenu::NovoJogo;
}

// Jogador da tela (0 ou 1) para o do núcleo (1 ou 2).
int NoNucleo(int32 Jogador)
{
    return Jogador == 1 ? 2 : 1;
}
} // namespace

void UPDSInstanciaDoJogo::Init()
{
    Super::Init();
    FString Texto;
    // Sem arquivo (primeira vez) o texto fica vazio e o núcleo devolve o progresso padrão.
    FFileHelper::LoadFileToString(Texto, *CaminhoDoProgresso());
    Progresso = LerProgresso(std::string(TCHAR_TO_UTF8(*Texto)));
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

EPDSDificuldade UPDSInstanciaDoJogo::DificuldadeAtual(const UObject* Contexto)
{
    const UPDSInstanciaDoJogo* Instancia = Obter(Contexto);
    return Instancia ? Instancia->GetDificuldade() : EPDSDificuldade::Normal;
}

FString UPDSInstanciaDoJogo::CaminhoDoProgresso() const
{
    return FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("Progresso.txt"));
}

void UPDSInstanciaDoJogo::Salvar() const
{
    const FString Texto = UTF8_TO_TCHAR(EscreverProgresso(Progresso).c_str());
    if (!FFileHelper::SaveStringToFile(Texto, *CaminhoDoProgresso(), FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM))
    {
        UE_LOG(LogPunhos, Error, TEXT("Não consegui gravar %s."), *CaminhoDoProgresso());
    }
}

// ── Menu ─────────────────────────────────────────────────────────────────────────────────

TArray<EPDSItemDoMenu> UPDSInstanciaDoJogo::GetItensDoMenu() const
{
    TArray<EPDSItemDoMenu> Itens;
    for (const EItemDoMenu Item : ItensDoMenu(Progresso))
    {
        Itens.Add(ParaItem(Item));
    }
    return Itens;
}

EPDSDificuldade UPDSInstanciaDoJogo::GetDificuldade() const
{
    return ParaDificuldade(Progresso.Dificuldade);
}

void UPDSInstanciaDoJogo::PrepararEscolha(int32 Inicio)
{
    Escolha = FEscolha();
    FaseDeInicio = Inicio;
    bTemSalvo[0] = bTemSalvo[1] = false;
    bVenceu = false;
    AoMudarEscolha.Broadcast();
}

void UPDSInstanciaDoJogo::NovoJogo(EPDSDificuldade Nivel)
{
    Progresso.Dificuldade = ParaNivel(Nivel);
    Salvar();
    PrepararEscolha(1);
}

void UPDSInstanciaDoJogo::Continuar()
{
    PrepararEscolha(Progresso.FaseAlcancada);
}

void UPDSInstanciaDoJogo::Sair()
{
    UKismetSystemLibrary::QuitGame(this, nullptr, EQuitPreference::Quit, false);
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

void UPDSInstanciaDoJogo::ConfirmarMonge(int32 Jogador)
{
    PDS::Regras::ConfirmarMonge(Escolha, NoNucleo(Jogador));
    AoMudarEscolha.Broadcast();
}

void UPDSInstanciaDoJogo::EntrarJogador2()
{
    PDS::Regras::EntrarJogador2(Escolha);
    AoMudarEscolha.Broadcast();
}

bool UPDSInstanciaDoJogo::VoltarNaEscolha()
{
    const bool bDesfez = PDS::Regras::VoltarNaEscolha(Escolha);
    AoMudarEscolha.Broadcast();
    return bDesfez;
}

bool UPDSInstanciaDoJogo::EscolhaPronta() const
{
    return PDS::Regras::EscolhaPronta(Escolha);
}

FName UPDSInstanciaDoJogo::GetMonge(int32 Jogador) const
{
    const std::vector<std::string> Monges = MongesEscolhidos(Escolha);
    const size_t Indice = Jogador == 1 ? 1 : 0;
    return Indice < Monges.size() ? FName(UTF8_TO_TCHAR(Monges[Indice].c_str())) : NAME_None;
}

bool UPDSInstanciaDoJogo::JogadorConfirmou(int32 Jogador) const
{
    return Jogador == 1 ? Escolha.Jogador2Confirmou : Escolha.Jogador1Confirmou;
}

bool UPDSInstanciaDoJogo::ComecarLuta()
{
    if (!EscolhaPronta())
    {
        return false;
    }
    ++Progresso.Estatisticas.Partidas;
    Salvar();
    return AbrirFase(FaseDeInicio);
}

// ── Fases ────────────────────────────────────────────────────────────────────────────────

bool UPDSInstanciaDoJogo::AbrirFase(int32 Fase)
{
    const FString Caminho = FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Fases.csv"));
    FString Texto;
    if (!FFileHelper::LoadFileToString(Texto, *Caminho))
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
    FaseAtual = Fase;
    UGameplayStatics::OpenLevel(this, FName(UTF8_TO_TCHAR(Linha->Mapa.c_str())));
    return true;
}

void UPDSInstanciaDoJogo::IrParaMenu()
{
    FaseAtual = 0;
    UGameplayStatics::OpenLevel(this, MapaDoMenu);
}

bool UPDSInstanciaDoJogo::RegistrarFaseConcluida(int32 Fase, const TArray<APDSLutador*>& Jogadores, const TArray<int32>& Vidas)
{
    bTemSalvo[0] = bTemSalvo[1] = false;
    for (int32 i = 0; i < Jogadores.Num() && i < 2; ++i)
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
    if (bUltima)
    {
        ++Progresso.Estatisticas.Vitorias;
        int64 Melhor = 0;
        for (int32 i = 0; i < 2; ++i)
        {
            Melhor = bTemSalvo[i] ? FMath::Max<int64>(Melhor, Salvos[i].Pontos) : Melhor;
        }
        RegistrarRecorde(Progresso, Melhor);
        ProximaFase = 0;
        bVenceu = true;
    }
    else
    {
        RegistrarFaseAlcancada(Progresso, Fase + 1);
        ProximaFase = Fase + 1;
    }
    Salvar();
    return bUltima;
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
    bTemSalvo[0] = bTemSalvo[1] = false;
    const bool bRecorde = RegistrarRecorde(Progresso, Pontos);
    Salvar();
    return bRecorde;
}

bool UPDSInstanciaDoJogo::PegarJogadorSalvo(int32 Jogador, FJogadorSalvo& Saida) const
{
    if (Jogador < 0 || Jogador > 1 || !bTemSalvo[Jogador])
    {
        return false;
    }
    Saida = Salvos[Jogador];
    return true;
}

void UPDSInstanciaDoJogo::ContarInimigo(bool bFinalizado)
{
    // Só na memória: grava junto com o resto na próxima passagem de fase (o disco não precisa de um acesso por morte).
    ++Progresso.Estatisticas.Inimigos;
    if (bFinalizado)
    {
        ++Progresso.Estatisticas.Finalizacoes;
    }
}

bool UPDSInstanciaDoJogo::ConsumirVitoria()
{
    const bool bEra = bVenceu;
    bVenceu = false;
    return bEra;
}

// ── Opções ───────────────────────────────────────────────────────────────────────────────

FPDSOpcoes UPDSInstanciaDoJogo::GetOpcoes() const
{
    const FOpcoes& O = Progresso.Opcoes;
    FPDSOpcoes Saida;
    Saida.Musica = O.Musica;
    Saida.Efeitos = O.Efeitos;
    Saida.bTremor = O.Tremor;
    Saida.bTelaCheia = O.TelaCheia;
    Saida.Qualidade = O.Qualidade == EQualidade::Media ? EPDSQualidade::Media : EPDSQualidade::Alta;
    Saida.bSangue = O.Sangue;
    return Saida;
}

void UPDSInstanciaDoJogo::DefinirOpcoes(const FPDSOpcoes& Novas)
{
    FOpcoes& O = Progresso.Opcoes;
    O.Musica = FMath::Clamp(Novas.Musica, 0.f, 1.f);
    O.Efeitos = FMath::Clamp(Novas.Efeitos, 0.f, 1.f);
    O.Tremor = Novas.bTremor;
    O.TelaCheia = Novas.bTelaCheia;
    O.Qualidade = Novas.Qualidade == EPDSQualidade::Media ? EQualidade::Media : EQualidade::Alta;
    O.Sangue = Novas.bSangue;
    AplicarOpcoes();
    Salvar();
}

void UPDSInstanciaDoJogo::AplicarOpcoes()
{
    const FOpcoes& O = Progresso.Opcoes;
#if !WITH_EDITOR
    // No editor a janela e a qualidade são do editor: mexer nelas atrapalha quem está trabalhando.
    if (UGameUserSettings* Ajustes = GEngine ? GEngine->GetGameUserSettings() : nullptr)
    {
        Ajustes->SetFullscreenMode(O.TelaCheia ? EWindowMode::WindowedFullscreen : EWindowMode::Windowed);
        // 3 = épico (o alvo de imagem), 2 = alto: a "Média" do protótipo para PCs mais fracos.
        Ajustes->SetOverallScalabilityLevel(O.Qualidade == EQualidade::Media ? 2 : 3);
        Ajustes->ApplySettings(false);
    }
#endif
    if (MixDasOpcoes)
    {
        if (ClasseDaMusica)
        {
            UGameplayStatics::SetSoundMixClassOverride(this, MixDasOpcoes, ClasseDaMusica, O.Musica, 1.f, 0.f, true);
        }
        if (ClasseDosEfeitos)
        {
            UGameplayStatics::SetSoundMixClassOverride(this, MixDasOpcoes, ClasseDosEfeitos, O.Efeitos, 1.f, 0.f, true);
        }
        UGameplayStatics::PushSoundMixModifier(this, MixDasOpcoes);
    }
}
