// PUNHOS DE SHAOLIN — as armadilhas do cenário. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Bíblia, princípio 3: "estilo é recompensa". Jogar o inimigo nas estacas, no braseiro, no abismo ou no sino vale
// mais do que bater até cair. Cada fase tem as suas (bíblia, seção 8), numa linha de Data/Armadilhas.csv:
//   - o que acontece com quem é ARREMESSADO ou LANÇADO nela (o golpe forte do cenário; inimigo comum pode morrer na
//     hora, chefe só leva o dano);
//   - o que acontece com quem só ENCOSTA andando (queima um pouco, espeta, prende);
//   - o sino badala e deixa tonto quem está em volta;
//   - o raio da torre cai de tempos em tempos onde a marca acende, e acerta quem estiver em cima;
//   - a escadaria: quem rola nela desce os degraus (empurrado escada abaixo, a cada degrau um pouco de dano);
//   - as correntes penduradas: quem é jogado nelas fica enroscado (preso), pronto para a finalização;
//   - o vitral: quebra com quem é jogado nele (corta) e não volta;
//   - os troncos da encosta: no relógio do raio, o aviso é o ronco e depois o tronco rola de ponta a ponta;
//   - o próprio ritual, no topo da torre: o círculo pulsa no relógio do raio e queima quem estiver dentro.
// Quem jogou o inimigo na armadilha ganha pontos e chi a mais.
#pragma once

#include "PDSRegras.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

enum class EComoChegou
{
    Andando,        // encostou de pé (ou parado em cima)
    Arremessado,    // voando de um arremesso
    Lancado,        // voando de um golpe (lançado, derrubado)
    Caido,          // no chão: na escadaria, segue rolando; nas outras, nada (caído no chão ninguém apanha)
};

// Escadaria: quantos degraus alguém rola numa queda, no máximo (a caixa mal virada contra a parede não prende ninguém).
constexpr int MaximoDeDegrausPorQueda = 8;

struct FArmadilha
{
    std::string Id;                 // coluna Name
    std::string Nome;
    ENatureza Natureza = ENatureza::Pancada;
    float DanoNoVoo = 0;            // arremessado ou lançado nela
    bool MataNoVoo = false;         // inimigo comum morre na hora (chefe e monge só levam o dano)
    float DanoAndando = 0;          // só de encostar (0 = nada)
    float PrendeAndando = 0;        // s preso só de encostar (raízes)
    float Recarga = 1;              // s até a mesma armadilha pegar o mesmo lutador de novo (andando)
    float RaioDoTonto = 0;          // cm em volta que fica tonto quando alguém bate nela (sino)
    float TontoPor = 0;             // s
    float Ciclo = 0;                // s entre um raio e outro (0 = não é de tempo)
    float Aviso = 0;                // s com a marca acesa antes do raio
    float DanoDoRaio = 0;           // o golpe do relógio (raio, tronco, pulso do ritual), da natureza da linha
    float PrendeNoVoo = 0;          // s preso quando chega voando (correntes)
    float Desce = 0;                // cm/s escada abaixo quando chega voando (escadaria)
    bool Quebra = false;            // quebra na primeira vez que alguém chega voando (vitral)
    float Rola = 0;                 // s que o tronco leva de ponta a ponta depois do aviso (0 = cai no lugar, como o raio)
    int PontosDeEstilo = 0;         // para quem jogou
    int ChiDeEstilo = 0;
    bool AfetaMonges = true;        // falso: só inimigos (o monge sabe onde pisa)
    std::vector<int> Fases;         // em que fases ela é posta (bíblia, seção 8; 0 = Sala de Treino)
};

// A armadilha é posta nesta fase (coluna Fases)?
bool ArmadilhaNaFase(const FArmadilha& Armadilha, int Fase);

std::vector<FArmadilha> LerArmadilhas(const std::string& Csv, std::vector<std::string>& Erros);
const FArmadilha* AcharArmadilha(const std::vector<FArmadilha>& Todas, const std::string& Id);

