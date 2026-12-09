// PUNHOS DE SHAOLIN — as conquistas. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Cada conquista é uma linha de Data/Conquistas.csv: uma MEDIDA e a META. Medidas são de dois tipos:
//   - as que o progresso já guarda (inimigos, finalizacoes, maiorCombo, itens, fasesConcluidas, vitorias, partidas,
//     finalizados, poupados): o progresso as entrega na hora de conferir (MedidasDoProgresso);
//   - contadores próprios, com nome livre, que a ponte soma (SomarMedida: "chefe.graoPresa", "esquivasPerfeitas") ou
//     marca pelo maior valor (AnotarMaximo: "notaMaxima").
// Uma conquista ganha não se perde (nem no novo jogo); só Apagar o progresso zera. Ficam no mesmo arquivo do
// progresso, linhas "medida.<nome>=N" e "conquista.<id>=sim". A Steam, quando existir a página, espelha estas.
// Nos consoles (decisão do Felipe, 09/12/2026), as mesmas viram conquistas do Xbox (coluna Pontos: o gamerscore, que
// soma 1000 no jogo base) e troféus do PlayStation (coluna Trofeu: bronze, prata ou ouro; a platina a plataforma dá
// sozinha a quem ganha todos). Ver docs/consoles.md.
#pragma once

#include "PDSRegras.h"

#include <string>
#include <utility>
#include <vector>

namespace PDS
{
namespace Regras
{

enum class ETrofeu { Nenhum, Bronze, Prata, Ouro };

struct FConquista
{
    std::string Id;
    std::string Nome;
    std::string Descricao;
    std::string Medida;
    long long Meta = 1;
    bool Oculta = false;        // o nome e a descrição só aparecem depois de ganha
    int Pontos = 0;             // gamerscore no Xbox
    ETrofeu Trofeu = ETrofeu::Nenhum;
};

// Nos consoles: o jogo base soma exatamente isto de gamerscore, cada conquista vale um múltiplo de 5 (5 no mínimo) e
// toda conquista tem troféu. Devolve o que estiver fora disso (vazio: pronto para cadastrar).
constexpr int PontosDoJogoBase = 1000;
constexpr int MenorPontoDeConquista = 5;
std::vector<std::string> ConferirConquistasParaConsoles(const std::vector<FConquista>& Todas);
const char* NomeDoTrofeu(ETrofeu Trofeu);
// Os pontos de troféu do PlayStation pelos valores conhecidos em público (bronze 15, prata 30, ouro 90), sem a
// platina. A faixa aceita é da documentação da Sony (confidencial): conferir lá antes de cadastrar.
int PontosDeTrofeuDoPlayStation(const std::vector<FConquista>& Todas);

// O nome com que a plataforma conhece a conquista (Steam, e o mesmo nos consoles): o Id em maiúsculas com sublinhado
// antes de cada maiúscula (primeiroPasso -> PRIMEIRO_PASSO). Mesma regra de Tools/exportar-conquistas-steam.py.
std::string NomeDeApiDaConquista(const std::string& Id);

std::vector<FConquista> LerConquistas(const std::string& Csv, std::vector<std::string>& Erros);
const FConquista* AcharConquista(const std::vector<FConquista>& Todas, const std::string& Id);

struct FConquistas
{
    std::vector<std::pair<std::string, long long>> Contadores;
    std::vector<std::string> Ganhas;
};

void SomarMedida(FConquistas& Conquistas, const std::string& Medida, long long Quanto);
void AnotarMaximo(FConquistas& Conquistas, const std::string& Medida, long long Valor);
long long ValorDoContador(const FConquistas& Conquistas, const std::string& Medida);
bool ConquistaGanha(const FConquistas& Conquistas, const std::string& Id);

// O valor de uma medida: primeiro as fixas (do progresso), depois os contadores.
using FMedidasFixas = std::vector<std::pair<std::string, long long>>;
long long ValorDaMedida(const FConquistas& Conquistas, const FMedidasFixas& Fixas, const std::string& Medida);

// Confere a tabela e marca as que bateram a meta agora. Devolve os ids das novas, na ordem da tabela.
std::vector<std::string> ConferirConquistas(const std::vector<FConquista>& Todas, FConquistas& Conquistas,
                                            const FMedidasFixas& Fixas);
// 0 a 1, para a barra no menu (1 se já ganha).
float FracaoDaConquista(const FConquista& Conquista, const FConquistas& Conquistas, const FMedidasFixas& Fixas);

// Linhas no arquivo do progresso.
bool LerLinhaDasConquistas(FConquistas& Conquistas, const std::string& Chave, const std::string& Valor);
std::string EscreverConquistas(const FConquistas& Conquistas);

} // namespace Regras
} // namespace PDS
