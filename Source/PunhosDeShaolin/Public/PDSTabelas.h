// PUNHOS DE SHAOLIN — leitura das tabelas de Data/ no idioma do jogo.
//
// Toda tabela passa por aqui no lugar de FFileHelper::LoadFileToString. No inglês, Data/en/<mesmo nome>.csv troca as
// células de texto antes de a tabela chegar ao leitor do núcleo (PDSTraducao.h); os números e os ids não mudam.
// O idioma segue o do sistema (os consoles pedem isso na certificação): português fica em português, qualquer outro
// vai para o inglês. Para testar, -Idioma=en (ou -Idioma=pt) na linha de comando passa por cima do sistema.
#pragma once

#include "CoreMinimal.h"

#include <string>

// Lê a tabela do caminho (dentro de Data/) e, no inglês, já com a tradução. Falso se a tabela não abriu, como
// LoadFileToString. Texto sem tradução fica em português e vai para o log (aviso).
bool PDSCarregarTabela(FString& Texto, const FString& Caminho);

// O idioma dos textos das tabelas, escolhido uma vez por execução: "pt" ou "en".
FString PDSIdiomaDosTextos();

// Os textos de tela escritos no código e marcados com PDS_TX (ver Nucleo/PDSTextosDaTela.h). No português, o próprio
// texto; no inglês, a tradução de Data/en/Textos.csv (Coluna = "Tela"), lida uma vez. Texto sem tradução fica em
// português e vai para o log uma vez. Use onde um texto INTEIRO, devolvido pelo núcleo ou escrito na ponte, vira
// FText: FText::FromString(PDSTextoDaTela(NomeDoItemDoMenu(Item))). Texto que o núcleo monta (com número ou pedaços,
// como TextoDoCombo) já vem traduzido: não passe de novo. Na ponte, marque o literal: PDSTextoDaTela(PDS_TX(TEXT("..."))).
FString PDSTextoDaTela(const FString& Portugues);
// O mesmo, para o texto do núcleo (UTF-8). A versão const char* evita a ambiguidade entre as outras duas.
FString PDSTextoDaTela(const std::string& PortuguesUtf8);
FString PDSTextoDaTela(const char* PortuguesUtf8);

// Instala no núcleo o tradutor dos textos montados por ele (PDS::Regras::DefinirTradutorDaTela). Chamado ao abrir o
// jogo (UPDSInstanciaDoJogo::Init) e na primeira tabela lida; chamar de novo não faz mal.
void PDSPrepararTextosDaTela();