struct FContato
{
    EComoChegou Como = EComoChegou::Andando;
    ELado Lado = ELado::Inimigo;
    bool Chefe = false;
    float DesdeOUltimo = 1e9f;      // s desde que esta armadilha pegou este lutador (de qualquer jeito)
    float DesdeOUltimoVoo = 1e9f;   // s desde que ela o pegou chegando voando (a queimadura de andar não segura o voo)
    int Degraus = 0;                // escadaria: degraus que já rolou nesta queda
    bool Levantando = false;        // saindo do chão: como caído, o que é de andar não pega
    bool NoAgarrao = false;         // segurando alguém ou preso: o que é de andar não desfaz o agarrão
};

struct FEfeitoDaArmadilha
{
    bool Nada = true;
    FAcertoEntrada Acerto;          // o golpe do cenário (ignora defesa)
    bool Mata = false;              // inimigo comum no voo: morre na hora
    float Preso = 0;                // s preso
    bool Enroscou = false;          // preso no voo (correntes): tonto, a ponte para o voo; senão preso de pé (raízes)
    bool Badalou = false;           // o sino: tonto em volta (RaioDoTonto, TontoPor)
    float Desce = 0;                // cm/s escada abaixo (a ponte empurra para a frente da armadilha)
    bool Quebrou = false;           // o vitral se foi: a armadilha desliga
    bool DaEstilo = false;          // conta pontos e chi para quem jogou
    bool DoVoo = false;             // o golpe de quem chegou voando (a ponte guarda a recarga dele à parte)
};

FEfeitoDaArmadilha TocarArmadilha(const FArmadilha& Armadilha, const FContato& Contato);

// O golpe do cenário: ignora a defesa, derruba e conta como golpe de inimigo (no monge, a dificuldade escala o dano).
// A ponte usa direto no inimigo comum que cai no vão do abismo ou da beirada (com o dano que mata).
FAcertoEntrada GolpeDoCenario(float Dano, ENatureza Natureza);

// Pontos e chi para quem jogou (com o multiplicador do combo nos pontos). Devolve os pontos.
int EstiloDaArmadilha(FCombo& Combo, const FArmadilha& Armadilha);

// O inimigo que o cenário mata (armadilha, raio, tronco) rende os pontos a quem o empurrou: o último lutador do outro
// lado que o acertou ou o arremessou, se foi há até JanelaDoEmpurrao s (decisão do Felipe, 15/12/2026). Os pontos de
// estilo da armadilha são outra coisa e continuam só de quem o jogou nela.
constexpr float JanelaDoEmpurrao = 3.f;
bool EmpurraoAindaConta(float DesdeOEmpurrao);

// ── Raio da torre ────────────────────────────────────────────────────────────────────────
enum class EEventoDoRaio { Nada, AcenderMarca, Cair };

struct FRelogioDoRaio
{
    float Tempo = 0;
    bool MarcaAcesa = false;
};

// Começa no meio do ciclo para os raios de uma fase não caírem todos juntos (Desfase de 0 a 1). Nunca começa com a
// marca já acesa: o primeiro raio sempre tem o aviso inteiro (o Desfase alto para no começo do aviso).
FRelogioDoRaio ComecarRaio(const FArmadilha& Armadilha, float Desfase);
EEventoDoRaio AvancarRaio(const FArmadilha& Armadilha, FRelogioDoRaio& Relogio, float Dt);
FAcertoEntrada AcertoDoRaio(const FArmadilha& Armadilha);

// ── Troncos rolando ──────────────────────────────────────────────────────────────────────
// No relógio do raio: o "Cair" solta o tronco, que leva Rola s de uma ponta à outra.
// Onde ele está (de 0 a 1) depois de DesdeQueSoltou s; passa de 1 quando já chegou.
float FracaoDoTronco(const FArmadilha& Armadilha, float DesdeQueSoltou);
bool TroncoRolando(const FArmadilha& Armadilha, float DesdeQueSoltou);

} // namespace Regras
} // namespace PDS
