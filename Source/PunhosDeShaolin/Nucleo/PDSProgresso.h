// PUNHOS DE SHAOLIN — o que fica guardado e a escolha antes da luta. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Porta de web/js/progresso.js e da tela de seleção de web/js/principal.js. O progresso é texto "chave=valor", uma
// linha por item: legível, fácil de comparar e tolerante. Tudo passa por LerProgresso: um arquivo velho, truncado ou
// editado à mão nunca derruba o jogo; o que faltar vira padrão e o que sobrar é ignorado.
#pragma once

#include "PDSAcessibilidade.h"
#include "PDSBestiario.h"
#include "PDSReliquias.h"
#include "PDSCaminho.h"
#include "PDSConquistas.h"
#include "PDSControles.h"
#include "PDSDesafioDoDia.h"
#include "PDSDesafioDosQuatro.h"
#include "PDSDesafios.h"
#include "PDSDicas.h"
#include "PDSFase.h"
#include "PDSMedalhas.h"
#include "PDSPlacar.h"
#include "PDSRegras.h"
#include "PDSSobrevivencia.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

// ── Progresso ────────────────────────────────────────────────────────────────────────────
constexpr int VersaoDoProgresso = 1;
constexpr int UltimaFase = 4;

enum class ENivelDeDificuldade { Facil, Normal, Dificil };
enum class EQualidade { Alta, Media };

struct FOpcoes
{
    float Musica = 0.7f;        // 0 a 1
    float Efeitos = 0.8f;       // 0 a 1
    bool Tremor = true;         // tremor de câmera (há quem passe mal)
    bool TelaCheia = true;
    EQualidade Qualidade = EQualidade::Alta;
    bool Sangue = true;         // padrão do Felipe: sangue com opção de desligar
    bool Dicas = true;          // as dicas que ensinam jogando (Nucleo/PDSDicas.h)
    // Acessibilidade (Nucleo/PDSAcessibilidade.h).
    float TamanhoDoTexto = 1.f; // escala das legendas, dicas e menus (MenorTexto a MaiorTexto)
    EPaletaDosJogadores Paleta = EPaletaDosJogadores::Padrao;
    // Clarões na tela (finalização, poder, raio); desligado, a tela não pisca e os efeitos ficam suaves.
    bool Claroes = true;
    bool CameraLenta = true;    // câmera lenta da esquiva perfeita e da finalização
    float Vibracao = 1.f;       // 0 a 1
    bool LegendasDeSom = false; // o som de fora da tela vira texto (Nucleo/PDSLegendasDeSom.h)
};

struct FEstatisticas
{
    long long Inimigos = 0;
    long long Finalizacoes = 0;
    long long MaiorCombo = 0;
    long long Itens = 0;
    long long Mortes = 0;
    long long TempoJogado = 0;  // s
    long long FasesConcluidas = 0;
    long long Vitorias = 0;
    long long Partidas = 0;
};

struct FProgresso
{
    int Versao = VersaoDoProgresso;
    int FaseAlcancada = 1;      // 1 a UltimaFase: a mais longe de sempre (libera "Escolher fase")
    long long Recorde = 0;
    ENivelDeDificuldade Dificuldade = ENivelDeDificuldade::Normal;
    bool CaminhoDoMestre = false;   // a volta atual é o Caminho do Mestre (Nucleo/PDSCaminhoDoMestre.h)
    int FaseDaVolta = 1;            // aonde a volta atual (o novo jogo, com Mestre ou não) chegou: o "Continuar" começa
                                    // aqui, não na FaseAlcancada; 0: a volta acabou (venceu a última fase)
    FOpcoes Opcoes;
    FEstatisticas Estatisticas;
    FCaminho Caminho;           // finalizados, poupados, experiência e melhorias (Nucleo/PDSCaminho.h)
    FConquistas Conquistas;     // contadores e conquistas ganhas (Nucleo/PDSConquistas.h); o novo jogo não zera
    FDicasVistas DicasVistas;   // quantas vezes cada dica já apareceu (Nucleo/PDSDicas.h); o novo jogo não zera
    FRecordeDoDia DesafioDoDia; // o recorde do desafio do dia e quantos dias jogou (Nucleo/PDSDesafioDoDia.h)
    FPlacar Placar;             // os dez melhores da história e da Sobrevivência (Nucleo/PDSPlacar.h); o novo jogo não zera
    FTeclas Teclas;             // os botões trocados de cada perfil (Nucleo/PDSControles.h); o novo jogo não zera
    FDesafiosFeitos Desafios;   // desafios de combo feitos na sala de treino (Nucleo/PDSDesafios.h); o novo jogo não zera
    FRecordesDasFases RecordesDasFases;  // melhor tempo, pontos e medalha de cada fase (Nucleo/PDSMedalhas.h)
    FRecordeDosQuatro Quatro;   // o Desafio dos Quatro (Nucleo/PDSDesafioDosQuatro.h); o novo jogo não zera
    FBestiario Bestiario;       // quantos de cada tipo de inimigo o grupo derrotou (Nucleo/PDSBestiario.h); o novo jogo não zera
    FRecordeDaSobrevivencia Sobrevivencia;  // melhor onda e pontos (Nucleo/PDSSobrevivencia.h); o novo jogo não zera
    FReliquiasAchadas Reliquias;    // as relíquias escondidas já achadas (Nucleo/PDSReliquias.h); o novo jogo não zera
};

