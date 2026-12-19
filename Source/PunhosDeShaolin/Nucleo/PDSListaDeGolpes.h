// PUNHOS DE SHAOLIN — a lista de golpes da pausa: o que cada monge sabe fazer e com que botões. Regras puras, sem
// Unreal (ver PDSRegras.h).
//
// Três fontes, para a lista nunca mentir: os básicos, o agarrão e o que se faz junto vêm de Data/ListaDeGolpes.csv
// (escrita à mão; Lutador "todos" vale para os dois); os poderes vêm de Data/Poderes.csv (com o nome da tabela de
// golpes e o capítulo que libera); as finalizações vêm de Data/Finalizacoes.csv.
//
// O comando é uma sequência de passos separados por espaço; num passo, "+" junta o que se aperta ao mesmo tempo.
// Peças: os botões (soco, chute, especial, defender, pular, agarrar, furia), as direções (frente, tras, direcao,
// mira = analógico direito), "segurar" e "correr" (analógico até o fim). A interface troca cada peça pelo ícone do botão do perfil do jogador.
#pragma once

#include "PDSFinalizacao.h"
#include "PDSPoderes.h"
#include "PDSRegras.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

enum class EGrupoDaLista { Basicos, Agarrao, Poderes, Finalizacoes, Juntos };
constexpr int NumeroDeGruposDaLista = 5;

struct FLinhaDaLista
{
    std::string Lutador;        // "todos", "long" ou "shen"
    EGrupoDaLista Grupo = EGrupoDaLista::Basicos;
    std::string Nome;
    std::string Comando;        // pode ser vazio (o ataque em dupla não tem botão)
    std::string Descricao;
};

// Lê Data/ListaDeGolpes.csv. Só os grupos basicos, agarrao e juntos (poderes e finalizações vêm das tabelas deles).
std::vector<FLinhaDaLista> LerListaDeGolpes(const std::string& Csv, std::vector<std::string>& Erros);

// O comando em passos e peças: "agarrar chute" → {{"agarrar"}, {"chute"}}; "furia+especial" → {{"furia", "especial"}}.
// Falso (e Passos vazio) se houver peça desconhecida ou passo vazio. Comando vazio é válido e não tem passos.
bool PassosDoComando(const std::string& Comando, std::vector<std::vector<std::string>>& Passos);

// O comando com as marcas de botão das dicas ({soco}, {mover}...; ver PDSDesenhosDeBotao.h), para a tela trocar pelo
// desenho do aparelho do jogador: "soco soco soco" → "{soco}, {soco}, {soco}"; "frente+especial" → "{mover} para a
// frente + {poder}"; "segurar+agarrar" → "segure {agarrar}"; "correr soco" → "correndo, {soco}". Vazio se o comando
// for vazio ou inválido. As palavras já saem no idioma do jogo (PDSTextosDaTela.h).
std::string ComandoComMarcas(const std::string& Comando);

std::string TextoDoComandoDoPoder(EComandoDoPoder Comando);
std::string TextoDoComandoDaFinalizacao(EComandoDeFinalizacao Comando);

struct FEntradaDaLista
{
    EGrupoDaLista Grupo = EGrupoDaLista::Basicos;
    std::string Nome;
    std::string Comando;
    std::string Descricao;
    bool Liberado = true;
    int Capitulo = 1;           // poderes: o capítulo (fase) que libera
};

// A lista de um monge, na ordem dos grupos (básicos, agarrão, poderes, finalizações, juntos) e, dentro do grupo, na
// ordem das tabelas. Poder trancado entra com Liberado falso (a tela mostra o cadeado e o capítulo). Fase é a da
// partida, como no PoderLiberado: 0 (sala de treino) libera todos.
std::vector<FEntradaDaLista> MontarListaDeGolpes(const std::vector<FLinhaDaLista>& Linhas,
                                                 const std::vector<FPoder>& Poderes,
                                                 const std::vector<FGolpe>& Golpes,
                                                 const std::vector<FFinalizacao>& Finalizacoes,
                                                 const std::string& Lutador, int Fase);

} // namespace Regras
} // namespace PDS
