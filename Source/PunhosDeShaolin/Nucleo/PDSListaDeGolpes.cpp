// PUNHOS DE SHAOLIN — a lista de golpes da pausa (ver PDSListaDeGolpes.h).
#include "PDSListaDeGolpes.h"

#include "PDSIds.h"
#include "PDSTextosDaTela.h"

#include <algorithm>

namespace PDS
{
namespace Regras
{

namespace
{
const char* const Pecas[] = {"soco", "chute", "especial", "defender", "pular", "agarrar", "furia",
                             "frente", "tras", "direcao", "mira", "segurar", "correr"};

bool PecaConhecida(const std::string& Peca)
{
    for (const char* P : Pecas)
        if (Peca == P) return true;
    return false;
}

bool LerGrupo(const std::string& Texto, EGrupoDaLista& Grupo)
{
    if (Texto == "basicos") Grupo = EGrupoDaLista::Basicos;
    else if (Texto == "agarrao") Grupo = EGrupoDaLista::Agarrao;
    else if (Texto == "juntos") Grupo = EGrupoDaLista::Juntos;
    else return false;
    return true;
}

std::vector<std::string> Partir(const std::string& Texto, char Separador)
{
    std::vector<std::string> Partes;
    std::string Atual;
    for (const char C : Texto)
    {
        if (C == Separador)
        {
            Partes.push_back(Atual);
            Atual.clear();
        }
        else
        {
            Atual += C;
        }
    }
    Partes.push_back(Atual);
    return Partes;
}
} // namespace

bool PassosDoComando(const std::string& Comando, std::vector<std::vector<std::string>>& Passos)
{
    Passos.clear();
    if (Comando.empty()) return true;
    for (const std::string& Passo : Partir(Comando, ' '))
    {
        std::vector<std::string> Juntas = Partir(Passo, '+');
        for (const std::string& Peca : Juntas)
        {
            if (!PecaConhecida(Peca))
            {
                Passos.clear();
                return false;
            }
        }
        Passos.push_back(Juntas);
    }
    return true;
}

std::vector<FLinhaDaLista> LerListaDeGolpes(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FLinhaDaLista> Todas;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FLinhaDaLista L;
        bool GrupoOk = true;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            if (Coluna == "Lutador") L.Lutador = V;
            else if (Coluna == "Grupo") GrupoOk = LerGrupo(V, L.Grupo);
            else if (Coluna == "Nome") L.Nome = V;
            else if (Coluna == "Comando") L.Comando = V;
            else if (Coluna == "Descricao") L.Descricao = V;
        }
        std::vector<std::vector<std::string>> Passos;
        std::string Problema;
        if (L.Lutador.empty() || L.Nome.empty() || L.Descricao.empty()) Problema = "falta lutador, nome ou descrição";
        else if (!GrupoOk) Problema = "grupo desconhecido (basicos, agarrao ou juntos): " + L.Nome;
        else if (!PassosDoComando(L.Comando, Passos)) Problema = "comando com peça desconhecida: " + L.Comando;
        if (!Problema.empty())
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + Problema);
            continue;
        }
        Todas.push_back(L);
    }
    return Todas;
}

// Montado de pedaços: cada pedaço marcado já sai no idioma do jogo (ver PDSTextosDaTela.h). As marcas de botão
// ({mover}...) ficam iguais e são trocadas depois pelo desenho do aparelho.
std::string ComandoComMarcas(const std::string& Comando)
{
    std::vector<std::vector<std::string>> Passos;
    if (!PassosDoComando(Comando, Passos)) return "";
    std::string Saida;
    for (const std::vector<std::string>& Passo : Passos)
    {
        bool bSegurar = false;
        std::string Juntas;
        for (const std::string& Peca : Passo)
        {
            std::string Texto;
            if (Peca == "segurar") { bSegurar = true; continue; }
            if (Peca == "soco" || Peca == "chute" || Peca == "pular" || Peca == "agarrar" || Peca == "furia") Texto = "{" + Peca + "}";
            else if (Peca == "especial") Texto = "{poder}";
            else if (Peca == "defender") Texto = "{defesa}";
            else if (Peca == "frente") Texto = TextoDaTela(PDS_TX("{mover} para a frente"));
            else if (Peca == "tras") Texto = TextoDaTela(PDS_TX("{mover} para trás"));
            else if (Peca == "direcao") Texto = "{mover}";
            else if (Peca == "mira") Texto = "{direcional}";
            else if (Peca == "correr") Texto = TextoDaTela(PDS_TX("correndo"));
            if (!Juntas.empty()) Juntas += " + ";
            Juntas += Texto;
        }
        if (bSegurar)
        {
            const std::string Segure = TextoDaTela(PDS_TX("segure"));
            Juntas = Juntas.empty() ? Segure : Segure + " " + Juntas;
        }
        if (!Saida.empty()) Saida += ", ";
        Saida += Juntas;
    }
    return Saida;
}

