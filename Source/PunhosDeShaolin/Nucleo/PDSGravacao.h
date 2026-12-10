// PUNHOS DE SHAOLIN — gravar o progresso sem travar o jogo, com o aviso de "salvando". Regras puras, sem Unreal
// (ver PDSRegras.h).
//
// Nos consoles, gravar na thread do jogo trava a imagem, e as plataformas pedem um aviso na tela enquanto grava (e
// que o jogador não desligue nessa hora). A ponte grava pelo SaveGameAsync da plataforma; aqui ficam as regras da fila:
// - uma gravação de cada vez; pedido que chega no meio fica pendente, e só o mais novo vale (o texto é o progresso
//   inteiro, então o mais novo já contém os anteriores);
// - gravação que falhou é tentada de novo depois de um respiro (0,5 s, 1 s), até MaximoDeTentativas falhas seguidas
//   (contadas na fila, não por texto); depois disso, o aviso de erro;
// - a gravação na hora (o jogo indo para o fundo ou fechando) fecha a fila: o pendente sai (o texto da hora é mais
//   novo), a em curso termina sem nova tentativa, e só então se grava na hora; a fila reabre depois, se o jogo segue;
// - o aviso fica pelo menos TempoMinimoDoAviso na tela, mesmo que a gravação seja instantânea (senão pisca), e dá
//   lugar ao de erro quando há erro.
#pragma once

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

constexpr double TempoMinimoDoAviso = 1.5;     // s
constexpr double TempoDoAvisoDeErro = 5.0;     // s
constexpr double RespiroDaNovaTentativa = 0.5; // s, vezes o número de falhas seguidas
constexpr int MaximoDeTentativas = 3;

struct FGravacao
{
    bool Gravando = false;
    std::string EmCurso;            // o texto que está sendo gravado (para tentar de novo)
    bool TemPendente = false;
    std::string Pendente;
    double EsperarAte = -1.0e9;     // respiro antes da nova tentativa (o pendente espera até aqui)
    int Falhas = 0;                 // falhas seguidas na fila
    bool Fechada = false;           // a gravação na hora fechou a fila: nada novo começa
    double InicioDoAviso = -1.0e9;  // quando começou a última gravação (s, relógio real)
    double FimDoAviso = -1.0e9;     // quando terminou (ou o futuro, enquanto grava)
    double ErroAte = -1.0e9;        // até quando mostrar "não foi possível salvar"
    int Gravacoes = 0;              // gravações que deram certo (registro)
};

// Pede para gravar o texto. Verdadeiro: a ponte começa a gravar Texto já. Falso: ficou pendente (há uma em curso, a
// fila espera o respiro de uma falha, ou está fechada).
bool PedirGravacao(FGravacao& Estado, const std::string& Texto, double Agora);

// A gravação em curso terminou. Verdadeiro: há outra a começar já, com o texto em Proximo (a pendente). Uma falha
// guarda o texto para depois do respiro (PassarTempoDaGravacao).
bool TerminouGravacao(FGravacao& Estado, bool bDeuCerto, double Agora, std::string& Proximo);

// Chamado de tempos em tempos: verdadeiro quando o respiro acabou e há um texto esperando para começar.
bool PassarTempoDaGravacao(FGravacao& Estado, double Agora, std::string& Proximo);

// A gravação na hora, em dois passos: fechar a fila (o pendente sai; a ponte espera a em curso terminar, se houver)
// e anotar o resultado da gravação síncrona. bReabrir: o jogo segue (foi para o fundo); falso no fechamento.
void FecharFila(FGravacao& Estado);
void GravouNaHora(FGravacao& Estado, double Agora, bool bDeuCerto, bool bReabrir);

bool AvisoDeSalvandoVisivel(const FGravacao& Estado, double Agora);   // falso enquanto o de erro está na tela
bool AvisoDeErroVisivel(const FGravacao& Estado, double Agora);

// ── Ler o salvo ao abrir ──
// O que deu cada arquivo (o principal e a reserva): se existe, se a plataforma o entregou, se parece progresso.
struct FLeituraDoArquivo
{
    bool Existe = false;
    bool Leu = false;
    bool Parece = false;
};

enum class EResultadoDaLeitura
{
    Novo,           // nenhum arquivo: primeira vez
    Lido,           // um deles serve
    Estragado,      // existe e veio, mas não é progresso (cortado): guardar uma cópia e começar do padrão
    Falhou,         // existe e a plataforma não entregou (erro de leitura): não gravar por cima nesta vez
};

EResultadoDaLeitura AvaliarLeitura(const std::vector<FLeituraDoArquivo>& Arquivos);
// Falhou merece outra tentativa (o erro pode ser passageiro); os outros, não.
bool LerDeNovo(EResultadoDaLeitura Resultado);
// Só não grava por cima quando a plataforma não entregou um salvo que existe: o progresso pode estar lá, inteiro.
bool PodeGravarPorCima(EResultadoDaLeitura Resultado);

} // namespace Regras
} // namespace PDS
