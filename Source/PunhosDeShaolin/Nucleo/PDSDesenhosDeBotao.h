// PUNHOS DE SHAOLIN — o desenho de cada botão nas dicas, na tela de carregamento e nas opções, por aparelho:
// teclado, controle do Xbox, do PlayStation ou da Nintendo. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Os textos trazem marcas ({soco}, {poder}, {mover}...). Cada marca vira a tecla que vale para o jogador (a dele ou a
// do padrão, ver PDSControles.h) e a tecla vira um desenho. Os desenhos dos controles seguem a POSIÇÃO do botão (o de
// baixo, o da direita...), que é como a Unreal nomeia as teclas do controle: a mesma linha da tabela de desenhos,
// com o prefixo da família, mostra o A do Xbox, a cruz do PlayStation ou o B da Nintendo. No console a família é a
// do console, sempre (exigência das plataformas: nunca mostrar botão de outro aparelho); no PC, a do último aparelho
// que o jogador usou.
//
// A saída é texto rico da Unreal: <img id="Xbox_Baixo"/> (o decorador de imagem lê a linha da tabela de desenhos) ou,
// no teclado, <tecla>Z</> (um estilo de texto em forma de tecla); o resto do texto vai com &, <, > e " escapados.
// Nada aqui tem nome nem desenho de outro jogo.
#pragma once

#include "PDSControles.h"
#include "PDSProgresso.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

enum class EFamiliaDeBotoes { Teclado, Xbox, PlayStation, Nintendo };
constexpr int NumeroDeFamilias = 4;

const char* NomeDaFamilia(EFamiliaDeBotoes Familia);    // "teclado", "xbox", "playstation", "nintendo"
bool LerFamilia(const std::string& Nome, EFamiliaDeBotoes& Saida);

// A família que o console impõe, pelo nome da plataforma que a Unreal dá (UGameplayStatics::GetPlatformName):
// falso no PC (Windows, Linux, Mac), onde vale o aparelho.
bool FamiliaDaPlataforma(const std::string& NomeDaPlataforma, EFamiliaDeBotoes& Saida);

// No PC, a família do aparelho pelo nome que a Unreal dá a ele (o HardwareDeviceIdentifier do último aparelho usado):
// sem palpite melhor, controle é Xbox (o padrão do Windows) e o resto é teclado.
EFamiliaDeBotoes FamiliaDoAparelho(const std::string& NomeDoAparelho, bool bEhControle);

// A família que vale: a do console, se houver; senão a do aparelho.
EFamiliaDeBotoes FamiliaQueVale(const std::string& NomeDaPlataforma, const std::string& NomeDoAparelho, bool bEhControle);

// No PC, a família de um jogador pelo que a distribuição dos controles deu a ele (PDSProgresso.h) e pelo último
// aparelho usado no usuário da plataforma do controle dele (no PC, o teclado e o controle 0 dividem o usuário 0):
// - só teclado: teclado;
// - só controle: o aparelho, se o último usado foi um controle; senão o que já valia, ou Xbox se valia o teclado
//   (o teclado do usuário 0 não é dele);
// - teclado e controle (um jogador só): o último aparelho usado;
// - sem nada usado ainda: o que já valia (Antes), ou Xbox para quem só tem controle.
EFamiliaDeBotoes FamiliaDoJogador(const FControleDoJogador& Quem, bool bUsouAlgo, const std::string& NomeDoAparelho,
    bool bAparelhoEhControle, EFamiliaDeBotoes Antes);

// A posição de uma tecla do controle ("Baixo", "OmbroDireito", "AnalogicoEsquerdo"...); vazio se não for do controle
// ou não tiver desenho (os eixos soltos, como Gamepad_LeftX, entram pelo analógico inteiro).
std::string PosicaoDaTecla(const std::string& Tecla);
// Todas as posições com desenho: a tabela de desenhos tem uma linha <Família>_<Posição> para cada uma.
const std::vector<std::string>& PosicoesComDesenho();
// O nome da linha da tabela de desenhos ("Xbox_Baixo"); vazio no teclado ou sem posição.
std::string LinhaDoDesenho(EFamiliaDeBotoes Familia, const std::string& Tecla);
// O nome do botão em texto, para leitor de tela e para quando falta o desenho ("A", "Cruz", "B", "Z", "Espaço"), já no
// idioma do jogo (PDSTextosDaTela.h).
std::string NomeEscritoDaTecla(EFamiliaDeBotoes Familia, const std::string& Tecla);