std::string TextoDoComandoDoPoder(EComandoDoPoder Comando)
{
    switch (Comando)
    {
    case EComandoDoPoder::Parado: return "especial";
    case EComandoDoPoder::Frente: return "frente+especial";
    case EComandoDoPoder::Tras: return "tras+especial";
    }
    return "especial";
}

std::string TextoDoComandoDaFinalizacao(EComandoDeFinalizacao Comando)
{
    switch (Comando)
    {
    case EComandoDeFinalizacao::Agarrar: return "agarrar";
    case EComandoDeFinalizacao::Frente: return "frente+agarrar";
    case EComandoDeFinalizacao::Tras: return "tras+agarrar";
    case EComandoDeFinalizacao::Especial: return "especial";
    }
    return "agarrar";
}

std::vector<FEntradaDaLista> MontarListaDeGolpes(const std::vector<FLinhaDaLista>& Linhas,
                                                 const std::vector<FPoder>& Poderes,
                                                 const std::vector<FGolpe>& Golpes,
                                                 const std::vector<FFinalizacao>& Finalizacoes,
                                                 const std::string& Lutador, int Fase)
{
    std::vector<FEntradaDaLista> Lista;
    auto DaTabela = [&](EGrupoDaLista Grupo)
    {
        for (const FLinhaDaLista& L : Linhas)
        {
            if (L.Grupo != Grupo || (L.Lutador != "todos" && !MesmoId(L.Lutador, Lutador))) continue;
            FEntradaDaLista E;
            E.Grupo = Grupo;
            E.Nome = L.Nome;
            E.Comando = L.Comando;
            E.Descricao = L.Descricao;
            Lista.push_back(E);
        }
    };
    DaTabela(EGrupoDaLista::Basicos);
    DaTabela(EGrupoDaLista::Agarrao);

    for (const FPoder& P : Poderes)
    {
        if (!MesmoId(P.Lutador, Lutador)) continue;
        FEntradaDaLista E;
        E.Grupo = EGrupoDaLista::Poderes;
        E.Comando = TextoDoComandoDoPoder(P.Comando);
        E.Capitulo = P.Capitulo;
        E.Liberado = PoderLiberado(P, Fase);
        const FGolpe* Golpe = AcharGolpe(Golpes, P.Chave);
        E.Nome = Golpe && !Golpe->Nome.empty() ? Golpe->Nome : P.Golpe;
        if (Golpe && Golpe->Chi > 0) E.Descricao = TrocarNumero(TextoDaTela(PDS_TX("Custa {n} de chi.")), static_cast<int>(Golpe->Chi));
        Lista.push_back(E);
    }

    for (const FFinalizacao& F : Finalizacoes)
    {
        if (F.Lugar.empty() ? !MesmoId(F.Lutador, Lutador) : (F.Lutador != "todos" && !MesmoId(F.Lutador, Lutador))) continue;
        FEntradaDaLista E;
        E.Grupo = EGrupoDaLista::Finalizacoes;
        E.Nome = F.Nome;
        E.Comando = TextoDoComandoDaFinalizacao(F.Comando);
        // As frases montadas aqui já saem no idioma do jogo; a descrição vem da tabela, já traduzida.
        E.Descricao = TextoDaTela(PDS_TX("No inimigo tonto.")) + " " + F.Descricao;
        if (F.Chi > 0) E.Descricao += " " + TrocarNumero(TextoDaTela(PDS_TX("Custa {n} de chi.")), F.Chi);
        if (F.NoChefe) E.Descricao += " " + TextoDaTela(PDS_TX("Vale também no chefe."));
        Lista.push_back(E);
    }

    DaTabela(EGrupoDaLista::Juntos);
    return Lista;
}

} // namespace Regras
} // namespace PDS
