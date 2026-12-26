// PUNHOS DE SHAOLIN — a coluna de um jogador no santuário. Ver PDSColunaDoSantuario.h.
#include "PDSColunaDoSantuario.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "PDSDiretorDaFase.h"
#include "PDSEstatisticas.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSTabelas.h"
#include "PDSTextosDaTela.h"

namespace
{
const FLinearColor Marfim(0.86f, 0.80f, 0.68f);
const FLinearColor Dourado(0.85f, 0.52f, 0.16f);
const FLinearColor Apagado(0.32f, 0.29f, 0.25f);
constexpr float TintaCheia = 0.95f;
constexpr float TintaRala = 0.22f;

// A cor de cada lado da árvore (docs/arvore-de-habilidades.md): brasa, cinza, jade e vento.
FLinearColor CorDoLado(FName Lado)
{
    if (Lado == FName(TEXT("brasa"))) return FLinearColor(0.55f, 0.09f, 0.012f);
    if (Lado == FName(TEXT("punhos"))) return FLinearColor(0.20f, 0.19f, 0.20f);
    if (Lado == FName(TEXT("montanha"))) return FLinearColor(0.035f, 0.20f, 0.11f);
    return FLinearColor(0.07f, 0.21f, 0.27f);
}

void Acender(UWidget* Peca, bool bAceso)
{
    Peca->SetVisibility(bAceso ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden);
}
} // namespace

void UPDSLinhaDoSantuario::MostrarHabilidades(const UPDSInstanciaDoJogo& Jogo, int32 Jogador, int32 Santuario, int32 Lado)
{
    Par->SetVisibility(ESlateVisibility::HitTestInvisible);
    Melhoria->SetVisibility(ESlateVisibility::Collapsed);
    const TArray<FName> Opcoes = Jogo.GetHabilidadesDoSantuario(Jogador, Santuario);
    const FName Escolhida = Jogo.GetHabilidadeEscolhida(Jogador, Santuario);
    UTextBlock* const Nomes[] = { Nome1.Get(), Nome2.Get() };
    UImage* const Tintas[] = { Tinta1.Get(), Tinta2.Get() };
    UWidget* const Tracos[] = { Traco1.Get(), Traco2.Get() };
    for (int32 I = 0; I < UE_ARRAY_COUNT(Nomes); ++I)
    {
        const bool bTem = Opcoes.IsValidIndex(I);
        const bool bEscolhida = bTem && Opcoes[I] == Escolhida;
        Nomes[I]->SetText(bTem ? Jogo.GetNomeDaHabilidade(Opcoes[I]) : FText::GetEmpty());
        Nomes[I]->SetColorAndOpacity(FSlateColor(bEscolhida || Escolhida.IsNone() ? Marfim : Apagado));
        FLinearColor Cor = bTem ? CorDoLado(Jogo.GetLadoDaHabilidade(Opcoes[I])) : FLinearColor::Transparent;
        Cor.A = !bTem ? 0.f : bEscolhida ? TintaCheia : TintaRala;
        Tintas[I]->SetColorAndOpacity(Cor);
        Acender(Tracos[I], bTem && Lado == I);
    }
}

