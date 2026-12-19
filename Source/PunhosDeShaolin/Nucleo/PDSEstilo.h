// PUNHOS DE SHAOLIN — a nota de estilo da luta. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Bíblia, princípio 3: "estilo é recompensa". Cada monge tem um medidor de 0 a 100 que sobe com o que ele faz de
// bonito e cai com o tempo parado e com o golpe que leva. A nota (Noviço, Discípulo, Monge, Mestre, Dragão) aparece
// ao lado da barra de vida. Variar é o segredo: repetir a mesma ação rende cada vez menos (a terceira seguida vale a
// metade, a quarta um quarto...). Enquanto a nota está alta, o monge junta pontos de estilo, pagos no fim da fase
// (e que viram experiência, Nucleo/PDSCaminho.h).
#pragma once

#include "PDSRegras.h"

#include <string>

namespace PDS
{
namespace Regras
{

enum class EAcaoDeEstilo { Soco, Chute, Malabarismo, Arremesso, Armadilha, Especial, Finalizacao, EsquivaPerfeita, Contra, Dupla, Aparar };

enum class ENotaDeEstilo { Novico, Discipulo, Monge, Mestre, Dragao };
constexpr int NumeroDeNotas = 5;

constexpr float MaximoDeEstilo = 100.f;
constexpr float EstiloParadoAntesDeCair = 2.f;      // s sem ação antes de começar a cair
constexpr float QuedaDoEstilo = 8.f;                // por s
constexpr float EstiloPerdidoAoApanhar = 20.f;         // a largura de uma nota: um golpe derruba uma nota, não duas
constexpr int RepeticoesSemPerda = 2;               // a mesma ação, até esta vez seguida, vale inteira

struct FMedidorDeEstilo
{
    float Valor = 0.f;
    float Parado = 0.f;
    bool TemUltima = false;
    EAcaoDeEstilo Ultima = EAcaoDeEstilo::Soco;
    int Seguidas = 0;           // quantas vezes seguidas a última ação veio
    int DuplasSeguidas = 0;     // duplas desde a última ação nova (a dupla não troca a última ação)
    float Bonus = 0.f;          // pontos de estilo juntados, ainda não pagos
};

float ValorDaAcao(EAcaoDeEstilo Acao);
ENotaDeEstilo NotaDoValor(float Valor);
ENotaDeEstilo NotaDoMedidor(const FMedidorDeEstilo& Medidor);
// Em português ("Noviço"...): a ponte traduz (PDSTextosDaTela.h).
const char* NomeDaNota(ENotaDeEstilo Nota);
// Pontos de estilo por segundo em cada nota (Noviço não junta).
float PontosPorSegundoNaNota(ENotaDeEstilo Nota);
// Quanto da nota já encheu (0 a 1), para a barrinha embaixo do nome.
float FracaoDentroDaNota(const FMedidorDeEstilo& Medidor);

// Uma ação bonita. Devolve quanto o medidor subiu. A dupla vem junto com o golpe que entrou: não conta como ação nova
// (o soco repetido em dupla segue rendendo menos) e rende menos a cada dupla seguida sem uma ação nova no meio.
float RegistrarAcao(FMedidorDeEstilo& Medidor, EAcaoDeEstilo Acao);
// Levou golpe (que tirou vida).
void PerderEstilo(FMedidorDeEstilo& Medidor);
// O tempo: o medidor cai parado, e a nota junta bônus. Devolve true se a nota mudou.
bool AvancarEstilo(FMedidorDeEstilo& Medidor, float Dt);
// Paga o bônus juntado (inteiro) e zera.
long long ColherBonusDeEstilo(FMedidorDeEstilo& Medidor);

// Que ação foi um acerto de golpe: malabarismo (quicou no ar), especial (golpe com custo de chi), chute (id começa
// com "chute", o aéreo também) ou soco.
EAcaoDeEstilo AcaoDoAcerto(const FGolpe& Golpe, EReacao Reacao);

} // namespace Regras
} // namespace PDS
