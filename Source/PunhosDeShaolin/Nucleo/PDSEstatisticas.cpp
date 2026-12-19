// PUNHOS DE SHAOLIN — estatísticas (ver PDSEstatisticas.h).
#include "PDSEstatisticas.h"

#include "PDSTextosDaTela.h"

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
    // Montado: já sai no idioma do jogo (ver PDSTextosDaTela.h).
    if (Segundos < 60) return TrocarNumero(TextoDaTela(PDS_TX("{n} s")), Segundos);
    const long long Minutos = Segundos / 60;
    if (Minutos < 60) return TrocarNumero(TextoDaTela(PDS_TX("{n} min")), Minutos);
    return TrocarMarca(TrocarNumero(TextoDaTela(PDS_TX("{n} h {m} min")), Minutos / 60), "{m}", DoisDigitos(Minutos % 60));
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
    // Os rótulos e os grupos são textos inteiros: a ponte os traduz (PDSTextoDaTela). Os valores são montados aqui e
    // já saem no idioma do jogo (ver PDSTextosDaTela.h).
    auto ComNumero = [](const char* Modelo, long long Numero)
    {
        return TrocarMarca(TextoDaTela(Modelo), "{n}", TextoDoNumero(Numero));
    };
    auto De = [](const char* Modelo, long long Parte, long long Todo)
    {
        return TrocarMarca(TrocarNumero(TextoDaTela(Modelo), Parte), "{total}", std::to_string(Todo));
    };
    std::vector<FLinhaDeEstatistica> L;
    L.push_back({PDS_TX("Jornada"), PDS_TX("Tempo jogado"), TextoDoTempo(E.TempoJogado)});
    L.push_back({PDS_TX("Jornada"), PDS_TX("Partidas"), TextoDoNumero(E.Partidas)});
    L.push_back({PDS_TX("Jornada"), PDS_TX("Fases concluídas"), TextoDoNumero(E.FasesConcluidas)});
    L.push_back({PDS_TX("Jornada"), PDS_TX("História vencida"),
                 ComNumero(E.Vitorias == 1 ? PDS_TX("{n} vez") : PDS_TX("{n} vezes"), E.Vitorias)});
    L.push_back({PDS_TX("Jornada"), PDS_TX("Recorde de pontos"), TextoDoNumero(P.Recorde)});
    L.push_back({PDS_TX("Combate"), PDS_TX("Inimigos derrotados"), TextoDoNumero(E.Inimigos)});
    L.push_back({PDS_TX("Combate"), PDS_TX("Finalizações"), TextoDoNumero(E.Finalizacoes)});
    L.push_back({PDS_TX("Combate"), PDS_TX("Maior combo"), TextoDoNumero(E.MaiorCombo)});
    L.push_back({PDS_TX("Combate"), PDS_TX("Itens pegos"), TextoDoNumero(E.Itens)});
    L.push_back({PDS_TX("Combate"), PDS_TX("Quedas"), TextoDoNumero(E.Mortes)});
    L.push_back({PDS_TX("Coleção"), PDS_TX("Conquistas"),
                 De(PDS_TX("{n} de {total}"), static_cast<long long>(P.Conquistas.Ganhas.size()), Totais.Conquistas)});
    L.push_back({PDS_TX("Coleção"), PDS_TX("Bestiário"), De(PDS_TX("{n} de {total}"), Totais.FichasReveladas, Totais.Fichas)});
    L.push_back({PDS_TX("Coleção"), PDS_TX("Medalhas de ouro"),
                 TextoDoNumero(MedalhasDe(P.RecordesDasFases, EMedalha::Ouro))});
    L.push_back({PDS_TX("Coleção"), PDS_TX("Desafios de combo"),
                 TextoDoNumero(static_cast<long long>(P.Desafios.Ids.size()))});
    // "—" para o que nunca se jogou; quem caiu na primeira onda com pontos tem "0 ondas, 1.200 pontos".
    const FRecordeDaSobrevivencia& S = P.Sobrevivencia;
    L.push_back({PDS_TX("Arenas"), PDS_TX("Sobrevivência"), S.Onda == 0 && S.Pontos == 0 ? std::string("—")
        : TrocarMarca(ComNumero(S.Onda == 1 ? PDS_TX("{n} onda, {pontos} pontos") : PDS_TX("{n} ondas, {pontos} pontos"), S.Onda),
                      "{pontos}", TextoDoNumero(S.Pontos))});
    const long long Dias = P.DesafioDoDia.DiasJogados;
    L.push_back({PDS_TX("Arenas"), PDS_TX("Desafio do dia"), Dias == 0 ? std::string("—")
        : ComNumero(Dias == 1 ? PDS_TX("{n} dia") : PDS_TX("{n} dias"), Dias)});
    L.push_back({PDS_TX("Arenas"), PDS_TX("Desafio dos Quatro"), P.Quatro.MelhorTempo > 0 ? TextoDoRelogio(P.Quatro.MelhorTempo)
        : P.Quatro.MaisLonge > 0 ? De(PDS_TX("{n} de {total} chefes"), P.Quatro.MaisLonge, ChefesDoDesafio) : std::string("—")});
    return L;
}

} // namespace Regras
} // namespace PDS
