// PUNHOS DE SHAOLIN — os textos de tela que nascem no código (ver PDSTextosDaTela.h).
#include "PDSTextosDaTela.h"

namespace PDS
{
namespace Regras
{

namespace
{
FTradutorDaTela TradutorDaTelaInstalado = nullptr;
} // namespace

void DefinirTradutorDaTela(FTradutorDaTela Tradutor)
{
    TradutorDaTelaInstalado = Tradutor;
}

std::string TextoDaTela(const std::string& Portugues, bool bAvisarSeFaltar)
{
    if (!TradutorDaTelaInstalado || Portugues.empty()) return Portugues;
    return TradutorDaTelaInstalado(Portugues, bAvisarSeFaltar);
}

std::string TrocarMarca(const std::string& Modelo, const std::string& Marca, const std::string& Valor)
{
    if (Marca.empty()) return Modelo;
    std::string Saida;
    size_t i = 0;
    while (true)
    {
        const size_t Achou = Modelo.find(Marca, i);
        if (Achou == std::string::npos)
        {
            Saida += Modelo.substr(i);
            break;
        }
        Saida += Modelo.substr(i, Achou - i);
        Saida += Valor;
        i = Achou + Marca.size();
    }
    return Saida;
}

std::string TrocarNumero(const std::string& Modelo, long long Numero)
{
    return TrocarMarca(Modelo, "{n}", std::to_string(Numero));
}

} // namespace Regras
} // namespace PDS
