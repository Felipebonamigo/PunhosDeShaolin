// PUNHOS DE SHAOLIN — leitura das tabelas de Data/ no idioma do jogo.
//
// Toda tabela passa por aqui no lugar de FFileHelper::LoadFileToString. No inglês, Data/en/<mesmo nome>.csv troca as
// células de texto antes de a tabela chegar ao leitor do núcleo (PDSTraducao.h); os números e os ids não mudam.
// O idioma segue o do sistema (os consoles pedem isso na certificação): português fica em português, qualquer outro
// vai para o inglês. Para testar, -Idioma=en (ou -Idioma=pt) na linha de comando passa por cima do sistema.
#pragma once

#include "CoreMinimal.h"

// Lê a tabela do caminho (dentro de Data/) e, no inglês, já com a tradução. Falso se a tabela não abriu, como
// LoadFileToString. Texto sem tradução fica em português e vai para o log (aviso).
bool PDSCarregarTabela(FString& Texto, const FString& Caminho);

// O idioma dos textos das tabelas, escolhido uma vez por execução: "pt" ou "en".
FString PDSIdiomaDosTextos();
