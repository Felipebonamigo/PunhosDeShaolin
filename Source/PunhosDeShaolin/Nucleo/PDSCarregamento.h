// PUNHOS DE SHAOLIN — a tela de carregamento entre as fases. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Enquanto o mapa da fase carrega, a tela mostra o nome da fase e uma frase de Data/Carregamento.csv: um pedaço da
// história (só do que o jogador já viu: nada do capítulo que vai começar) ou um conselho de jogo, com as marcas de
// botão das dicas ({soco}, {agarrar}...). A frase é sorteada entre as da fase e as que valem para todas, sem repetir a
// última mostrada. A tela fica no mínimo o tempo de ler a frase, mesmo que o mapa carregue antes.
#pragma once

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

enum class ETipoDaFrase { Historia, Conselho };

constexpr int FraseDeTodasAsFases = -1;         // a coluna Fase vazia ou "todas"
constexpr float LeituraMinimaDoCarregamento = 2.5f;     // s
constexpr float LeituraMaximaDoCarregamento = 7.f;      // ninguém espera mais que isso numa tela parada

struct FFraseDeCarregamento
{
    std::string Id;
    int Fase = FraseDeTodasAsFases;     // o Numero da fase em Data/Fases.csv
    ETipoDaFrase Tipo = ETipoDaFrase::Conselho;
    std::string Texto;
};

// Colunas: Id, Fase (número ou "todas"), Tipo ("historia" ou "conselho"), Texto.
std::vector<FFraseDeCarregamento> LerFrasesDeCarregamento(const std::string& Csv, std::vector<std::string>& Erros);

// As frases que podem sair ao carregar a fase (as dela e as de todas), na ordem da tabela.
std::vector<const FFraseDeCarregamento*> FrasesDaFase(const std::vector<FFraseDeCarregamento>& Todas, int Fase);

// Sorteia uma (Sorteio é um número qualquer, o resto da divisão escolhe), sem repetir a Ultima se houver outra.
// Nenhuma para a fase: nulo.
const FFraseDeCarregamento* EscolherFraseDeCarregamento(const std::vector<FFraseDeCarregamento>& Todas, int Fase,
                                                         const std::string& Ultima, unsigned Sorteio);

// Quanto a tela fica no mínimo: o tempo de ler da legenda (TempoDeLeitura, PDSHistoria.h), entre os dois limites.
float TempoDoCarregamento(const std::string& Texto);

} // namespace Regras
} // namespace PDS
