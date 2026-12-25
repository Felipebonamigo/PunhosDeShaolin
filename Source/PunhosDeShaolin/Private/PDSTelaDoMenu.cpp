// PUNHOS DE SHAOLIN — a tela do menu. Ver PDSTelaDoMenu.h.
#include "PDSTelaDoMenu.h"

#include "Components/PanelWidget.h"
#include "Components/TextBlock.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSLinhaDoMenu.h"
#include "PDSTabelas.h"
#include "PDSTextosDaTela.h"
#include "PDSEstatisticas.h"

namespace
{
FString LigadoOuNao(bool bLigado)
{
    return bLigado ? PDSTextoDaTela(PDS_TX(TEXT("Ligado"))) : PDSTextoDaTela(PDS_TX(TEXT("Desligado")));
}

FString EmPorcento(float Valor)
{
    return FString::Printf(TEXT("%d%%"), FMath::RoundToInt(Valor * 100.f));
}

// De 10 em 10, sem sobra de ponto flutuante.
float Andar(float Valor, int32 Passo)
{
    return FMath::Clamp(FMath::RoundToInt(Valor * 10.f) + Passo, 0, 10) / 10.f;
}
} // namespace

UPDSInstanciaDoJogo* UPDSTelaDoMenu::Jogo() const
{
    return GetGameInstance<UPDSInstanciaDoJogo>();
}

void UPDSTelaDoMenu::NativeOnInitialized()
{
    Super::NativeOnInitialized();
    SetIsFocusable(true);
}

void UPDSTelaDoMenu::NativeConstruct()
{
    Super::NativeConstruct();
    if (APlayerController* Controle = GetOwningPlayer())
    {
        Controle->SetInputMode(FInputModeUIOnly());
        Controle->SetShowMouseCursor(true);
    }
    bool bVenceu = false;
    if (UPDSInstanciaDoJogo* Instancia = Jogo())
    {
        Instancia->AoMudarEscolha.AddUniqueDynamic(this, &UPDSTelaDoMenu::QuandoMudarEscolha);
        Instancia->AoSairDaEscolha.AddUniqueDynamic(this, &UPDSTelaDoMenu::QuandoSairDaEscolha);
        bVenceu = Instancia->ConsumirVitoria();
    }
    IrPara(bVenceu ? EPDSPaginaDoMenu::Vitoria : EPDSPaginaDoMenu::Titulo);
}

void UPDSTelaDoMenu::NativeDestruct()
{
    if (UPDSInstanciaDoJogo* Instancia = Jogo())
    {
        Instancia->AoMudarEscolha.RemoveDynamic(this, &UPDSTelaDoMenu::QuandoMudarEscolha);
        Instancia->AoSairDaEscolha.RemoveDynamic(this, &UPDSTelaDoMenu::QuandoSairDaEscolha);
    }
    Super::NativeDestruct();
}

