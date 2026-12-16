// PUNHOS DE SHAOLIN — estatísticas (ver PDSEstatisticas.h).
#include "PDSEstatisticas.h"

#include <algorithm>

namespace PDS
{
namespace Regras
{

namespace
{
std::string DoisDigitos(long long N)
{
    return (N < 10 ? "0" : "") + std::to_string(N);
}
}

std::string TextoDoTempo(long long Segundos)
{
    Segundos = std::max(0LL, Segundos);
    if (Segundos < 60) return std::to_string(Segundos) + " s";
    const long long Minutos = Segundos / 60;
    if (Minutos < 60) return std::to_string(Minutos) + " min";
    return std::to_string(Minutos / 60) + " h " + DoisDigitos(Minutos % 60) + " min";
}

std::string TextoDoRelogio(long long Milissegundos)
{
    Milissegundos = std::max(0LL, Milissegundos);
    const long long Centesimos = (Milissegundos / 10) % 100;
    const long long Segundos = (Milissegundos / 1000) % 60;
    const long long Minutos = (Milissegundos / 60000) % 60;
    const long long Horas = Milissegundos / 3600000;
    const std::string Resto = DoisDigitos(Segundos) + "." + DoisDigitos(Centesimos);
    if (Horas > 0) return std::to_string(Horas) + ":" + DoisDigitos(Minutos) + ":" + Resto;
    return std::to_string(Minutos) + ":" + Resto;
}

std::string TextoDoNumero(long long Numero)
{
    const bool Negativo = Numero < 0;
    // Pelo texto, para não estourar no menor long long.
    std::string Digitos = std::to_string(Numero);
    if (Negativo) Digitos.erase(0, 1);
    std::string Saida;
    for (size_t i = 0; i < Digitos.size(); ++i)
    {
        if (i > 0 && (Digitos.size() - i) % 3 == 0) Saida += '.';
        Saida += Digitos[i];
    }
    return Negativo ? "-" + Saida : Saida;
}

std::vector<FLinhaDeEstatistica> LinhasDasEstatisticas(const FProgresso& P, const FTotaisDasTabelas& Totais)
{
    const FEstatisticas& E = P.Estatisticas;
    auto De = [](long long Parte, long long Todo) { return std::to_string(Parte) + " de " + std::to_string(Todo); };
    std::vector<FLinhaDeEstatistica> L;
    L.push_back({"Jornada", "Tempo jogado", TextoDoTempo(E.TempoJogado)});
    L.push_back({"Jornada", "Partidas", TextoDoNumero(E.Partidas)});
    L.push_back({"Jornada", "Fases concluídas", TextoDoNumero(E.FasesConcluidas)});
    L.push_back({"Jornada", "História vencida", TextoDoNumero(E.Vitorias) + (E.Vitorias == 1 ? " vez" : " vezes")});
    L.push_back({"Jornada", "Recorde de pontos", TextoDoNumero(P.Recorde)});
    L.push_back({"Combate", "Inimigos derrotados", TextoDoNumero(E.Inimigos)});
    L.push_back({"Combate", "Finalizações", TextoDoNumero(E.Finalizacoes)});
    L.push_back({"Combate", "Maior combo", TextoDoNumero(E.MaiorCombo)});
    L.push_back({"Combate", "Itens pegos", TextoDoNumero(E.Itens)});
    L.push_back({"Combate", "Quedas", TextoDoNumero(E.Mortes)});
    L.push_back({"Coleção", "Conquistas", De(static_cast<long long>(P.Conquistas.Ganhas.size()), Totais.Conquistas)});
    L.push_back({"Coleção", "Bestiário", De(Totais.FichasReveladas, Totais.Fichas)});
    L.push_back({"Coleção", "Medalhas de ouro", TextoDoNumero(MedalhasDe(P.RecordesDasFases, EMedalha::Ouro))});
    L.push_back({"Coleção", "Desafios de combo", TextoDoNumero(static_cast<long long>(P.Desafios.Ids.size()))});
    // "—" para o que nunca se jogou; quem caiu na primeira onda com pontos tem "0 ondas, 1.200 pontos".
    const FRecordeDaSobrevivencia& S = P.Sobrevivencia;
    L.push_back({"Arenas", "Sobrevivência", S.Onda == 0 && S.Pontos == 0 ? std::string("—")
        : TextoDoNumero(S.Onda) + (S.Onda == 1 ? " onda, " : " ondas, ") + TextoDoNumero(S.Pontos) + " pontos"});
    const long long Dias = P.DesafioDoDia.DiasJogados;
    L.push_back({"Arenas", "Desafio do dia", Dias == 0 ? std::string("—")
        : TextoDoNumero(Dias) + (Dias == 1 ? " dia" : " dias")});
    L.push_back({"Arenas", "Desafio dos Quatro", P.Quatro.MelhorTempo > 0 ? TextoDoRelogio(P.Quatro.MelhorTempo)
        : P.Quatro.MaisLonge > 0 ? De(P.Quatro.MaisLonge, ChefesDoDesafio) + " chefes" : std::string("—")});
    return L;
}

} // namespace Regras
} // namespace PDS
