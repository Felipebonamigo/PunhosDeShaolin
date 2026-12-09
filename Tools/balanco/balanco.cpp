// PUNHOS DE SHAOLIN — relatório de balanço, feito com as próprias regras do núcleo e as tabelas de Data/.
// Quantos golpes cada inimigo aguenta, quanto tira de um monge, por dificuldade, elite e tamanho do grupo.
// Não é teste: é a base para o PC ajustar os números jogando. Uso: Tools/gerar-balanco.sh (escreve docs/balanco.md).
#include "../../Source/PunhosDeShaolin/Nucleo/PDSAcessibilidade.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSElites.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSJuntos.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSRegras.h"

#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace PDS::Regras;

namespace
{
std::string Ler(const char* Caminho)
{
    std::ifstream Arquivo(Caminho, std::ios::binary);
    std::stringstream Texto;
    Texto << Arquivo.rdbuf();
    return Texto.str();
}

// O dano que o golpe tira de fato (as regras do acerto, com a dificuldade de quem leva).
float DanoAplicado(const FGolpe& Golpe, ELado Origem, const FDificuldade& Dificuldade, bool Armadura = false)
{
    FAcertoEntrada Entrada = AcertoDoGolpe(Golpe);
    Entrada.LadoDaOrigem = Origem;
    FAlvo Alvo;
    Alvo.Lado = Origem == ELado::Jogador ? ELado::Inimigo : ELado::Jogador;
    Alvo.Vida = 100000.f;
    Alvo.VidaMax = 100000.f;
    Alvo.Armadura = Armadura;
    return ResolverAcerto(Entrada, Alvo, Dificuldade).DanoAplicado;
}

const FGolpe* Achar(const std::vector<FGolpe>& Golpes, const std::string& Chave)
{
    for (const FGolpe& G : Golpes)
        if (G.Chave == Chave) return &G;
    return nullptr;
}

// A sequência de socos do monge (soco1 -> soco2 -> ...): o dano somado de uma sequência inteira.
float DanoDaSequencia(const std::vector<FGolpe>& Golpes, const std::string& Monge)
{
    float Soma = 0.f;
    const FGolpe* G = Achar(Golpes, Monge + ".soco1");
    for (int Passo = 0; G && Passo < 6; ++Passo)
    {
        Soma += DanoAplicado(*G, ELado::Jogador, FDificuldade::Normal());
        G = G->Proximo.empty() ? nullptr : Achar(Golpes, G->Proximo);
    }
    return Soma;
}

// O dano médio de um golpe do inimigo num monge (média pelo peso da IA).
float DanoMedioNoMonge(const std::vector<FGolpe>& Golpes, const std::string& Inimigo, const FDificuldade& Dificuldade)
{
    float Soma = 0.f, Pesos = 0.f;
    for (const FGolpe& G : Golpes)
    {
        if (G.Lutador != Inimigo || G.PesoIa <= 0.f || G.Dano <= 0.f) continue;
        Soma += DanoAplicado(G, ELado::Inimigo, Dificuldade) * G.PesoIa;
        Pesos += G.PesoIa;
    }
    return Pesos > 0.f ? Soma / Pesos : 0.f;
}

std::string Numero(float V, int Casas = 0)
{
    char T[32];
    std::snprintf(T, sizeof(T), "%.*f", Casas, static_cast<double>(V));
    std::string S = T;
    for (char& C : S)
        if (C == '.') C = ',';
    return S;
}
} // namespace