// ── Páginas ──────────────────────────────────────────────────────────────────────────────
void UPDSTelaDoMenu::IrPara(EPDSPaginaDoMenu Nova, int32 LinhaComFoco)
{
    Pagina = Nova;
    QuadroDaTroca = GFrameCounter;
    ProntosHa = 0.f;
    Linhas->ClearChildren();
    FString NovoTitulo = PDSTextoDaTela(PDS_TX(TEXT("PUNHOS DE SHAOLIN")));
    FString Debaixo;
    switch (Nova)
    {
    case EPDSPaginaDoMenu::Titulo:
        Debaixo = PDSTextoDaTela(PDS_TX(TEXT("Aperte qualquer botão")));
        break;
    case EPDSPaginaDoMenu::Vitoria:
        NovoTitulo = PDSTextoDaTela(PDS_TX(TEXT("VITÓRIA")));
        Debaixo = PDSTextoDaTela(PDS_TX(TEXT("Aperte qualquer botão")));
        break;
    case EPDSPaginaDoMenu::Principal:
        if (const UPDSInstanciaDoJogo* Instancia = Jogo(); Instancia && Instancia->GetRecorde() > 0)
        {
            Debaixo = PDSTextoDaTela(PDS_TX(TEXT("Recorde de pontos"))) + TEXT(": ")
                + UTF8_TO_TCHAR(PDS::Regras::TextoDoNumero(Instancia->GetRecorde()).c_str());
        }
        MontarPrincipal();
        break;
    case EPDSPaginaDoMenu::Dificuldade:
        NovoTitulo = PDSTextoDaTela(PDS_TX(TEXT("DIFICULDADE")));
        MontarDificuldade();
        break;
    case EPDSPaginaDoMenu::Escolha:
        NovoTitulo = PDSTextoDaTela(PDS_TX(TEXT("ESCOLHA O MONGE")));
        break;
    case EPDSPaginaDoMenu::Opcoes:
        NovoTitulo = PDSTextoDaTela(PDS_TX(TEXT("OPÇÕES")));
        MontarOpcoes();
        break;
    case EPDSPaginaDoMenu::Apagar:
        NovoTitulo = PDSTextoDaTela(PDS_TX(TEXT("APAGAR O PROGRESSO?")));
        Debaixo = PDSTextoDaTela(PDS_TX(TEXT("As opções ficam. O resto não volta.")));
        // O "Não" vem primeiro, com o foco: apertar duas vezes sem ler não apaga nada.
        NovaLinha(PDSTextoDaTela(PDS_TX(TEXT("Não"))), [this] { Voltar(); });
        NovaLinha(PDSTextoDaTela(PDS_TX(TEXT("Apagar"))), [this]
        {
            if (UPDSInstanciaDoJogo* Instancia = Jogo())
            {
                Instancia->ApagarProgresso();
            }
            IrPara(EPDSPaginaDoMenu::Principal);
        });
        break;
    }
    const bool bEscolha = Nova == EPDSPaginaDoMenu::Escolha;
    Lado->SetVisibility(bEscolha ? ESlateVisibility::Collapsed : ESlateVisibility::SelfHitTestInvisible);
    Titulo->SetText(FText::FromString(NovoTitulo));
    TituloDaEscolha->SetText(FText::FromString(NovoTitulo));
    Subtitulo->SetText(FText::FromString(Debaixo));
    Escolha->SetVisibility(bEscolha ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
    if (bEscolha)
    {
        Prontos = EscreverVagas();
    }
    FocoPendente = Linhas->GetChildrenCount() > 0 ? FMath::Clamp(LinhaComFoco, 0, Linhas->GetChildrenCount() - 1) : -1;
    bFocar = true;
}

void UPDSTelaDoMenu::Voltar()
{
    switch (Pagina)
    {
    case EPDSPaginaDoMenu::Principal: IrPara(EPDSPaginaDoMenu::Titulo); break;
    case EPDSPaginaDoMenu::Dificuldade:
    case EPDSPaginaDoMenu::Opcoes: IrPara(EPDSPaginaDoMenu::Principal); break;
    case EPDSPaginaDoMenu::Apagar: IrPara(EPDSPaginaDoMenu::Opcoes); break;
    default: break;     // no título não há para onde voltar; na escolha, quem volta é a instância
    }
}

UPDSLinhaDoMenu* UPDSTelaDoMenu::NovaLinha(const FString& Nome, TFunction<void()> AoEscolher)
{
    UPDSLinhaDoMenu* Linha = ClasseDaLinha ? CreateWidget<UPDSLinhaDoMenu>(this, ClasseDaLinha) : nullptr;
    if (Linha)
    {
        Linhas->AddChild(Linha);
        Linha->Escrever(Nome);
        Linha->AoEscolher = MoveTemp(AoEscolher);
    }
    return Linha;
}

void UPDSTelaDoMenu::MontarPrincipal()
{
    UPDSInstanciaDoJogo* Instancia = Jogo();
    if (!Instancia)
    {
        return;
    }
    for (const EPDSItemDoMenu Item : Instancia->GetItensDoMenu())
    {
        TFunction<void()> Fazer;
        switch (Item)
        {
        case EPDSItemDoMenu::NovoJogo: Fazer = [this] { IrPara(EPDSPaginaDoMenu::Dificuldade, 1); }; break;
        case EPDSItemDoMenu::Continuar:
            Fazer = [this]
            {
                Jogo()->Continuar();
                IrPara(EPDSPaginaDoMenu::Escolha);
            };
            break;
        case EPDSItemDoMenu::Opcoes: Fazer = [this] { IrPara(EPDSPaginaDoMenu::Opcoes); }; break;
        case EPDSItemDoMenu::Sair: Fazer = [this] { Jogo()->Sair(); }; break;
        default: continue;      // os outros modos entram com as telas deles (PC-48)
        }
        NovaLinha(UPDSInstanciaDoJogo::GetNomeDoItemDoMenu(Item).ToString(), MoveTemp(Fazer));
    }
}

void UPDSTelaDoMenu::MontarDificuldade()
{
    const TPair<FString, EPDSDificuldade> Niveis[] = {
        { PDSTextoDaTela(PDS_TX(TEXT("Fácil"))), EPDSDificuldade::Facil },
        { PDSTextoDaTela(PDS_TX(TEXT("Normal"))), EPDSDificuldade::Normal },
        { PDSTextoDaTela(PDS_TX(TEXT("Difícil"))), EPDSDificuldade::Dificil },
    };
    for (const TPair<FString, EPDSDificuldade>& Nivel : Niveis)
    {
        NovaLinha(Nivel.Key, [this, Qual = Nivel.Value]
        {
            if (UPDSInstanciaDoJogo* Instancia = Jogo())
            {
                Instancia->NovoJogo(Qual);
                IrPara(EPDSPaginaDoMenu::Escolha);
            }
        });
    }
}

// ── Opções ───────────────────────────────────────────────────────────────────────────────
void UPDSTelaDoMenu::NovaOpcao(const FString& Nome, TFunction<FString(const FPDSOpcoes&)> Ler, TFunction<void(FPDSOpcoes&, int32)> Mudar)
{
    UPDSLinhaDoMenu* Linha = NovaLinha(Nome, nullptr);
    if (!Linha || !Jogo())
    {
        return;
    }
    Linha->Escrever(Nome, Ler(Jogo()->GetOpcoes()));
    Linha->AoMudar = [this, Linha, Nome, Ler, Mudar](int32 Passo)
    {
        if (UPDSInstanciaDoJogo* Instancia = Jogo())
        {
            FPDSOpcoes Novas = Instancia->GetOpcoes();
            Mudar(Novas, Passo);
            Instancia->DefinirOpcoes(Novas);
            Linha->Escrever(Nome, Ler(Instancia->GetOpcoes()));
        }
    };
}

void UPDSTelaDoMenu::MontarOpcoes()
{
    NovaOpcao(PDSTextoDaTela(PDS_TX(TEXT("Música"))), [](const FPDSOpcoes& O) { return EmPorcento(O.Musica); },
              [](FPDSOpcoes& O, int32 Passo) { O.Musica = Andar(O.Musica, Passo); });
    NovaOpcao(PDSTextoDaTela(PDS_TX(TEXT("Efeitos"))), [](const FPDSOpcoes& O) { return EmPorcento(O.Efeitos); },
              [](FPDSOpcoes& O, int32 Passo) { O.Efeitos = Andar(O.Efeitos, Passo); });
    NovaOpcao(PDSTextoDaTela(PDS_TX(TEXT("Tremor da câmera"))), [](const FPDSOpcoes& O) { return LigadoOuNao(O.bTremor); },
              [](FPDSOpcoes& O, int32) { O.bTremor = !O.bTremor; });
    NovaOpcao(PDSTextoDaTela(PDS_TX(TEXT("Sangue"))), [](const FPDSOpcoes& O) { return LigadoOuNao(O.bSangue); },
              [](FPDSOpcoes& O, int32) { O.bSangue = !O.bSangue; });
    if (UPDSInstanciaDoJogo::EhPC())
    {
        NovaOpcao(PDSTextoDaTela(PDS_TX(TEXT("Tela cheia"))), [](const FPDSOpcoes& O) { return LigadoOuNao(O.bTelaCheia); },
                  [](FPDSOpcoes& O, int32) { O.bTelaCheia = !O.bTelaCheia; });
        NovaOpcao(PDSTextoDaTela(PDS_TX(TEXT("Qualidade"))),
                  [](const FPDSOpcoes& O)
                  {
                      return O.Qualidade == EPDSQualidade::Alta ? PDSTextoDaTela(PDS_TX(TEXT("Alta"))) : PDSTextoDaTela(PDS_TX(TEXT("Média")));
                  },
                  [](FPDSOpcoes& O, int32)
                  {
                      O.Qualidade = O.Qualidade == EPDSQualidade::Alta ? EPDSQualidade::Media : EPDSQualidade::Alta;
                  });
    }
    NovaLinha(PDSTextoDaTela(PDS_TX(TEXT("Apagar o progresso"))), [this] { IrPara(EPDSPaginaDoMenu::Apagar); });
    NovaLinha(PDSTextoDaTela(PDS_TX(TEXT("Voltar"))), [this] { Voltar(); });
}

// ── A escolha dos monges ─────────────────────────────────────────────────────────────────
void UPDSTelaDoMenu::QuandoMudarEscolha()
{
    if (Pagina != EPDSPaginaDoMenu::Escolha)
    {
        return;
    }
    const int32 Agora = EscreverVagas();
    if (USoundBase* Som = Agora > Prontos ? SomDeConfirmar : SomDePassar)
    {
        PlaySound(Som);
    }
    Prontos = Agora;
}

int32 UPDSTelaDoMenu::EscreverVagas()
{
    const UPDSInstanciaDoJogo* Instancia = Jogo();
    if (!Instancia)
    {
        return 0;
    }
    int32 Confirmados = 0;
    UTextBlock* const Vagas[] = { Vaga1, Vaga2, Vaga3, Vaga4 };
    for (int32 i = 0; i < UE_ARRAY_COUNT(Vagas); ++i)
    {
        FString Texto = FString::Printf(TEXT("J%d"), i + 1);
        if (Instancia->JogadorEntrou(i))
        {
            const FName Monge = Instancia->GetMonge(i);
            Texto += TEXT("   ") + Instancia->GetNomeDoLutador(Monge).ToUpper().ToString() + TEXT("\n") + Instancia->GetTituloDoLutador(Monge).ToString();
            Texto += TEXT("\n") + (Instancia->JogadorConfirmou(i) ? PDSTextoDaTela(PDS_TX(TEXT("PRONTO"))) : FString(TEXT("<   >")));
            Confirmados += Instancia->JogadorConfirmou(i) ? 1 : 0;
        }
        else
        {
            Texto += TEXT("\n") + PDSTextoDaTela(PDS_TX(TEXT("Aperte Start para entrar")));
        }
        Vagas[i]->SetText(FText::FromString(Texto));
        // A cor do jogador, clareada: o azul e o vermelho puros somem na tinta escura.
        Vagas[i]->SetColorAndOpacity(FSlateColor(FMath::Lerp(Instancia->GetCorDoJogador(i), FLinearColor::White, 0.4f)));
        Vagas[i]->SetRenderOpacity(Instancia->JogadorEntrou(i) ? 1.f : 0.7f);
    }
    return Confirmados;
}

void UPDSTelaDoMenu::QuandoSairDaEscolha()
{
    IrPara(EPDSPaginaDoMenu::Principal);
}

void UPDSTelaDoMenu::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    if (bFocar)
    {
        bFocar = false;
        if (UPDSLinhaDoMenu* Linha = FocoPendente >= 0 ? Cast<UPDSLinhaDoMenu>(Linhas->GetChildAt(FocoPendente)) : nullptr)
        {
            Linha->Focar();
        }
        else
        {
            SetKeyboardFocus();
        }
    }
    UPDSInstanciaDoJogo* Instancia = Jogo();
    if (Pagina != EPDSPaginaDoMenu::Escolha || !Instancia)
    {
        return;
    }
    ProntosHa = Instancia->EscolhaPronta() ? ProntosHa + InDeltaTime : 0.f;
    if (ProntosHa >= EsperaAntesDaLuta)
    {
        ProntosHa = 0.f;
        if (!Instancia->ComecarLuta())
        {
            IrPara(EPDSPaginaDoMenu::Principal);
        }
    }
}

