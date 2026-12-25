// PUNHOS DE SHAOLIN — o perfil de desempenho por plataforma. Regras puras, sem Unreal (ver PDSRegras.h).
//
// A jogabilidade é a mesma em todo lugar (os números do combate não mudam). O que muda é o quanto de efeito fica
// na tela: partes e manchas de sangue e mortos no chão, por quanto tempo, quantos jatos, e uma escala para as
// partículas (o Niagara lê "EscalaDeEfeitos"). O PC, o PlayStation 5 e o Xbox Series X|S usam o perfil completo;
// o Switch 2, o portátil (decisão do Felipe, 09/12/2026: ele entra com perfil próprio). A luz (Lumen ou não) e a
// resolução são da configuração de aparelho de cada plataforma, não daqui.
#pragma once

#include "PDSCorpo.h"
#include "PDSProgresso.h"
#include "PDSSangue.h"

#include <string>

namespace PDS
{
namespace Regras
{

enum class EPerfilDeDesempenho { Completo, Portatil };

// Os valores padrão são os do perfil completo, as constantes do sangue (PDSSangue.h), com o nome do namespace porque
// os campos têm o mesmo nome.
struct FLimitesDeEfeitos
{
    int PartesNoChao = PDS::Regras::PartesNoChaoNoMaximo;
    int Manchas = PDS::Regras::ManchasNoMaximo;
    float TempoDasPartes = PDS::Regras::TempoDasPartes;     // s até a parte sumir
    float TempoDasManchas = PDS::Regras::TempoDasManchas;   // s até a mancha sumir
    int Jatos = PDS::Regras::JatosNoMaximo;                 // jatos de sangue por acerto, no máximo
    float EscalaDeEfeitos = 1.f;        // multiplica a quantidade de partículas
    int MortosNoChao = PDS::Regras::MortosNoChaoNoMaximo;  // mortos na tela (PDSCorpo.h)
    int SombrasDaEsquiva = 4;           // quantas vezes o corpo fica para trás em cada passo de esquiva
};

const char* NomeDoPerfilDeDesempenho(EPerfilDeDesempenho Perfil);   // "completo", "portatil"
bool LerPerfilDeDesempenho(const std::string& Nome, EPerfilDeDesempenho& Saida);

// O perfil da plataforma, pelo nome que a Unreal dá (UGameplayStatics::GetPlatformName): portátil no Switch 2;
// completo no resto.
EPerfilDeDesempenho PerfilDaPlataforma(const std::string& NomeDaPlataforma);

FLimitesDeEfeitos LimitesDoPerfil(EPerfilDeDesempenho Perfil);

// As opções de quem joga pela primeira vez. No portátil (tela pequena, vista de perto ou na mão) o texto começa
// maior; o resto é igual. Depois disso a escolha é do jogador e fica no salvo.
constexpr float TextoDoPortatil = 1.3f;
FOpcoes OpcoesPadraoDoPerfil(EPerfilDeDesempenho Perfil);

// O progresso ao abrir o jogo: sem salvo (texto vazio ou só espaços), o padrão com as opções do perfil; com salvo,
// o que ele diz (LerProgresso), mesmo se for de outra plataforma.
FProgresso ProgressoAoAbrir(const std::string& TextoSalvo, EPerfilDeDesempenho Perfil);

} // namespace Regras
} // namespace PDS
