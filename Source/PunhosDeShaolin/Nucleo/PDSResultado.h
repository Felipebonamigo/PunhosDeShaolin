// PUNHOS DE SHAOLIN — a tela de resultado no fim da fase. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Cada monge leva uma ficha da fase (inimigos, finalizações, maior combo, dano levado...). No fim, a tela mostra as
// fichas lado a lado e dá DESTAQUES (Data/Destaques.csv): "Punho de Ferro" para quem derrubou mais, "Intocável"
// para quem apanhou menos, e assim por diante. Regras dos destaques, para que todo mundo tenha a chance de brilhar:
//   - só com 2 monges ou mais (sozinho, a ficha basta);
//   - na ordem da tabela; o destaque vai para o melhor SEM empate e que passou do limite da linha;
//   - cada monge ganha um só: se o melhor já tem um, aquele destaque não sai.
// A tela fica até todos os monges presentes confirmarem (depois de um mínimo, para ninguém pular sem ler) ou até o
// tempo máximo.
#pragma once

#include "PDSRegras.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

struct FFichaDaFase
{
    int Jogador = 0;                // 0 a 3
    long long Pontos = 0;
    int Inimigos = 0;
    int Finalizacoes = 0;
    int MaiorCombo = 0;
    int NotaMaxima = 0;             // ENotaDeEstilo como número
    float DanoLevado = 0;
    int Quedas = 0;                 // vidas perdidas
    int Levantou = 0;               // companheiros que ajudou a levantar
    int EsquivasPerfeitas = 0;
    int Armadilhas = 0;
    int Duplas = 0;                 // golpes em dupla (PDSDupla.h)
    int Aparos = 0;                 // golpes aparados (PDSAparar.h)
    long long BonusDeEstilo = 0;    // pontos de estilo pagos no fim (PDSEstilo.h), já dentro de Pontos
};

// Uma medida da ficha pelo nome da tabela (pontos, inimigos, finalizacoes, maiorCombo, notaMaxima, danoLevado,
// quedas, levantou, esquivasPerfeitas, armadilhas, duplas, aparos). Falso se o nome não existe.
bool ValorDaFicha(const FFichaDaFase& Ficha, const std::string& Medida, double& Saida);

struct FDestaque
{
    std::string Id;
    std::string Nome;
    std::string Descricao;
    std::string Medida;
    bool Maior = true;              // "maior" ganha quem tem mais; "menor", quem tem menos
    double Limite = 0;              // maior: precisa de pelo menos isto; menor: no máximo isto
};

std::vector<FDestaque> LerDestaques(const std::string& Csv, std::vector<std::string>& Erros);

struct FDestaqueGanho
{
    int Jogador = 0;
    std::string Destaque;           // Id
    double Valor = 0;
};

std::vector<FDestaqueGanho> DistribuirDestaques(const std::vector<FDestaque>& Destaques, const std::vector<FFichaDaFase>& Fichas);

// ── A tela ───────────────────────────────────────────────────────────────────────────────
constexpr float MinimoNoResultado = 1.5f;       // s antes de aceitar o confirmar
constexpr float MaximoNoResultado = 20.f;       // s: segue sozinho

struct FTelaDeResultado
{
    float Tempo = 0;
    unsigned Presentes = 0;         // um bit por monge
    unsigned Prontos = 0;
    unsigned Avisados = 0;          // só no santuário: quem já ouviu que falta escolher a habilidade
};

FTelaDeResultado ComecarResultado(unsigned Presentes);
// Devolve true se marcou o monge como pronto agora.
bool ConfirmarNoResultado(FTelaDeResultado& Tela, int Jogador);
// Devolve true quando a tela deve fechar (todos prontos ou tempo máximo).
bool AvancarResultado(FTelaDeResultado& Tela, float Dt);
bool EstaPronto(const FTelaDeResultado& Tela, int Jogador);

} // namespace Regras
} // namespace PDS
