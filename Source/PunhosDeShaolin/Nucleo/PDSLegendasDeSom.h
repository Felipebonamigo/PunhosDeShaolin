// PUNHOS DE SHAOLIN — as legendas de som (acessibilidade). Regras puras, sem Unreal (ver PDSRegras.h).
//
// Para quem joga sem ouvir: o som que avisa de algo que a tela não mostra vira uma linha no canto da tela, entre
// colchetes, com o lado de onde veio: "◀ [passos se aproximando]", "[rugido de chefe] ▶". O golpe na tela não precisa
// de legenda; o que vem de fora dela, sim. Até 3 linhas; o mesmo som de novo do mesmo lado renova a linha e conta
// "×2". Cheia, a linha nova tira a de prioridade menor ou igual (e, empatando, a mais perto de sumir). Desligada por padrão
// (Opções, "legendas de som"). A tabela é Data/LegendasDeSom.csv; o PC pode legendar sons do cenário (sino, trovão)
// pelo Blueprint com os ids dela.
#pragma once

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

constexpr int LinhasDeLegenda = 3;

struct FLegendaDeSom
{
    std::string Id;
    std::string Texto;          // sem colchetes: "sino tocando"
    int Prioridade = 1;         // 1 a 3: 3 é perigo (chefe, companheiro caído)
    float Duracao = 2.f;        // s na tela depois do último toque
};

// Ids sem repetir, texto não vazio, prioridade 1 a 3, duração 0,5 a 10 s.
std::vector<FLegendaDeSom> LerLegendasDeSom(const std::string& Csv, std::vector<std::string>& Erros);
const FLegendaDeSom* AcharLegendaDeSom(const std::vector<FLegendaDeSom>& Todas, const std::string& Id);

enum class ELadoDoSom { Centro, Esquerda, Direita };

// O lado pela posição na tela: X de -1 (borda esquerda) a 1 (direita); fora disso, fora da tela. Dentro da faixa do
// meio (|X| < 0,35) é centro; o som atrás da câmera conta pelo lado em que projetaria.
ELadoDoSom LadoNaTela(float X);

struct FLinhaDeLegenda
{
    std::string Id;
    std::string Texto;
    ELadoDoSom Lado = ELadoDoSom::Centro;
    int Prioridade = 1;
    int Vezes = 1;
    float Ate = 0;              // momento (s) em que some
};

struct FLegendas
{
    std::vector<FLinhaDeLegenda> Linhas;
};

// Mostra a legenda no momento Agora (relógio qualquer que só anda para a frente). Falso se não entrou (cheia de
// linhas mais importantes).
bool MostrarLegenda(FLegendas& Legendas, const FLegendaDeSom& Legenda, ELadoDoSom Lado, float Agora);
// As linhas ainda na tela no momento Agora, a mais nova embaixo (tira as vencidas).
const std::vector<FLinhaDeLegenda>& LinhasDaLegenda(FLegendas& Legendas, float Agora);
// "◀ [passos se aproximando] ×2".
std::string TextoDaLegenda(const FLinhaDeLegenda& Linha);

} // namespace Regras
} // namespace PDS
