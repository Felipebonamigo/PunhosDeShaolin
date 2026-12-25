// PUNHOS DE SHAOLIN — o perfil de desempenho por plataforma (ver PDSDesempenho.h).
#include "PDSDesempenho.h"

#include "PDSAcessibilidade.h"
#include "PDSSangue.h"

#include <cctype>

namespace PDS
{
namespace Regras
{

const char* NomeDoPerfilDeDesempenho(EPerfilDeDesempenho Perfil)
{
    return Perfil == EPerfilDeDesempenho::Portatil ? "portatil" : "completo";
}

bool LerPerfilDeDesempenho(const std::string& Nome, EPerfilDeDesempenho& Saida)
{
    if (Nome == "completo") { Saida = EPerfilDeDesempenho::Completo; return true; }
    if (Nome == "portatil") { Saida = EPerfilDeDesempenho::Portatil; return true; }
    return false;
}

EPerfilDeDesempenho PerfilDaPlataforma(const std::string& NomeDaPlataforma)
{
    std::string Nome = NomeDaPlataforma;
    for (char& C : Nome) C = static_cast<char>(std::tolower(static_cast<unsigned char>(C)));
    return Nome.find("switch") != std::string::npos ? EPerfilDeDesempenho::Portatil : EPerfilDeDesempenho::Completo;
}

FLimitesDeEfeitos LimitesDoPerfil(EPerfilDeDesempenho Perfil)
{
    FLimitesDeEfeitos L;
    L.PartesNoChao = PartesNoChaoNoMaximo;
    L.Manchas = ManchasNoMaximo;
    L.TempoDasPartes = TempoDasPartes;
    L.TempoDasManchas = TempoDasManchas;
    L.Jatos = JatosNoMaximo;
    L.EscalaDeEfeitos = 1.f;
    L.MortosNoChao = MortosNoChaoNoMaximo;
    if (Perfil == EPerfilDeDesempenho::Portatil)
    {
        // Metade do que fica no chão e por menos tempo; o sangue continua forte no golpe (a violência é a mesma).
        L.PartesNoChao = 12;
        L.Manchas = 30;
        L.TempoDasPartes = 20.f;
        L.TempoDasManchas = 45.f;
        L.Jatos = 4;
        L.EscalaDeEfeitos = 0.5f;
        L.MortosNoChao = 4;
        L.SombrasDaEsquiva = 2;
    }
    return L;
}

FOpcoes OpcoesPadraoDoPerfil(EPerfilDeDesempenho Perfil)
{
    FOpcoes Opcoes;
    if (Perfil == EPerfilDeDesempenho::Portatil)
    {
        Opcoes.TamanhoDoTexto = LimitarTamanhoDoTexto(TextoDoPortatil);
    }
    return Opcoes;
}

FProgresso ProgressoAoAbrir(const std::string& TextoSalvo, EPerfilDeDesempenho Perfil)
{
    bool bVazio = true;
    for (const char C : TextoSalvo)
    {
        bVazio = bVazio && std::isspace(static_cast<unsigned char>(C));
    }
    if (!bVazio) return LerProgresso(TextoSalvo);
    FProgresso Novo = LerProgresso("");
    Novo.Opcoes = OpcoesPadraoDoPerfil(Perfil);
    return Novo;
}

} // namespace Regras
} // namespace PDS