// As medidas que o progresso já guarda, com os nomes que a tabela de conquistas usa.
FMedidasFixas MedidasDoProgresso(const FProgresso& Progresso);
// Confere as conquistas com as medidas do progresso; devolve as novas (já marcadas).
std::vector<std::string> ConferirConquistasDoProgresso(const std::vector<FConquista>& Todas, FProgresso& Progresso);

// Aceita QUALQUER texto e devolve um progresso válido (é também a migração de versões velhas).
FProgresso LerProgresso(const std::string& Texto);
std::string EscreverProgresso(const FProgresso& Progresso);
// O texto termina com a linha "fim=1": sem ela, a gravação foi cortada no meio (o jogo caiu) e a reserva vale mais.
bool ProgressoInteiro(const std::string& Texto);

// Passou de fase: a próxima fica liberada para "Continuar" e "Escolher fase" (nunca volta para trás).
void RegistrarFaseAlcancada(FProgresso& Progresso, int Fase);
// Venceu a última fase: a volta acabou, e o "Continuar" some até o próximo novo jogo (senão ele reabriria a Torre e
// cada volta nela daria experiência de novo).
void TerminarVolta(FProgresso& Progresso);
// Onde o "Continuar" do menu abre: aonde a volta atual chegou (depois de um novo jogo, a fase 1, mesmo que outra volta
// tenha ido mais longe); 0 quando não há volta para continuar.
int FaseParaContinuar(const FProgresso& Progresso);
// Devolve verdadeiro se é recorde novo.
bool RegistrarRecorde(FProgresso& Progresso, long long Pontos);
// Novo jogo: a história recomeça, e com ela o caminho (os finais, a experiência e as melhorias). O resto fica.
void ComecarHistoria(FProgresso& Progresso);
// Apagar guarda as opções: quem apaga quer recomeçar o jogo, não reconfigurar o som.
void ApagarProgresso(FProgresso& Progresso);

FDificuldade DificuldadeDoNivel(ENivelDeDificuldade Nivel);

// ── Menu ─────────────────────────────────────────────────────────────────────────────────
// Os novos vão depois de Sair, para os valores antigos não mudarem (a ponte espelha a ordem).
enum class EItemDoMenu
{
    NovoJogo, Continuar, Opcoes, Sair,
    EscolherFase, Sobrevivencia, DesafioDoDia, DesafioDosQuatro, Conquistas, Bestiario, Estatisticas, Creditos,
    SalaDeTreino, Placar, Trajes,
};
constexpr int NumeroDeItensDoMenu = 15;

// O menu principal na ordem da tela: Continuar e Novo jogo, os modos, as coleções, Opções, Créditos e Sair.
// "Continuar" e "Escolher fase" só depois de passar da fase 1; o Desafio dos Quatro só depois de vencer a história.
// A Sala de Treino, a Sobrevivência e o Desafio do dia ficam sempre (são arenas avulsas, boas para entrar e jogar).
// Nos consoles não há "Sair": quem fecha o jogo é o sistema (regra das plataformas).
enum class EPlataforma { PC, Console };
std::vector<EItemDoMenu> ItensDoMenu(const FProgresso& Progresso, EPlataforma Plataforma = EPlataforma::PC);

// O texto do item ("Novo jogo", "Desafio dos Quatro"...), em português: a ponte traduz (PDSTextosDaTela.h).
std::string NomeDoItemDoMenu(EItemDoMenu Item);

// ── Escolha dos monges ───────────────────────────────────────────────────────────────────
// Até 4 jogadores na mesma tela. O jogador 1 está sempre dentro; os outros entram com o próprio botão (já num
// monge diferente do anterior), escolhem e confirmam. Vários podem ser o mesmo monge. Começa quando todos os que
// entraram confirmaram. Jogadores contam de 1 a 4.

struct FEscolha
{
    std::vector<std::string> Monges = { "long", "shen" };
    int Monge[MaximoDeJogadores] = { 0, 1, 0, 1 };
    bool Entrou[MaximoDeJogadores] = { true, false, false, false };
    bool Confirmou[MaximoDeJogadores] = { false, false, false, false };
    bool Aprendiz[MaximoDeJogadores] = { false, false, false, false };  // modo Aprendiz (Nucleo/PDSAcessibilidade.h)
    int Traje[MaximoDeJogadores] = { 0, 0, 0, 0 };     // na lista de trajes do monge (Nucleo/PDSTrajes.h); 0 é o padrão
};

