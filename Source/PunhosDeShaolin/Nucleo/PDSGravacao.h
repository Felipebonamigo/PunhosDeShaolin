// PUNHOS DE SHAOLIN — gravar o progresso sem travar o jogo, com o aviso de "salvando". Regras puras, sem Unreal
// (ver PDSRegras.h).
//
// Nos consoles, gravar na thread do jogo trava a imagem, e as plataformas pedem um aviso na tela enquanto grava (e
// que o jogador não desligue nessa hora). A ponte grava em segundo plano; aqui ficam as regras da fila:
// - uma gravação de cada vez; pedido que chega no meio fica pendente, e só o mais novo vale (o texto é o progresso
//   inteiro, então o mais novo já contém os anteriores);
// - gravação que falhou é tentada de novo, até MaximoDeTentativas seguidas; depois disso o aviso vira de erro;
// - a gravação na hora (o jogo indo para o fundo ou fechando) não espera a fila; se havia uma em segundo plano, o
//   texto novo fica pendente para ser regravado depois dela, para a velha não ficar por cima;
// - o aviso fica pelo menos TempoMinimoDoAviso na tela, mesmo que a gravação seja instantânea (senão pisca).
#pragma once

#include <string>

namespace PDS
{
namespace Regras
{

constexpr double TempoMinimoDoAviso = 1.5;     // s
constexpr double TempoDoAvisoDeErro = 5.0;     // s
constexpr int MaximoDeTentativas = 3;

struct FGravacao
{
    bool Gravando = false;
    std::string EmCurso;            // o texto que está sendo gravado (para tentar de novo)
    bool TemPendente = false;
    std::string Pendente;
    int Tentativas = 0;             // falhas seguidas do texto em curso
    double InicioDoAviso = -1.0e9;  // quando começou a última gravação (s, relógio real)
    double FimDoAviso = -1.0e9;     // quando terminou (ou o futuro, enquanto grava)
    double ErroAte = -1.0e9;        // até quando mostrar "não deu para salvar"
    int Gravacoes = 0;              // gravações que deram certo (registro)
};

// Pede para gravar o texto. Verdadeiro: a ponte começa a gravar Texto já. Falso: ficou pendente (há uma em curso).
bool PedirGravacao(FGravacao& Estado, const std::string& Texto, double Agora);

// A gravação em segundo plano terminou. Verdadeiro: há outra a começar já, com o texto em Proximo (a pendente ou a
// mesma de novo, depois de uma falha).
bool TerminouGravacao(FGravacao& Estado, bool bDeuCerto, double Agora, std::string& Proximo);

// A gravação na hora (síncrona): a ponte grava Texto já, sem esperar. Se havia uma em segundo plano, Texto fica
// pendente para depois dela.
void GravarNaHora(FGravacao& Estado, const std::string& Texto, double Agora, bool bDeuCerto);

bool AvisoDeSalvandoVisivel(const FGravacao& Estado, double Agora);
bool AvisoDeErroVisivel(const FGravacao& Estado, double Agora);

} // namespace Regras
} // namespace PDS
