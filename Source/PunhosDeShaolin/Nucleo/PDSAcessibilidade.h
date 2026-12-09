// PUNHOS DE SHAOLIN — acessibilidade: cores dos jogadores, tamanho do texto, clarões, vibração. Regras puras, sem
// Unreal (ver PDSRegras.h).
//
// Cada jogador tem uma cor (faixa, vestes, marcador) e uma FORMA (círculo, triângulo, quadrado, losango), para que a
// cor nunca seja a única pista. A paleta padrão (açafrão, azul, verde, vermelho) é bonita, mas o verde e o vermelho
// se confundem em quem tem deuteranopia; a paleta de daltonismo (tons de Okabe e Ito) separa as quatro nos três tipos
// comuns. O teste confere isso simulando a visão (matrizes de Viénot, 1999) e medindo a diferença (ΔE76 no CIELAB).
#pragma once

#include "PDSRegras.h"

namespace PDS
{
namespace Regras
{

struct FCor
{
    float R = 0, G = 0, B = 0;  // sRGB de 0 a 1
};

enum class EPaletaDosJogadores { Padrao, Daltonismo };
enum class EFormaDoJogador { Circulo, Triangulo, Quadrado, Losango };
enum class EVisaoDeCor { Normal, Protanopia, Deuteranopia, Tritanopia };

FCor CorDoJogador(EPaletaDosJogadores Paleta, int Jogador);        // 0 a 3 (fora disso, cinza)
EFormaDoJogador FormaDoJogador(int Jogador);

FCor SimularVisao(const FCor& Cor, EVisaoDeCor Visao);
float DiferencaDeCor(const FCor& A, const FCor& B);                 // ΔE76
// A menor diferença entre duas cores da paleta, vistas por `Visao`.
float MenorDiferencaDaPaleta(EPaletaDosJogadores Paleta, EVisaoDeCor Visao);
constexpr float DiferencaQueSeVe = 20.f;    // ΔE: bem distintas de longe, num jogo corrido

// ── Modo Aprendiz (por jogador, na tela de escolha ou na pausa) ─────────────────────────────────────
// Para jogar junto com quem está começando, sem deixar o jogo fácil para os outros: o aprendiz apanha menos, ganha
// mais chi por acerto e tem mais folga na esquiva perfeita. Não tira conquista nem pontos de ninguém.
struct FAjudaDoAprendiz
{
    float DanoRecebido = 1.f;   // multiplica o dano que os inimigos dão nele
    int ChiExtraPorAcerto = 0;
    float FolgaDaEsquiva = 0.f; // s a mais no fim da invulnerabilidade (e da esquiva perfeita)
    float FolgaDoAparar = 0.f;  // s a mais na janela de aparar (Nucleo/PDSAparar.h)
};

FAjudaDoAprendiz AjudaDoAprendiz(bool Aprendiz);
// A dificuldade que vale para os golpes que este monge recebe.
FDificuldade DificuldadeDoMonge(const FDificuldade& DoJogo, bool Aprendiz);

// ── Opções ───────────────────────────────────────────────────────────────────────────────
constexpr float MenorTexto = 0.8f;
constexpr float MaiorTexto = 1.6f;
float LimitarTamanhoDoTexto(float Escala);

} // namespace Regras
} // namespace PDS
