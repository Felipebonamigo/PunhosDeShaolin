// PUNHOS DE SHAOLIN — os textos de tela que nascem no código. Regras puras, sem Unreal (ver PDSRegras.h).
//
// As tabelas de Data/ têm tradução própria (PDSTraducao.h). Os textos que o jogador vê e que estão escritos no código
// ("FINALIZAÇÃO", "COMBO ×{n}", "Analógico esquerdo", os itens do menu...) são marcados com PDS_TX:
//
//     case EAnuncio::Finalizacao: return PDS_TX("FINALIZAÇÃO");
//
// A marca não muda nada: PDS_TX(Texto) é o próprio Texto. Ela só aponta o literal para Tools/gerar-traducao.py, que
// varre Source/ e mantém Data/en/Textos.csv (Coluna,Portugues,Traducao, sempre com Coluna = "Tela"). Na ponte, onde o
// literal é TEXT("..."), a marca vai por fora: PDS_TX(TEXT("...")) (a ferramenta acha as duas formas). Só o literal
// entre as aspas, inteiro e sem pedaços colados, é a chave da tradução; erros de leitura, log, comandos de console e
// ids NUNCA levam a marca.
//
// Dois caminhos para a tradução chegar à tela:
// 1. Texto inteiro devolvido pelo núcleo (NomeDaNota, TextoDoAnuncio, NomeDoItemDoMenu...): o núcleo devolve o
//    português e a ponte o passa por PDSTextoDaTela (Public/PDSTabelas.h) na hora de virar FText.
// 2. Texto montado no núcleo (com número, ou com pedaços juntados, como o comando da lista de golpes e o nome da
//    tecla dentro do texto com botões): cada pedaço marcado passa por TextoDaTela, aqui, que usa o tradutor que a
//    ponte instala uma vez (DefinirTradutorDaTela). O número entra por uma marca ({n}, {total}...) trocada depois de
//    traduzir (TrocarNumero, TrocarMarca), para que a frase em inglês possa pôr o número onde quiser; a tradução
//    tem de ter as mesmas marcas (Tools/gerar-traducao.py --conferir confere). O que sai daqui já está no idioma
//    do jogo: a ponte NÃO passa de novo por PDSTextoDaTela.
// Sem tradutor instalado (os testes, o português), TextoDaTela devolve o próprio texto: o núcleo segue igual.
#pragma once

#include <string>

#define PDS_TX(Texto) Texto

namespace PDS
{
namespace Regras
{

// Recebe o texto em português (o literal marcado) e devolve o do idioma do jogo. bAvisarSeFaltar falso: o texto
// pode não estar na lista (o nome de uma tecla que não é palavra, como "LB" ou "F5"), então a falta não vai ao log.
using FTradutorDaTela = std::string (*)(const std::string& Portugues, bool bAvisarSeFaltar);

// Instala o tradutor (a ponte, ao abrir o jogo). nullptr volta ao português.
void DefinirTradutorDaTela(FTradutorDaTela Tradutor);

// O texto marcado no idioma do jogo; sem tradutor, o próprio texto.
std::string TextoDaTela(const std::string& Portugues, bool bAvisarSeFaltar = true);

// Troca cada marca (por exemplo, "{total}") do modelo pelo valor.
std::string TrocarMarca(const std::string& Modelo, const std::string& Marca, const std::string& Valor);
// Troca cada {n} do modelo pelo número.
std::string TrocarNumero(const std::string& Modelo, long long Numero);

} // namespace Regras
} // namespace PDS
