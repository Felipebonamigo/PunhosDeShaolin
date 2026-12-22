// PUNHOS DE SHAOLIN — leitura das tabelas no idioma do jogo (ver PDSTabelas.h).
#include "PDSTabelas.h"

#include "HAL/PlatformMisc.h"
#include "Misc/CommandLine.h"
#include "Misc/FileHelper.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "PDSTextosDaTela.h"
#include "PDSTraducao.h"
#include "PunhosDeShaolin.h"

#include <map>
#include <set>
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
    // O idioma do sistema operacional, não o "idioma atual" da Unreal: sem os arquivos de localização da Unreal em
    // português, ela cai para o inglês (visto no PC-03: Windows em português, "sistema: en").
    const FString Cultura = FPlatformMisc::GetDefaultLanguage();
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
// Data/en/Textos.csv, lida na primeira consulta. std::map e std::set (nunca TArray/TMap com std::string dentro).
struct FTextosDaTelaLidos
{
    bool bLidos = false;
    std::map<std::string, std::string> Traducoes;
    std::set<std::string> JaAvisados;
};

FTextosDaTelaLidos& TextosDaTelaLidos()
{
    static FTextosDaTelaLidos Lidos;
    if (Lidos.bLidos)
    {
        return Lidos;
    }
    Lidos.bLidos = true;
    const PDS::Regras::EIdioma Idioma = IdiomaEscolhidoDasTabelas();
    if (Idioma == PDS::Regras::EIdioma::Portugues)
    {
        return Lidos;
    }
    const FString Caminho = FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"),
                                            UTF8_TO_TCHAR(PDS::Regras::PastaDoIdioma(Idioma)), TEXT("Textos.csv"));
    FString TextoDoArquivo;
    if (!FFileHelper::LoadFileToString(TextoDoArquivo, *Caminho))
    {
        UE_LOG(LogPunhos, Error, TEXT("%s não abriu: os textos de tela ficam em português."), *Caminho);
        return Lidos;
    }
    std::vector<std::string> ErrosDosTextos;
    const PDS::Regras::FTraducao Traducao =
        PDS::Regras::LerTraducao(std::string(TCHAR_TO_UTF8(*TextoDoArquivo)), ErrosDosTextos);
    for (const std::string& Erro : ErrosDosTextos)
    {
        UE_LOG(LogPunhos, Error, TEXT("%s: %s"), *Caminho, UTF8_TO_TCHAR(Erro.c_str()));
    }
    const auto DaTela = Traducao.PorColuna.find("Tela");
    if (DaTela != Traducao.PorColuna.end())
    {
        Lidos.Traducoes = DaTela->second;
    }
    return Lidos;
}

// O tradutor que o núcleo chama (PDS::Regras::FTradutorDaTela) e que PDSTextoDaTela usa.
std::string TraduzirTextoDaTelaUtf8(const std::string& Portugues, bool bAvisarSeFaltar)
{
    if (Portugues.empty() || IdiomaEscolhidoDasTabelas() == PDS::Regras::EIdioma::Portugues)
    {
        return Portugues;
    }
    FTextosDaTelaLidos& Lidos = TextosDaTelaLidos();
    const auto Achou = Lidos.Traducoes.find(Portugues);
    if (Achou != Lidos.Traducoes.end())
    {
        return Achou->second;
    }
    if (bAvisarSeFaltar && Lidos.JaAvisados.insert(Portugues).second)
    {
        UE_LOG(LogPunhos, Warning, TEXT("Textos.csv: sem tradução em Tela: %s"), UTF8_TO_TCHAR(Portugues.c_str()));
    }
    return Portugues;
}
} // namespace

void PDSPrepararTextosDaTela()
{
    // No português o núcleo fica sem tradutor (devolve o próprio texto, como nos testes).
    const bool bIngles = IdiomaEscolhidoDasTabelas() != PDS::Regras::EIdioma::Portugues;
    PDS::Regras::DefinirTradutorDaTela(bIngles ? &TraduzirTextoDaTelaUtf8 : nullptr);
}

FString PDSTextoDaTela(const std::string& PortuguesUtf8)
{
    return FString(UTF8_TO_TCHAR(TraduzirTextoDaTelaUtf8(PortuguesUtf8, true).c_str()));
}

FString PDSTextoDaTela(const char* PortuguesUtf8)
{
    return PDSTextoDaTela(std::string(PortuguesUtf8 ? PortuguesUtf8 : ""));
}

FString PDSTextoDaTela(const FString& Portugues)
{
    return PDSTextoDaTela(std::string(TCHAR_TO_UTF8(*Portugues)));
}

FString PDSIdiomaDosTextos()
{
    return IdiomaEscolhidoDasTabelas() == PDS::Regras::EIdioma::Ingles ? TEXT("en") : TEXT("pt");
}

bool PDSCarregarTabela(FString& Texto, const FString& Caminho)
{
    PDSPrepararTextosDaTela();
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
