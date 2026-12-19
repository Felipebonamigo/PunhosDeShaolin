// PUNHOS DE SHAOLIN — progresso e escolha. Ver PDSProgresso.h.
#include "PDSProgresso.h"

#include "PDSDesafioDosQuatro.h"
#include "PDSTextosDaTela.h"

#include <algorithm>
#include <cstdlib>

namespace PDS
{
namespace Regras
{

namespace
{
bool LerInteiro(const std::string& Texto, long long& Saida)
{
    if (Texto.empty()) return false;
    char* Fim = nullptr;
    const long long Valor = std::strtoll(Texto.c_str(), &Fim, 10);
    if (*Fim != '\0') return false;
    Saida = Valor;
    return true;
}

bool LerFracao(const std::string& Texto, float& Saida)
{
    float Valor = 0;
    if (Texto.empty() || !LerNumeroDoCsv(Texto, Valor) || Valor != Valor) return false;   // NaN não passa
    Saida = std::min(1.f, std::max(0.f, Valor));
    return true;
}

void LerSimNao(const std::string& Texto, bool& Saida)
{
    if (Texto == "sim") Saida = true;
    else if (Texto == "nao") Saida = false;
}

void Contador(const std::string& Texto, long long& Saida)
{
    long long Valor = 0;
    if (LerInteiro(Texto, Valor) && Valor >= 0) Saida = Valor;
}

const char* NomeDoNivel(ENivelDeDificuldade N)
{
    switch (N)
    {
    case ENivelDeDificuldade::Facil: return "facil";
    case ENivelDeDificuldade::Dificil: return "dificil";
    case ENivelDeDificuldade::Normal: break;
    }
    return "normal";
}
} // namespace

FProgresso LerProgresso(const std::string& Texto)
{
    FProgresso P;
    // Progresso de antes da fase da volta: o "Continuar" seguia a fase do Mestre (na volta dele) ou a mais longe.
    bool LeuFaseDaVolta = false;
    int FaseDoMestreAntiga = 0;
    size_t Inicio = 0;
    while (Inicio < Texto.size())
    {
        size_t Fim = Texto.find('\n', Inicio);
        if (Fim == std::string::npos) Fim = Texto.size();
        std::string Linha = Texto.substr(Inicio, Fim - Inicio);
        Inicio = Fim + 1;
        if (!Linha.empty() && Linha.back() == '\r') Linha.pop_back();
        const size_t Igual = Linha.find('=');
        if (Linha.empty() || Linha[0] == '#' || Igual == std::string::npos) continue;
        const std::string Chave = Linha.substr(0, Igual);
        const std::string V = Linha.substr(Igual + 1);
        long long Numero = 0;

        if (Chave == "fase") { if (LerInteiro(V, Numero)) P.FaseAlcancada = static_cast<int>(std::min<long long>(UltimaFase, std::max<long long>(1, Numero))); }
        else if (Chave == "recorde") Contador(V, P.Recorde);
        else if (Chave == "dificuldade")
        {
            if (V == "facil") P.Dificuldade = ENivelDeDificuldade::Facil;
            else if (V == "dificil") P.Dificuldade = ENivelDeDificuldade::Dificil;
            else if (V == "normal") P.Dificuldade = ENivelDeDificuldade::Normal;
        }
        else if (Chave == "caminhoDoMestre") LerSimNao(V, P.CaminhoDoMestre);
        else if (Chave == "faseDaVolta")
        {
            if (LerInteiro(V, Numero))
            {
                P.FaseDaVolta = static_cast<int>(std::min<long long>(UltimaFase, std::max<long long>(0, Numero)));
                LeuFaseDaVolta = true;
            }
        }
        else if (Chave == "faseDoMestre") { if (LerInteiro(V, Numero)) FaseDoMestreAntiga = static_cast<int>(std::min<long long>(UltimaFase, std::max<long long>(1, Numero))); }
        else if (Chave == "musica") LerFracao(V, P.Opcoes.Musica);
        else if (Chave == "efeitos") LerFracao(V, P.Opcoes.Efeitos);
        else if (Chave == "tremor") LerSimNao(V, P.Opcoes.Tremor);
        else if (Chave == "telaCheia") LerSimNao(V, P.Opcoes.TelaCheia);
        else if (Chave == "sangue") LerSimNao(V, P.Opcoes.Sangue);
        else if (Chave == "dicas") LerSimNao(V, P.Opcoes.Dicas);
        else if (Chave == "tamanhoDoTexto") { float Escala = 1.f; if (!V.empty() && LerNumeroDoCsv(V, Escala)) P.Opcoes.TamanhoDoTexto = LimitarTamanhoDoTexto(Escala); }
        else if (Chave == "paleta") { if (V == "daltonismo") P.Opcoes.Paleta = EPaletaDosJogadores::Daltonismo; else if (V == "padrao") P.Opcoes.Paleta = EPaletaDosJogadores::Padrao; }
        else if (Chave == "claroes") LerSimNao(V, P.Opcoes.Claroes);
        else if (Chave == "cameraLenta") LerSimNao(V, P.Opcoes.CameraLenta);
        else if (Chave == "vibracao") LerFracao(V, P.Opcoes.Vibracao);
        else if (Chave == "legendasDeSom") LerSimNao(V, P.Opcoes.LegendasDeSom);
        else if (Chave == "qualidade") { if (V == "media") P.Opcoes.Qualidade = EQualidade::Media; else if (V == "alta") P.Opcoes.Qualidade = EQualidade::Alta; }
        else if (Chave == "inimigos") Contador(V, P.Estatisticas.Inimigos);
        else if (Chave == "finalizacoes") Contador(V, P.Estatisticas.Finalizacoes);
        else if (Chave == "maiorCombo") Contador(V, P.Estatisticas.MaiorCombo);
        else if (Chave == "itens") Contador(V, P.Estatisticas.Itens);
        else if (Chave == "mortes") Contador(V, P.Estatisticas.Mortes);
        else if (Chave == "tempoJogado") Contador(V, P.Estatisticas.TempoJogado);
        else if (Chave == "fasesConcluidas") Contador(V, P.Estatisticas.FasesConcluidas);
        else if (Chave == "vitorias") Contador(V, P.Estatisticas.Vitorias);
        else if (Chave == "partidas") Contador(V, P.Estatisticas.Partidas);
        else if (LerLinhaDasConquistas(P.Conquistas, Chave, V)) {}
        else if (LerLinhaDasDicas(P.DicasVistas, Chave, V)) {}
        else if (LerLinhaDaSobrevivencia(P.Sobrevivencia, Chave, V)) {}
        else if (LerLinhaDosDesafios(P.Desafios, Chave, V)) {}
        else if (LerLinhaDasTeclas(P.Teclas, Chave, V)) {}
        else if (LerLinhaDoPlacar(P.Placar, Chave, V)) {}
        else if (LerLinhaDoDesafioDoDia(P.DesafioDoDia, Chave, V)) {}
        else if (LerLinhaDasMedalhas(P.RecordesDasFases, Chave, V)) {}
        else if (LerLinhaDoBestiario(P.Bestiario, Chave, V)) {}
        else if (LerLinhaDasReliquias(P.Reliquias, Chave, V)) {}
        else if (LerLinhaDoDesafioDosQuatro(P.Quatro, Chave, V)) {}
        else LerLinhaDoCaminho(P.Caminho, Chave, V);
    }
    if (!LeuFaseDaVolta)
    {
        P.FaseDaVolta = P.CaminhoDoMestre && FaseDoMestreAntiga > 0 ? FaseDoMestreAntiga : P.FaseAlcancada;
    }
    P.Versao = VersaoDoProgresso;
    return P;
}

std::string EscreverProgresso(const FProgresso& P)
{
    auto SimNao = [](bool B) { return std::string(B ? "sim" : "nao"); };
    auto Fracao = [](float F) { return std::to_string(static_cast<int>(F * 100.f + 0.5f) / 100.0).substr(0, 4); };
    std::string T = "# Punhos de Shaolin: progresso. Pode editar; o que estiver errado volta ao padrão.\n";
    T += "versao=" + std::to_string(P.Versao) + "\n";
    T += "fase=" + std::to_string(P.FaseAlcancada) + "\n";
    T += "recorde=" + std::to_string(P.Recorde) + "\n";
    T += std::string("dificuldade=") + NomeDoNivel(P.Dificuldade) + "\n";
    if (P.CaminhoDoMestre) T += "caminhoDoMestre=sim\n";
    T += "faseDaVolta=" + std::to_string(P.FaseDaVolta) + "\n";
    T += "musica=" + Fracao(P.Opcoes.Musica) + "\n";
    T += "efeitos=" + Fracao(P.Opcoes.Efeitos) + "\n";
    T += "tremor=" + SimNao(P.Opcoes.Tremor) + "\n";
    T += "telaCheia=" + SimNao(P.Opcoes.TelaCheia) + "\n";
    T += "sangue=" + SimNao(P.Opcoes.Sangue) + "\n";
    T += "dicas=" + SimNao(P.Opcoes.Dicas) + "\n";
    T += "tamanhoDoTexto=" + Fracao(P.Opcoes.TamanhoDoTexto) + "\n";
    T += std::string("paleta=") + (P.Opcoes.Paleta == EPaletaDosJogadores::Daltonismo ? "daltonismo" : "padrao") + "\n";
    T += "claroes=" + SimNao(P.Opcoes.Claroes) + "\n";
    T += "cameraLenta=" + SimNao(P.Opcoes.CameraLenta) + "\n";
    T += "vibracao=" + Fracao(P.Opcoes.Vibracao) + "\n";
    T += "legendasDeSom=" + SimNao(P.Opcoes.LegendasDeSom) + "\n";
    T += std::string("qualidade=") + (P.Opcoes.Qualidade == EQualidade::Media ? "media" : "alta") + "\n";
    const FEstatisticas& E = P.Estatisticas;
    T += "inimigos=" + std::to_string(E.Inimigos) + "\n";
    T += "finalizacoes=" + std::to_string(E.Finalizacoes) + "\n";
    T += "maiorCombo=" + std::to_string(E.MaiorCombo) + "\n";
    T += "itens=" + std::to_string(E.Itens) + "\n";
    T += "mortes=" + std::to_string(E.Mortes) + "\n";
    T += "tempoJogado=" + std::to_string(E.TempoJogado) + "\n";
    T += "fasesConcluidas=" + std::to_string(E.FasesConcluidas) + "\n";
    T += "vitorias=" + std::to_string(E.Vitorias) + "\n";
    T += "partidas=" + std::to_string(E.Partidas) + "\n";
    T += EscreverCaminho(P.Caminho);
    T += EscreverConquistas(P.Conquistas);
    T += EscreverDicas(P.DicasVistas);
    T += EscreverSobrevivencia(P.Sobrevivencia);
    T += EscreverDesafios(P.Desafios);
    T += EscreverTeclas(P.Teclas);
    T += EscreverPlacar(P.Placar);
    T += EscreverDesafioDoDia(P.DesafioDoDia);
    T += EscreverMedalhas(P.RecordesDasFases);
    T += EscreverBestiario(P.Bestiario);
    T += EscreverReliquias(P.Reliquias);
    T += EscreverDesafioDosQuatro(P.Quatro);
    T += "fim=1\n";
    return T;
}

bool ProgressoInteiro(const std::string& Texto)
{
    size_t Fim = Texto.find_last_not_of("\r\n");
    if (Fim == std::string::npos) return false;
    const size_t Inicio = Texto.find_last_of('\n', Fim);
    const size_t Comeco = Inicio == std::string::npos ? 0 : Inicio + 1;
    return Texto.compare(Comeco, Fim + 1 - Comeco, "fim=1") == 0;
}

FMedidasFixas MedidasDoProgresso(const FProgresso& Progresso)
{
    const FEstatisticas& E = Progresso.Estatisticas;
    return {
        {"inimigos", E.Inimigos}, {"finalizacoes", E.Finalizacoes}, {"maiorCombo", E.MaiorCombo}, {"itens", E.Itens},
        {"fasesConcluidas", E.FasesConcluidas}, {"vitorias", E.Vitorias}, {"partidas", E.Partidas},
        {"finalizados", Progresso.Caminho.Finalizados}, {"poupados", Progresso.Caminho.Poupados},
        {"sobrevivencia.onda", Progresso.Sobrevivencia.Onda},
        {"desafios", static_cast<long long>(Progresso.Desafios.Ids.size())},
        {"diasDeDesafio", Progresso.DesafioDoDia.DiasJogados},
        {"medalhasDeOuro", static_cast<long long>(MedalhasDe(Progresso.RecordesDasFases, EMedalha::Ouro))},
        {"tiposDerrotados", static_cast<long long>(Progresso.Bestiario.Tipos.size())},
        {"reliquias", static_cast<long long>(Progresso.Reliquias.Ids.size())},
        {"quatroVencido", Progresso.Quatro.Vitorias},
    };
}

std::vector<std::string> ConferirConquistasDoProgresso(const std::vector<FConquista>& Todas, FProgresso& Progresso)
{
    return ConferirConquistas(Todas, Progresso.Conquistas, MedidasDoProgresso(Progresso));
}

void RegistrarFaseAlcancada(FProgresso& Progresso, int Fase)
{
    Progresso.FaseAlcancada = std::max(Progresso.FaseAlcancada, std::min(UltimaFase, Fase));
    if (Progresso.FaseDaVolta > 0)
        Progresso.FaseDaVolta = std::max(Progresso.FaseDaVolta, std::min(UltimaFase, Fase));
}

void TerminarVolta(FProgresso& Progresso)
{
    Progresso.FaseDaVolta = 0;
}

int FaseParaContinuar(const FProgresso& Progresso)
{
    return Progresso.FaseDaVolta;
}

bool RegistrarRecorde(FProgresso& Progresso, long long Pontos)
{
    if (Pontos <= Progresso.Recorde) return false;
    Progresso.Recorde = Pontos;
    return true;
}

void ComecarHistoria(FProgresso& Progresso)
{
    Progresso.Caminho = FCaminho();
}

void ApagarProgresso(FProgresso& Progresso)
{
    // As opções e os botões trocados são do jogador, não do progresso: ficam.
    const FOpcoes Opcoes = Progresso.Opcoes;
    const FTeclas Teclas = Progresso.Teclas;
    Progresso = FProgresso();
    Progresso.Opcoes = Opcoes;
    Progresso.Teclas = Teclas;
}

FDificuldade DificuldadeDoNivel(ENivelDeDificuldade Nivel)
{
    switch (Nivel)
    {
    case ENivelDeDificuldade::Facil: return FDificuldade::Facil();
    case ENivelDeDificuldade::Dificil: return FDificuldade::Dificil();
    case ENivelDeDificuldade::Normal: break;
    }
    return FDificuldade::Normal();
}

std::vector<EItemDoMenu> ItensDoMenu(const FProgresso& Progresso, EPlataforma Plataforma)
{
    std::vector<EItemDoMenu> Itens;
    const bool Andou = Progresso.FaseAlcancada > 1;
    if (FaseParaContinuar(Progresso) > 1) Itens.push_back(EItemDoMenu::Continuar);
    Itens.push_back(EItemDoMenu::NovoJogo);
    if (Andou) Itens.push_back(EItemDoMenu::EscolherFase);
    Itens.push_back(EItemDoMenu::SalaDeTreino);
    Itens.push_back(EItemDoMenu::Sobrevivencia);
    Itens.push_back(EItemDoMenu::DesafioDoDia);
    if (DesafioDosQuatroLiberado(Progresso.Estatisticas.Vitorias)) Itens.push_back(EItemDoMenu::DesafioDosQuatro);
    Itens.push_back(EItemDoMenu::Conquistas);
    Itens.push_back(EItemDoMenu::Bestiario);
    Itens.push_back(EItemDoMenu::Trajes);
    Itens.push_back(EItemDoMenu::Placar);
    Itens.push_back(EItemDoMenu::Estatisticas);
    Itens.push_back(EItemDoMenu::Opcoes);
    Itens.push_back(EItemDoMenu::Creditos);
    if (Plataforma == EPlataforma::PC) Itens.push_back(EItemDoMenu::Sair);
    return Itens;
}

std::string NomeDoItemDoMenu(EItemDoMenu Item)
{
    switch (Item)
    {
    case EItemDoMenu::NovoJogo: return PDS_TX("Novo jogo");
    case EItemDoMenu::Continuar: return PDS_TX("Continuar");
    case EItemDoMenu::Opcoes: return PDS_TX("Opções");
    case EItemDoMenu::Sair: return PDS_TX("Sair");
    case EItemDoMenu::EscolherFase: return PDS_TX("Escolher fase");
    case EItemDoMenu::Sobrevivencia: return PDS_TX("Sobrevivência");
    case EItemDoMenu::DesafioDoDia: return PDS_TX("Desafio do dia");
    case EItemDoMenu::DesafioDosQuatro: return PDS_TX("Desafio dos Quatro");
    case EItemDoMenu::Conquistas: return PDS_TX("Conquistas");
    case EItemDoMenu::Bestiario: return PDS_TX("Bestiário");
    case EItemDoMenu::Estatisticas: return PDS_TX("Estatísticas");
    case EItemDoMenu::Creditos: return PDS_TX("Créditos");
    case EItemDoMenu::SalaDeTreino: return PDS_TX("Sala de Treino");
    case EItemDoMenu::Placar: return PDS_TX("Placar");
    case EItemDoMenu::Trajes: return PDS_TX("Trajes");
    }
    return "";
}

namespace
{
bool Valido(int Jogador) { return Jogador >= 1 && Jogador <= MaximoDeJogadores; }
} // namespace

void MudarMonge(FEscolha& Escolha, int Jogador, int Passo)
{
    const int Total = static_cast<int>(Escolha.Monges.size());
    if (Total == 0 || !Valido(Jogador)) return;
    const int i = Jogador - 1;
    if (!Escolha.Entrou[i] || Escolha.Confirmou[i]) return;
    Escolha.Monge[i] = ((Escolha.Monge[i] + Passo) % Total + Total) % Total;
    Escolha.Traje[i] = 0;   // outro monge, outra lista de trajes
}

void ConfirmarMonge(FEscolha& Escolha, int Jogador)
{
    if (!Valido(Jogador)) return;
    const int i = Jogador - 1;
    if (Escolha.Entrou[i]) Escolha.Confirmou[i] = true;
}

void EntrarJogador(FEscolha& Escolha, int Jogador)
{
    if (!Valido(Jogador)) return;
    const int i = Jogador - 1;
    if (Escolha.Entrou[i]) return;
    // O monge seguinte ao do jogador anterior que está dentro.
    int Anterior = 0;
    for (int k = i - 1; k >= 0; --k)
        if (Escolha.Entrou[k]) { Anterior = k; break; }
    const int Total = static_cast<int>(Escolha.Monges.size());
    Escolha.Monge[i] = Total > 0 ? (Escolha.Monge[Anterior] + 1) % Total : 0;
    Escolha.Traje[i] = 0;
    Escolha.Aprendiz[i] = false;    // quem entra (na escolha ou no meio da fase) entra sem o modo; liga com o botão
    Escolha.Entrou[i] = true;
    Escolha.Confirmou[i] = false;
}

bool VoltarNaEscolha(FEscolha& Escolha, int Jogador)
{
    if (!Valido(Jogador)) return true;
    const int i = Jogador - 1;
    if (Escolha.Confirmou[i]) { Escolha.Confirmou[i] = false; return true; }
    if (i > 0) { Escolha.Entrou[i] = false; return true; }
    return false;
}

void AlternarAprendiz(FEscolha& Escolha, int Jogador)
{
    if (!Valido(Jogador)) return;
    const int i = Jogador - 1;
    if (Escolha.Entrou[i] && !Escolha.Confirmou[i]) Escolha.Aprendiz[i] = !Escolha.Aprendiz[i];
}

bool EhAprendiz(const FEscolha& Escolha, int Jogador)
{
    return Valido(Jogador) && Escolha.Entrou[Jogador - 1] && Escolha.Aprendiz[Jogador - 1];
}

bool AlternarAprendizNaLuta(FEscolha& Escolha, int Jogador)
{
    if (!Valido(Jogador) || !Escolha.Entrou[Jogador - 1]) return false;
    Escolha.Aprendiz[Jogador - 1] = !Escolha.Aprendiz[Jogador - 1];
    return Escolha.Aprendiz[Jogador - 1];
}

bool ContarQuedaParaAjuda(FOfertaDoAprendiz& Oferta, int Jogador, bool JaEhAprendiz)
{
    if (Jogador < 0 || Jogador >= MaximoDeJogadores) return false;
    if (JaEhAprendiz) return false; // queda com o Aprendiz ligado não conta
    ++Oferta.Quedas[Jogador];
    if (Oferta.Oferecida[Jogador] || Oferta.Quedas[Jogador] < QuedasParaOferecerAprendiz) return false;
    Oferta.Oferecida[Jogador] = true;
    return true;
}

bool EscolhaPronta(const FEscolha& Escolha)
{
    for (int i = 0; i < MaximoDeJogadores; ++i)
        if (Escolha.Entrou[i] && !Escolha.Confirmou[i]) return false;
    return Escolha.Entrou[0];
}

int JogadoresNaEscolha(const FEscolha& Escolha)
{
    int N = 0;
    for (bool Dentro : Escolha.Entrou) N += Dentro ? 1 : 0;
    return N;
}

std::string MongeDoJogador(const FEscolha& Escolha, int Jogador)
{
    if (!Valido(Jogador) || !Escolha.Entrou[Jogador - 1]) return std::string();
    const int Indice = Escolha.Monge[Jogador - 1];
    if (Indice < 0 || Indice >= static_cast<int>(Escolha.Monges.size())) return std::string();
    return Escolha.Monges[static_cast<size_t>(Indice)];
}

FDistribuicao DistribuirControlesNoConsole(const std::vector<bool>& ComControle, int Jogadores)
{
    Jogadores = std::max(1, std::min(MaximoDeJogadores, Jogadores));
    FDistribuicao D;
    D.Jogadores.resize(static_cast<size_t>(Jogadores));
    for (int i = 0; i < Jogadores; ++i)
    {
        FControleDoJogador& J = D.Jogadores[static_cast<size_t>(i)];
        if (static_cast<size_t>(i) < ComControle.size() && ComControle[static_cast<size_t>(i)]) J.Controle = i;
        J.Pode = J.Controle >= 0;
    }
    return D;
}

FDistribuicao DistribuirControles(int Controles, int Jogadores, EArranjoDosControles Arranjo)
{
    Controles = std::max(0, Controles);
    Jogadores = std::max(1, std::min(MaximoDeJogadores, Jogadores));
    FDistribuicao D;
    D.Jogadores.resize(static_cast<size_t>(Jogadores));
    if (Arranjo == EArranjoDosControles::Dividido)
    {
        // O teclado dividido vale mesmo com o 1 sozinho: o WASD fica livre para o 2 entrar (J). Um controle ligado
        // depois, com os dois no teclado, espera a próxima partida.
        D.Jogadores[0].Teclado = ETeclado::Setas;
        if (Jogadores >= 2) D.Jogadores[1].Teclado = ETeclado::Wasd;
    }
    else
    {
        D.ControlesDepoisDoTeclado = Arranjo == EArranjoDosControles::TecladoSozinho;
        D.Jogadores[0].Teclado = ETeclado::Inteiro;
        const int Desvio = D.ControlesDepoisDoTeclado ? 1 : 0;
        for (int i = 0; i < Jogadores; ++i)
        {
            const int Controle = i - Desvio;
            if (Controle >= 0 && Controle < Controles) D.Jogadores[static_cast<size_t>(i)].Controle = Controle;
        }
    }
    for (FControleDoJogador& J : D.Jogadores)
        J.Pode = J.Teclado != ETeclado::Nenhum || J.Controle >= 0;
    return D;
}

EArranjoDosControles ArranjoDosControles(int Controles, int Dentro, EArranjoDosControles Antes, bool NovatoNoControleZero)
{
    if (Dentro >= 2) return Antes;
    if (Controles <= 0) return EArranjoDosControles::Dividido;
    return NovatoNoControleZero && Dentro == 1 ? EArranjoDosControles::TecladoSozinho : EArranjoDosControles::ControleNoUm;
}

int JogadoresPossiveis(int Controles)
{
    return Controles <= 0 ? 2 : std::min(MaximoDeJogadores, Controles + 1);
}

float VidaAoEntrarNaFase(const FJogadorSalvo& Salvo, float VidaMax)
{
    return std::max(VidaMax * VidaMinimaNaProximaFase, std::min(VidaMax, Salvo.Vida));
}

} // namespace Regras
} // namespace PDS
