// PUNHOS DE SHAOLIN — a árvore de habilidades. Regras puras, sem Unreal (ver PDSRegras.h).
//
// docs/arvore-de-habilidades.md: em cada um dos três santuários, cada jogador escolhe uma de duas habilidades do seu
// monge (Data/Habilidades.csv). É de graça, dá para misturar os lados e trocar uma escolha antiga no santuário
// seguinte. A escolha é do JOGADOR, não do monge como as melhorias: dois Longs podem lutar diferente. A do santuário
// N vale da fase N + 1 em diante. Mora no FCaminho: o novo jogo zera, e recomeçar a fase volta ao da entrada.
#pragma once

#include "PDSCaminho.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

struct FHabilidade
{
    std::string Id;                 // coluna Name
    std::string Lutador;            // long, shen
    int Santuario = 0;              // 1 a NumeroDeSantuarios
    std::string Lado;               // brasa, punhos, montanha, vento
    std::string Nome;
    std::string Descricao;
};

std::vector<FHabilidade> LerHabilidades(const std::string& Csv, std::vector<std::string>& Erros);
const FHabilidade* AcharHabilidade(const std::vector<FHabilidade>& Todas, const std::string& Id);

// As opções de um monge num santuário, na ordem da tabela. Os ponteiros valem enquanto a tabela não mudar.
std::vector<const FHabilidade*> HabilidadesDoSantuario(const std::vector<FHabilidade>& Todas, const std::string& Monge,
    int Santuario);

// O que o jogador (1 a MaximoDeJogadores) escolheu; nulo se nada, ou se a habilidade saiu da tabela.
const FHabilidade* HabilidadeEscolhida(const FCaminho& Caminho, const std::vector<FHabilidade>& Todas, int Jogador,
    const std::string& Monge, int Santuario);

// Escolhe (ou troca) a do santuário dela. SantuariosAbertos: o do momento; os anteriores também aceitam. Falso se o
// jogador ou a habilidade não existem, ou se o santuário ainda não abriu.
bool EscolherHabilidade(FCaminho& Caminho, const std::vector<FHabilidade>& Todas, int Jogador, const std::string& Id,
    int SantuariosAbertos);

// A habilidade vale para este jogador, com este monge, nesta fase? Na sala de treino (fase 0), a escolhida vale sempre;
// nas arenas (depois da última fase), nunca: o recorde mede a mão.
bool TemHabilidade(const FCaminho& Caminho, const std::vector<FHabilidade>& Todas, int Jogador, const std::string& Monge,
    const std::string& Id, int Fase);

} // namespace Regras
} // namespace PDS