// As teclas que não trocam (andar, golpe direcional, provocar): a ponte as lê dos mapas de controle de cada perfil.
// Andar no teclado são várias (W, A, S, D); no controle, o analógico.
struct FTeclasFixasDoPerfil
{
    std::vector<std::string> Mover;
    std::vector<std::string> Direcional;
    std::vector<std::string> Provocar;
    // As outras teclas do mapa que não são dos 7 botões nem só da pausa e da foto (o mudo, o Start de entrar...).
    std::vector<std::string> Ocupadas;
};

struct FTeclasFixas
{
    FTeclasFixasDoPerfil Perfis[NumeroDePerfis];
    // Confirmar e voltar dos menus ({confirmar}, {voltar}): no controle, o botão de baixo e o da direita, trocados
    // onde a plataforma confirma com o da direita (ver ConfirmarFicaADireita); no teclado, Enter e Backspace (o Esc é a pausa).
    bool ConfirmarADireita = false;
};

// Antes de trocar um botão: a tecla nova é fixa? NaoServe se é fixa do próprio perfil (andar, direcional, provocar ou
// ocupada: o soco no T também provocaria); DoOutroLado se é fixa do outro lado do teclado dividido (setas x WASD);
// Trocou se está livre (então a troca segue em TrocarTecla).
EResultadoDaTroca ConferirTeclaFixa(const FTeclasFixas& Fixas, EPerfilDeTeclas Perfil, const std::string& Tecla);

// ── A tela de opções (trocar os botões) ──
// A família de uma coluna das opções: as colunas do teclado (teclado inteiro, setas, WASD) são do teclado; a do
// controle é a do aparelho do jogador, ou Xbox se ele está no teclado (no console, sempre a do console). Para a
// coluna do controle, passar em DoJogador o que FamiliaDoControleNasOpcoes dá.
EFamiliaDeBotoes FamiliaDoPerfil(EPerfilDeTeclas Perfil, EFamiliaDeBotoes DoJogador);

// A família da coluna do controle para quem abriu as opções: a dele, se está num controle; senão o último controle
// que ele usou (quem navega as opções de mouse continua vendo o DualSense que tem na mão); senão o controle de outro
// jogador (o perfil do controle é de todos os controles); senão Xbox.
EFamiliaDeBotoes FamiliaDoControleNasOpcoes(EFamiliaDeBotoes DoJogador, EFamiliaDeBotoes UltimoControleDele,
    const std::vector<EFamiliaDeBotoes>& DosOutros);
// Uma tecla em texto rico, como nas marcas: <img id="Xbox_Baixo"/> ou <tecla>Z</>; vazio se não há tecla.
std::string DesenhoDaTecla(EFamiliaDeBotoes Familia, const std::string& Tecla);
// O desenho da tecla que vale para o botão do jogo no perfil (a trocada ou a do padrão), na família da coluna.
std::string DesenhoDoBotao(EFamiliaDeBotoes DoJogador, EPerfilDeTeclas Perfil, EBotaoDoJogo Botao, const FTeclas& Teclas,
    const FTeclas& Padroes);
// O mesmo em texto ("Cruz", "Shift"), para o leitor de tela; vazio se não há tecla.
std::string NomeDoBotaoNoAparelho(EFamiliaDeBotoes DoJogador, EPerfilDeTeclas Perfil, EBotaoDoJogo Botao, const FTeclas& Teclas,
    const FTeclas& Padroes);

// As marcas que os textos podem usar.
const std::vector<std::string>& MarcasConhecidas();
// Marcas desconhecidas ou chaves sem par num texto (para conferir as tabelas): vazio se está tudo certo.
std::vector<std::string> ConferirMarcas(const std::string& Texto);

// O texto com cada marca trocada pelo desenho do perfil e da família. Marca sem tecla (padrão ainda não anotado)
// vira o nome da ação entre colchetes ("[soco]"), para nunca sobrar chave na tela.
std::string TrocarMarcas(const std::string& Texto, EFamiliaDeBotoes Familia, EPerfilDeTeclas Perfil, const FTeclas& Teclas,
    const FTeclas& Padroes, const FTeclasFixas& Fixas);

// O mesmo texto sem desenho, só com os nomes escritos (leitor de tela, legenda, registro).
std::string TrocarMarcasPorNomes(const std::string& Texto, EFamiliaDeBotoes Familia, EPerfilDeTeclas Perfil, const FTeclas& Teclas,
    const FTeclas& Padroes, const FTeclasFixas& Fixas);

} // namespace Regras
} // namespace PDS