void UPDSLinhaDoSantuario::MostrarMelhoria(const UPDSInstanciaDoJogo& Jogo, FName Monge, FName Id, bool bComCursor)
{
    Par->SetVisibility(ESlateVisibility::Collapsed);
    Melhoria->SetVisibility(ESlateVisibility::HitTestInvisible);
    const int32 Nivel = Jogo.GetNivelDaMelhoria(Monge, Id);
    const int32 Niveis = Jogo.GetNiveisDaMelhoria(Id);
    const int32 Preco = Jogo.GetCustoDaMelhoria(Monge, Id);
    const bool bDa = Preco >= 0 && Preco <= Jogo.GetExperiencia();
    Nome->SetText(Jogo.GetNomeDaMelhoria(Id));
    Nome->SetColorAndOpacity(FSlateColor(bDa || Preco < 0 ? Marfim : Apagado));
    Custo->SetText(FText::FromString(Preco < 0 ? PDSTextoDaTela(PDS_TX(TEXT("completo")))
        : FString(UTF8_TO_TCHAR(PDS::Regras::TextoDoNumero(Preco).c_str()))));
    Custo->SetColorAndOpacity(FSlateColor(bDa ? Dourado : Apagado));
    UImage* const Contas[] = { Conta1.Get(), Conta2.Get(), Conta3.Get() };
    for (int32 I = 0; I < UE_ARRAY_COUNT(Contas); ++I)
    {
        Contas[I]->SetVisibility(I < Niveis ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
        Contas[I]->SetColorAndOpacity(I < Nivel ? Dourado : FLinearColor(0.09f, 0.055f, 0.035f));
    }
    Acender(Traco, bComCursor);
}

FName UPDSColunaDoSantuario::Monge() const
{
    const UPDSInstanciaDoJogo* Jogo = UPDSInstanciaDoJogo::Obter(this);
    return Jogo ? Jogo->GetMonge(Jogador) : NAME_None;
}

void UPDSColunaDoSantuario::Abrir(int32 NovoJogador, const APDSDiretorDaFase& Diretor)
{
    Jogador = NovoJogador;
    bAvisando = false;
    Santuarios.Reset();
    Melhorias.Reset();
    Feitas.Reset();
    Linhas->ClearChildren();
    const UPDSInstanciaDoJogo* Jogo = UPDSInstanciaDoJogo::Obter(this);
    if (!Jogo || !ClasseDaLinha)
    {
        return;
    }
    Nome->SetText(Jogo->GetNomeDoLutador(Monge()));
    Marca->SetColorAndOpacity(Jogo->GetCorDoJogador(Jogador));
    for (int32 Santuario = 1; Santuario <= Jogo->GetSantuariosAbertos(); ++Santuario)
    {
        if (!Jogo->GetHabilidadesDoSantuario(Jogador, Santuario).IsEmpty())
        {
            Santuarios.Add(Santuario);
        }
    }
    Melhorias = Jogo->GetMelhorias();
    Onde = PDS::Regras::ComecarCursor(Santuarios.Num());
    for (int32 I = 0; I < Santuarios.Num() + Melhorias.Num(); ++I)
    {
        if (UPDSLinhaDoSantuario* Linha = CreateWidget<UPDSLinhaDoSantuario>(this, ClasseDaLinha))
        {
            Linhas->AddChild(Linha);
            Feitas.Add(Linha);
        }
    }
    Atualizar(Diretor);
}

bool UPDSColunaDoSantuario::Andar(FVector2D Direcao)
{
    bAvisando = false;
    return PDS::Regras::AndarNoSantuario(Onde, Santuarios.Num(), Melhorias.Num(), static_cast<float>(Direcao.X),
        static_cast<float>(Direcao.Y));
}

UPDSColunaDoSantuario::EConfirmou UPDSColunaDoSantuario::Confirmar()
{
    UPDSInstanciaDoJogo* Jogo = UPDSInstanciaDoJogo::Obter(this);
    if (!Jogo)
    {
        return EConfirmou::Nada;
    }
    bAvisando = false;
    if (Santuarios.IsValidIndex(Onde.Linha))
    {
        const TArray<FName> Opcoes = Jogo->GetHabilidadesDoSantuario(Jogador, Santuarios[Onde.Linha]);
        return Opcoes.IsValidIndex(Onde.Lado) && Jogo->EscolherHabilidade(Jogador, Opcoes[Onde.Lado]) ? EConfirmou::Escolheu
                                                                                                         : EConfirmou::Nada;
    }
    const int32 Qual = Onde.Linha - Santuarios.Num();
    return Melhorias.IsValidIndex(Qual) && Jogo->ComprarMelhoria(Monge(), Melhorias[Qual]) ? EConfirmou::Comprou : EConfirmou::Nada;
}

void UPDSColunaDoSantuario::Avisar()
{
    bAvisando = true;
    Onde = PDS::Regras::ComecarCursor(Santuarios.Num());
}

void UPDSColunaDoSantuario::Atualizar(const APDSDiretorDaFase& Diretor)
{
    const UPDSInstanciaDoJogo* Jogo = UPDSInstanciaDoJogo::Obter(this);
    if (!Jogo)
    {
        return;
    }
    const bool bSeguiu = Diretor.JaSeguiuDoSantuario(Jogador);
    for (int32 I = 0; I < Feitas.Num(); ++I)
    {
        const bool bAqui = !bSeguiu && Onde.Linha == I;
        if (Santuarios.IsValidIndex(I))
        {
            Feitas[I]->MostrarHabilidades(*Jogo, Jogador, Santuarios[I], bAqui ? Onde.Lado : -1);
        }
        else
        {
            Feitas[I]->MostrarMelhoria(*Jogo, Monge(), Melhorias[I - Santuarios.Num()], bAqui);
        }
    }

    FText Explica;
    if (bAvisando)
    {
        Explica = FText::FromString(PDSTextoDaTela(PDS_TX(TEXT("Falta escolher uma habilidade. Aperte de novo para seguir sem ela."))));
    }
    else if (Santuarios.IsValidIndex(Onde.Linha))
    {
        const TArray<FName> Opcoes = Jogo->GetHabilidadesDoSantuario(Jogador, Santuarios[Onde.Linha]);
        Explica = Opcoes.IsValidIndex(Onde.Lado) ? Jogo->GetDescricaoDaHabilidade(Opcoes[Onde.Lado]) : FText::GetEmpty();
    }
    else if (Melhorias.IsValidIndex(Onde.Linha - Santuarios.Num()))
    {
        Explica = Jogo->GetDescricaoDaMelhoria(Melhorias[Onde.Linha - Santuarios.Num()]);
    }
    Descricao->SetText(Explica);
    Descricao->SetColorAndOpacity(FSlateColor(bAvisando ? Dourado : Marfim));

    FString Texto = bSeguiu ? PDSTextoDaTela(PDS_TX(TEXT("PRONTO ({botao} volta)"))) : PDSTextoDaTela(PDS_TX(TEXT("{botao}: seguir")));
    Texto.ReplaceInline(TEXT("{botao}"),
        *Jogo->GetNomeDoBotao(Jogo->GetPerfilDoJogador(Jogador), EPDSBotaoDoJogo::Agarrar, Jogador).ToString());
    Seguir->SetText(FText::FromString(Texto));
    Seguir->SetColorAndOpacity(FSlateColor(bSeguiu ? Dourado : Marfim));
    Linhas->SetRenderOpacity(bSeguiu ? 0.45f : 1.f);
}
