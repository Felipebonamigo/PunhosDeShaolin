// PUNHOS DE SHAOLIN — os anúncios na tela (textos que saltam do golpe), os clarões e os tremores dos eventos. Regras
// puras, sem Unreal (ver PDSRegras.h).
//
// Como no protótipo (web/js/motor.js e desenho.js): o golpe com texto mostra o texto quando acerta ("LANÇOU!",
// "VARRIDA"), o especial mostra o nome, o combo mostra "COMBO ×N" a cada 5 acertos, o inimigo tonto pede
// "FINALIZE!", e há "ARREMESSO!", "FINALIZAÇÃO", "INVOCAÇÃO", "CHEFE DERROTADO" e "CAMINHO LIVRE". O clarão cobre a
// tela por um instante: branco no golpe forte e na fase concluída, preto na finalização, vermelho na morte por
// finalização. A opção "clarões" das Opções suaviza (a intensidade vem da instância).
// Os tremores dos eventos estão na escala da ponte (1 = o tremor do golpe forte; o protótipo usava 5 para ele).
#pragma once

#include "PDSAcessibilidade.h"

#include <string>

namespace PDS
{
namespace Regras
{

enum class EAnuncio
{
    Golpe,              // o texto do golpe (coluna Texto de Golpes.csv), em cima do alvo
    Especial,           // o nome do poder, em cima do monge
    Combo,              // "COMBO ×N", em cima do monge
    Arremesso,
    Finalizacao,
    Finalize,           // em cima do inimigo tonto
    Invocacao,
    ChefeDerrotado,
    CaminhoLivre,       // no meio da tela: a última onda caiu
    Estilo,             // "+500 ESTILO", em cima do monge que jogou alguém no cenário
};

// O texto fixo do anúncio ("ARREMESSO!"), em português: a ponte traduz (PDSTextosDaTela.h). Golpe e Especial vêm das
// tabelas; Combo e Estilo usam TextoDoCombo e TextoDoEstilo, que já saem no idioma do jogo.
std::string TextoDoAnuncio(EAnuncio Anuncio);

constexpr int PassoDoMarcoDoCombo = 5;

// O combo passou de um múltiplo de 5 entre Antes e Depois (só subindo).
bool PassouMarcoDoCombo(int Antes, int Depois);
std::string TextoDoCombo(int Contagem);      // "COMBO ×10"
std::string TextoDoEstilo(int Pontos);       // "+1.500 ESTILO", já no idioma do jogo; sem pontos, vazio

enum class EClarao { AcertoForte, Finalizacao, MorteFinalizada, FaseConcluida };

struct FClarao
{
    FCor Cor;
    float Duracao = 0;          // s; a opacidade começa nela e cai até zero (como no protótipo)
};

constexpr float OpacidadeMaximaDoClarao = 0.85f;
constexpr float IntervaloDoAcertoForte = 0.35f;     // s em tempo real entre dois clarões de acerto forte

FClarao DadosDoClarao(EClarao Clarao);
// A opacidade aos Tempo segundos, vezes a intensidade das Opções (1 normal, menos com "clarões suaves").
float OpacidadeDoClarao(const FClarao& Clarao, float Tempo, float Intensidade);

constexpr float TremorDaChegadaDoChefe = 2.f;       // protótipo: 10
constexpr float TremorDaQuedaDoChefe = 1.8f;        // protótipo: 1,5 × 6
constexpr float TremorDoArremessoNoChao = 0.7f;     // protótipo: 0,6 × 6

} // namespace Regras
} // namespace PDS
