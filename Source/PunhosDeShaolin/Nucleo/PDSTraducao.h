// PUNHOS DE SHAOLIN — o idioma dos textos. Regras puras, sem Unreal (ver PDSRegras.h).
//
// As tabelas de Data/ são escritas em português. Para outro idioma, Data/<pasta>/<Tabela>.csv (por exemplo,
// Data/en/Falas.csv) traz, para cada coluna de texto, o texto em português e o mesmo texto no outro idioma:
//
//     Coluna,Portugues,Traducao
//     Texto,"Long, o chute é para o boneco, não para a lanterna.","Long, the kick is for the dummy, not the lantern."
//
// MesclarTraducao troca as células antes de a tabela ser lida: as regras não mudam e nenhuma tabela ganha coluna.
// A troca é pelo texto, não pela linha (as falas e os créditos não têm um id único): o mesmo texto em português
// vira o mesmo texto traduzido. O que não tiver tradução fica em português e volta na lista de faltas (o log avisa).
// Tools/gerar-traducao.py diz quais colunas de cada tabela são texto e confere que nada falta.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

enum class EIdioma : unsigned char
{
    Portugues,
    Ingles
};

// O idioma do sistema ("pt", "pt-BR", "pt_PT"...): português fica em português; qualquer outro vai para o inglês.
EIdioma IdiomaDaCultura(const std::string& Cultura);
// Pasta das traduções em Data/ ("" no português, que não tem pasta) e o nome curto para o log e a linha de comando.
const char* PastaDoIdioma(EIdioma Idioma);
// "pt" ou "en" (maiúsculas não importam); outro texto devolve falso e não mexe em Saida.
bool LerIdioma(const std::string& Texto, EIdioma& Saida);

// Coluna -> (texto em português -> tradução).
struct FTraducao
{
    std::map<std::string, std::map<std::string, std::string>> PorColuna;
};

// Lê Data/<pasta>/<Tabela>.csv (Coluna,Portugues,Traducao). Linha sem tradução é ignorada; o mesmo texto
// traduzido de dois jeitos na mesma coluna é erro (fica a primeira).
FTraducao LerTraducao(const std::string& Csv, std::vector<std::string>& Erros);

// A tabela com as células traduzidas, como texto CSV pronto para o leitor de sempre. Faltas: os textos de uma coluna
// que tem tradução, mas não deste texto ("Coluna: texto"), sem repetir.
std::string MesclarTraducao(const std::string& Tabela, const FTraducao& Traducao, std::vector<std::string>& Faltas);

// Um campo de CSV com aspas quando precisa (vírgula, aspas ou espaço nas pontas); aspas internas dobradas.
std::string CampoDoCsv(const std::string& Campo);

} // namespace Regras
} // namespace PDS