int main(int Argc, char** Argv)
{
    const char* Saida = Argc > 1 ? Argv[1] : "docs/balanco.md";
    std::vector<std::string> Erros;
    const std::vector<FLutador> Lutadores = LerLutadores(Ler("Data/Lutadores.csv"), Erros);
    std::vector<FGolpe> Golpes = LerGolpes(Ler("Data/Golpes.csv"), Erros);
    for (const char* Extra : { "Data/GolpesDosChefes.csv", "Data/GolpesDosPoderes.csv" })
    {
        const std::vector<FGolpe> Mais = LerGolpes(Ler(Extra), Erros);
        Golpes.insert(Golpes.end(), Mais.begin(), Mais.end());
    }
    const std::vector<FElite> Elites = LerElites(Ler("Data/Elites.csv"), Erros);
    if (!Erros.empty() || Lutadores.empty() || Golpes.empty())
    {
        for (const std::string& E : Erros) std::fprintf(stderr, "%s\n", E.c_str());
        std::fprintf(stderr, "rode da raiz do repositório, com as tabelas de Data/ boas\n");
        return 1;
    }

    const FDificuldade Dificuldades[3] = { FDificuldade::Facil(), FDificuldade::Normal(), FDificuldade::Dificil() };
    const char* NomesDasDificuldades[3] = { "Fácil", "Normal", "Difícil" };
    const FLutador* Long = AcharLutador(Lutadores, "long");
    const FLutador* Shen = AcharLutador(Lutadores, "shen");
    const float SequenciaDoLong = DanoDaSequencia(Golpes, "long");
    const float SequenciaDoShen = DanoDaSequencia(Golpes, "shen");

    std::string T;
    T += "# Balanço (gerado)\n\n";
    T += "Gerado por `Tools/gerar-balanco.sh` com as regras do núcleo e as tabelas de `Data/`. Não editar à mão: mude as\n";
    T += "tabelas e gere de novo. É a conta, não a sensação: o PC confirma jogando.\n\n";
    T += "- Sequência de socos do Long: " + Numero(SequenciaDoLong) + " de dano; do Shen: " + Numero(SequenciaDoShen) + ".\n";
    T += "- Vida do Long: " + Numero(Long ? Long->Vida : 0) + "; do Shen: " + Numero(Shen ? Shen->Vida : 0) + ".\n";
    T += "- \"Sequências\": quantas sequências de socos do Long derrubam o inimigo (arredondado para cima).\n";
    T += "- \"Golpes no Long\": quantos golpes médios do inimigo (pelo peso da IA) o Long aguenta de vida cheia.\n";
    T += "- Nas elites, o dano é o médio vezes o da elite, sem o arredondamento de cada golpe (aproximado).\n\n";

    T += "## Inimigos comuns\n\n";
    T += "| Inimigo | Vida (Fácil / Normal / Difícil) | Sequências (F / N / D) | Dano no Long (F / N / D / Aprendiz) | Golpes no Long (F / N / D / Aprendiz) |\n";
    T += "|---|---|---|---|---|\n";
    for (const FLutador& L : Lutadores)
    {
        if (L.Lado != ELado::Inimigo || L.Chefe) continue;
        std::string Vidas, Sequencias, Danos, Aguenta;
        for (int d = 0; d < 3; ++d)
        {
            const float Vida = L.Vida * Dificuldades[d].Vida;
            Vidas += (d ? " / " : "") + Numero(Vida);
            Sequencias += (d ? " / " : "") + Numero(std::ceil(Vida / SequenciaDoLong));
            const float Dano = DanoMedioNoMonge(Golpes, L.Id, Dificuldades[d]);
            Danos += (d ? " / " : "") + Numero(Dano, 1);
            Aguenta += (d ? " / " : "") + (Dano > 0.f ? Numero(std::ceil((Long ? Long->Vida : 100.f) / Dano)) : std::string("-"));
        }
        const float DanoAprendiz = DanoMedioNoMonge(Golpes, L.Id, DificuldadeDoMonge(FDificuldade::Normal(), true));
        Danos += " / " + Numero(DanoAprendiz, 1);
        Aguenta += " / " + (DanoAprendiz > 0.f ? Numero(std::ceil((Long ? Long->Vida : 100.f) / DanoAprendiz)) : std::string("-"));
        T += "| " + L.Nome + " | " + Vidas + " | " + Sequencias + " | " + Danos + " | " + Aguenta + " |\n";
    }

    T += "\n## Elites (no Normal)\n\n";
    T += "| Inimigo | Elite | Vida | Sequências | Dano no Long | Golpes no Long | Pontos |\n|---|---|---|---|---|---|---|\n";
    for (const char* Id : { "sombra", "garra", "bruto", "guardaDaTorre" })
    {
        const FLutador* Base = AcharLutador(Lutadores, Id);
        if (!Base) continue;
        const float DanoBase = DanoMedioNoMonge(Golpes, Id, FDificuldade::Normal());
        T += "| " + Base->Nome + " | comum | " + Numero(Base->Vida) + " | " + Numero(std::ceil(Base->Vida / SequenciaDoLong)) + " | "
            + Numero(DanoBase, 1) + " | " + (DanoBase > 0.f ? Numero(std::ceil(Long->Vida / DanoBase)) : std::string("-")) + " | "
            + std::to_string(Base->Pontos) + " |\n";
        for (const FElite& E : Elites)
        {
            const FLutador ComElite = AplicarElite(*Base, E);
            const float Dano = DanoBase * E.Dano;
            T += "| | " + E.Nome + " | " + Numero(ComElite.Vida) + " | " + Numero(std::ceil(ComElite.Vida / SequenciaDoLong)) + " | "
                + Numero(Dano, 1) + " | " + (Dano > 0.f ? Numero(std::ceil(Long->Vida / Dano)) : std::string("-")) + " | "
                + std::to_string(ComElite.Pontos) + " |\n";
        }
    }

    T += "\n## Chefes (vida pelo tamanho do grupo)\n\n";
    T += "| Chefe | 1 monge (F / N / D) | 2 monges | 3 monges | 4 monges | Sequências sozinho no Normal | Dano no Long (N) |\n";
    T += "|---|---|---|---|---|---|---|\n";
    for (const FLutador& L : Lutadores)
    {
        if (!L.Chefe) continue;
        std::string Linha = "| " + L.Nome + " |";
        for (int Jogadores = 1; Jogadores <= 4; ++Jogadores)
        {
            std::string Celula;
            for (int d = 0; d < 3; ++d)
                Celula += (d ? " / " : " ") + Numero(L.Vida * Dificuldades[d].Vida * MultiplicadorDoChefe(Jogadores));
            Linha += Celula + " |";
        }
        Linha += " " + Numero(std::ceil(L.Vida / SequenciaDoLong)) + " | " + Numero(DanoMedioNoMonge(Golpes, L.Id, FDificuldade::Normal()), 1) + " |\n";
        T += Linha;
    }
    T += "\nDificuldades usadas: ";
    for (int d = 0; d < 3; ++d)
        T += std::string(d ? "; " : "") + NomesDasDificuldades[d] + " (vida dos inimigos " + Numero(Dificuldades[d].Vida, 2)
            + "×, dano nos monges " + Numero(Dificuldades[d].Dano, 2) + "×)";
    T += ".\n";

    std::ofstream Arquivo(Saida, std::ios::binary);
    Arquivo << T;
    std::printf("escrevi %s\n", Saida);
    return 0;
}
