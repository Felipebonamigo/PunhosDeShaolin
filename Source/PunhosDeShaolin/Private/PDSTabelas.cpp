// PUNHOS DE SHAOLIN — leitura das tabelas no idioma do jogo (ver PDSTabelas.h).
#include "PDSTabelas.h"

#include "Internationalization/Culture.h"
#include "Internationalization/Internationalization.h"
#include "Misc/CommandLine.h"
#include "Misc/FileHelper.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "PDSTraducao.h"
#include "PunhosDeShaolin.h"

#include <string>
#include <vector>

namespace
{
PDS::Regras::EIdioma IdiomaEscolhidoDasTabelas()
{
    static bool bEscolhido = false;
    static PDS::Regras::EIdioma Escolhido = PDS::Regras::EIdioma::Portugues;
    if (bEscolhido)
    {
        return Escolhido;
    }
    bEscolhido = true;
    const FString Cultura = FInternationalization::Get().GetCurrentLanguage()->GetName();
    Escolhido = PDS::Regras::IdiomaDaCultura(std::string(TCHAR_TO_UTF8(*Cultura)));
    FString Pedido;
    if (FParse::Value(FCommandLine::Get(), TEXT("Idioma="), Pedido))
    {
        PDS::Regras::EIdioma Lido = Escolhido;
        if (PDS::Regras::LerIdioma(std::string(TCHAR_TO_UTF8(*Pedido)), Lido))
        {
            Escolhido = Lido;
        }
        else
        {
            UE_LOG(LogPunhos, Warning, TEXT("-Idioma=%s: use pt ou en. Fica o idioma do sistema."), *Pedido);
        }
    }
    UE_LOG(LogPunhos, Log, TEXT("Idioma dos textos: %s (sistema: %s)."),
           Escolhido == PDS::Regras::EIdioma::Ingles ? TEXT("en") : TEXT("pt"), *Cultura);
    return Escolhido;
}
} // namespace

FString PDSIdiomaDosTextos()
{
    return IdiomaEscolhidoDasTabelas() == PDS::Regras::EIdioma::Ingles ? TEXT("en") : TEXT("pt");
}

bool PDSCarregarTabela(FString& Texto, const FString& Caminho)
{
    if (!FFileHelper::LoadFileToString(Texto, *Caminho))
    {
        return false;
    }
    const PDS::Regras::EIdioma Idioma = IdiomaEscolhidoDasTabelas();
    if (Idioma == PDS::Regras::EIdioma::Portugues)
    {
        return true;
    }
    const FString NomeDaTabela = FPaths::GetCleanFilename(Caminho);
    const FString CaminhoDaTraducao = FPaths::Combine(FPaths::GetPath(Caminho),
                                                      UTF8_TO_TCHAR(PDS::Regras::PastaDoIdioma(Idioma)), NomeDaTabela);
    FString TextoDaTraducao;
    if (!FFileHelper::LoadFileToString(TextoDaTraducao, *CaminhoDaTraducao))
    {
        return true; // tabela sem texto (só números) não tem arquivo de tradução
    }
    std::vector<std::string> ErrosDaTraducao;
    const PDS::Regras::FTraducao Traducao =
        PDS::Regras::LerTraducao(std::string(TCHAR_TO_UTF8(*TextoDaTraducao)), ErrosDaTraducao);
    for (const std::string& Erro : ErrosDaTraducao)
    {
        UE_LOG(LogPunhos, Error, TEXT("%s: %s"), *CaminhoDaTraducao, UTF8_TO_TCHAR(Erro.c_str()));
    }
    std::vector<std::string> FaltasDaTraducao;
    const std::string Mesclada =
        PDS::Regras::MesclarTraducao(std::string(TCHAR_TO_UTF8(*Texto)), Traducao, FaltasDaTraducao);
    for (const std::string& Falta : FaltasDaTraducao)
    {
        UE_LOG(LogPunhos, Warning, TEXT("%s: sem tradução em %s"), *NomeDaTabela, UTF8_TO_TCHAR(Falta.c_str()));
    }
    Texto = UTF8_TO_TCHAR(Mesclada.c_str());
    return true;
}