// ── Botões ───────────────────────────────────────────────────────────────────────────────
bool UPDSTelaDoMenu::SairDoTitulo()
{
    if (Pagina != EPDSPaginaDoMenu::Titulo && Pagina != EPDSPaginaDoMenu::Vitoria)
    {
        return false;
    }
    if (SomDeConfirmar)
    {
        PlaySound(SomDeConfirmar);
    }
    IrPara(EPDSPaginaDoMenu::Principal);
    return true;
}

FReply UPDSTelaDoMenu::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
    if (Pagina == EPDSPaginaDoMenu::Escolha || GFrameCounter == QuadroDaTroca || InKeyEvent.IsRepeat())
    {
        return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
    }
    if (SairDoTitulo())
    {
        return FReply::Handled();
    }
    const FKey Tecla = InKeyEvent.GetKey();
    if (Tecla == EKeys::Escape || Tecla == EKeys::BackSpace || Tecla == EKeys::Gamepad_FaceButton_Right)
    {
        if (SomDePassar)
        {
            PlaySound(SomDePassar);
        }
        Voltar();
        return FReply::Handled();
    }
    return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

FReply UPDSTelaDoMenu::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    SairDoTitulo();
    // Clicar fora das linhas não pode tirar o foco delas: o controle ficaria sem menu.
    bFocar = true;
    return FReply::Handled();
}