void MudarMonge(FEscolha& Escolha, int Jogador, int Passo);     // Passo +1 ou -1, dá a volta
void ConfirmarMonge(FEscolha& Escolha, int Jogador);
// Entra no monge seguinte ao do jogador de número menor mais próximo que já está dentro (com 2 monges e todos entrando
// em ordem: Long, Shen, Long, Shen).
void EntrarJogador(FEscolha& Escolha, int Jogador);
// Voltar de um jogador: desfaz a confirmação dele, senão ele sai. Falso só para o jogador 1 sem nada a desfazer
// (a tela volta ao menu).
bool VoltarNaEscolha(FEscolha& Escolha, int Jogador);
// Liga ou desliga o modo Aprendiz de quem entrou e ainda não confirmou.
void AlternarAprendiz(FEscolha& Escolha, int Jogador);
bool EhAprendiz(const FEscolha& Escolha, int Jogador);
// Na luta (pela pausa): liga ou desliga o Aprendiz de quem entrou, mesmo já confirmado. Devolve como ficou.
bool AlternarAprendizNaLuta(FEscolha& Escolha, int Jogador);

// A oferta do Modo Aprendiz: quem cai 3 vezes na mesma fase sem ele ganha, uma vez por fase, a dica de que a pausa
// o liga. Jogador de 0 a 3.
constexpr int QuedasParaOferecerAprendiz = 3;
struct FOfertaDoAprendiz
{
    int Quedas[MaximoDeJogadores] = { 0, 0, 0, 0 };
    bool Oferecida[MaximoDeJogadores] = { false, false, false, false };
};
// Verdadeiro na queda em que a oferta deve aparecer.
bool ContarQuedaParaAjuda(FOfertaDoAprendiz& Oferta, int Jogador, bool JaEhAprendiz);
bool EscolhaPronta(const FEscolha& Escolha);
int JogadoresNaEscolha(const FEscolha& Escolha);
// Id do monge do jogador; vazio se ele não entrou.
std::string MongeDoJogador(const FEscolha& Escolha, int Jogador);

// ── Controles ────────────────────────────────────────────────────────────────────────────
// Quem joga com o quê. No PC, com algum controle conectado, o teclado é todo do jogador 1. Sem nenhum, o teclado se divide
// como no protótipo: jogador 1 nas setas, jogador 2 no WASD (e o J do WASD o faz entrar). Os controles vão em ordem.
enum class ETeclado { Nenhum, Inteiro, Setas, Wasd };

// Como o PC reparte o teclado e os controles numa partida.
enum class EArranjoDosControles
{
    Dividido,           // sem controle: o 1 nas setas, o 2 no WASD; ninguém mais
    ControleNoUm,       // o 1 com o teclado e o controle 0; o jogador N com o controle N-1
    TecladoSozinho,     // o 1 só no teclado; o jogador N com o controle N-2 (quem pegou o controle do 1 é o 2)
};

struct FControleDoJogador
{
    ETeclado Teclado = ETeclado::Nenhum;
    int Controle = -1;          // índice do controle conectado, -1 = nenhum
    bool Pode = false;          // tem com o que jogar
};

struct FDistribuicao
{
    std::vector<FControleDoJogador> Jogadores;
    // O controle 0 vai para o jogador 2 (o teclado fica sozinho com o 1).
    bool ControlesDepoisDoTeclado = false;
};

FDistribuicao DistribuirControles(int Controles, int Jogadores, EArranjoDosControles Arranjo);
// O arranjo com Dentro jogadores já na partida. Com o 1 sozinho, sai dos controles conectados: nenhum, dividido; algum,
// o controle 0 com o 1. Quem chega com o controle 0 enquanto o 1 joga no teclado (NovatoNoControleZero) entra como 2,
// e o teclado fica sozinho com o 1. Com dois ou mais dentro, fica o de Antes: uma fase nova ou um controle que liga ou
// cai não troca ninguém de aparelho no meio da partida.
EArranjoDosControles ArranjoDosControles(int Controles, int Dentro, EArranjoDosControles Antes, bool NovatoNoControleZero);
// Nos consoles não há teclado, e cada controle está ligado a um usuário da plataforma, que entra e sai: o jogador i
// joga com o controle do usuário dele, se houver (ComControle[i]); os ids não precisam ser seguidos.
FDistribuicao DistribuirControlesNoConsole(const std::vector<bool>& ComControle, int Jogadores);
// Quantos jogadores cabem com estes controles (de 1 a 4).
int JogadoresPossiveis(int Controles);

// ── De uma fase para a outra ─────────────────────────────────────────────────────────────
// Quem passou de fase leva vidas, chi, pontos e pelo menos metade da vida.
// Cada jogador (1 a 4) leva o que é dele.
struct FJogadorSalvo
{
    int Vidas = VidasIniciais;
    int Chi = 0;
    float Vida = 0;
    long long Pontos = 0;
};

float VidaAoEntrarNaFase(const FJogadorSalvo& Salvo, float VidaMax);

} // namespace Regras
} // namespace PDS
