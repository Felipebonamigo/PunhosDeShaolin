// PUNHOS DE SHAOLIN — a tela de resultado no fim da fase (ver PDSResultado.h).
#include "PDSResultado.h"

namespace PDS
{
namespace Regras
{

bool ValorDaFicha(const FFichaDaFase& Ficha, const std::string& Medida, double& Saida)
{
    if (Medida == "pontos") Saida = static_cast<double>(Ficha.Pontos);
    else if (Medida == "inimigos") Saida = Ficha.Inimigos;
    else if (Medida == "finalizacoes") Saida = Ficha.Finalizacoes;
    else if (Medida == "maiorCombo") Saida = Ficha.MaiorCombo;
    else if (Medida == "notaMaxima") Saida = Ficha.NotaMaxima;
    else if (Medida == "danoLevado") Saida = Ficha.DanoLevado;
    else if (Medida == "quedas") Saida = Ficha.Quedas;
    else if (Medida == "levantou") Saida = Ficha.Levantou;
    else if (Medida == "esquivasPerfeitas") Saida = Ficha.EsquivasPerfeitas;
    else if (Medida == "armadilhas") Saida = Ficha.Armadilhas;
    else if (Medida == "duplas") Saida = Ficha.Duplas;
    else if (Medida == "aparos") Saida = Ficha.Aparos;
    else return false;
    return true;
}

std::vector<FDestaque> LerDestaques(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FDestaque> Todos;
    const FFichaDaFase Vazia;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FDestaque D;
        bool Ok = true;
        std::string Problema;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            if (Coluna == "Id") D.Id = V;
            else if (Coluna == "Nome") D.Nome = V;
            else if (Coluna == "Descricao") D.Descricao = V;
            else if (Coluna == "Medida") D.Medida = V;
            else if (Coluna == "Sentido")
            {
                if (V == "maior") D.Maior = true;
                else if (V == "menor") D.Maior = false;
                else { Ok = false; Problema = "sentido desconhecido: " + V; }
            }
            else if (Coluna == "Limite")
            {
                float Numero = 0;
                Ok = LerNumeroDoCsv(V, Numero) && Ok;
                D.Limite = Numero;
            }
        }
        double Teste = 0;
        if (Ok && (D.Id.empty() || D.Nome.empty())) { Ok = false; Problema = "sem id ou sem nome"; }
        if (Ok && !ValorDaFicha(Vazia, D.Medida, Teste)) { Ok = false; Problema = "medida desconhecida: " + D.Medida; }
        for (const FDestaque& Outro : Todos)
        {
            if (Ok && Outro.Id == D.Id) { Ok = false; Problema = "destaque repetido: " + D.Id; }
        }
        if (!Ok)
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + (Problema.empty() ? std::string("número ilegível") : Problema));
            continue;
        }
        Todos.push_back(D);
    }
    return Todos;
}

std::vector<FDestaqueGanho> DistribuirDestaques(const std::vector<FDestaque>& Destaques, const std::vector<FFichaDaFase>& Fichas)
{
    std::vector<FDestaqueGanho> Ganhos;
    if (Fichas.size() < 2) return Ganhos;
    std::vector<bool> JaGanhou(Fichas.size(), false);
    for (const FDestaque& D : Destaques)
    {
        int Melhor = -1;
        double ValorMelhor = 0;
        bool Empate = false;
        for (size_t i = 0; i < Fichas.size(); ++i)
        {
            double Valor = 0;
            if (!ValorDaFicha(Fichas[i], D.Medida, Valor)) { Melhor = -1; break; }
            const bool MelhorQue = D.Maior ? Valor > ValorMelhor : Valor < ValorMelhor;
            if (Melhor < 0 || MelhorQue)
            {
                Melhor = static_cast<int>(i);
                ValorMelhor = Valor;
                Empate = false;
            }
            else if (Valor == ValorMelhor)
            {
                Empate = true;
            }
        }
        if (Melhor < 0 || Empate || JaGanhou[static_cast<size_t>(Melhor)]) continue;
        const bool PassouDoLimite = D.Maior ? ValorMelhor >= D.Limite : ValorMelhor <= D.Limite;
        if (!PassouDoLimite) continue;
        JaGanhou[static_cast<size_t>(Melhor)] = true;
        Ganhos.push_back({Fichas[static_cast<size_t>(Melhor)].Jogador, D.Id, ValorMelhor});
    }
    return Ganhos;
}

FTelaDeResultado ComecarResultado(unsigned Presentes)
{
    FTelaDeResultado Tela;
    Tela.Presentes = Presentes;
    return Tela;
}

bool ConfirmarNoResultado(FTelaDeResultado& Tela, int Jogador)
{
    if (Jogador < 0 || Jogador >= 32 || Tela.Tempo < MinimoNoResultado) return false;
    const unsigned Bit = 1u << Jogador;
    if (!(Tela.Presentes & Bit) || (Tela.Prontos & Bit)) return false;
    Tela.Prontos |= Bit;
    return true;
}

bool AvancarResultado(FTelaDeResultado& Tela, float Dt)
{
    Tela.Tempo += Dt;
    if (Tela.Tempo >= MaximoNoResultado) return true;
    return Tela.Presentes != 0 && (Tela.Prontos & Tela.Presentes) == Tela.Presentes;
}

bool EstaPronto(const FTelaDeResultado& Tela, int Jogador)
{
    return Jogador >= 0 && Jogador < 32 && (Tela.Prontos & (1u << Jogador)) != 0;
}

} // namespace Regras
} // namespace PDS
