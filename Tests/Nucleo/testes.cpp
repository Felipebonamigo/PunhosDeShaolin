// Testes das regras puras (Source/PunhosDeShaolin/Nucleo). Rodam na nuvem e no PC:
//   Tools/testar-nucleo.sh
// Cada caso confere uma decisão de design herdada do protótipo web.
#include "../../Source/PunhosDeShaolin/Nucleo/PDSRegras.h"

#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>

using namespace PDS::Regras;

namespace
{
int Falhas = 0;
int Conferidos = 0;
const char* CasoAtual = "";

void Conferir(bool Condicao, const char* Descricao, int Linha)
{
    ++Conferidos;
    if (!Condicao)
    {
        ++Falhas;
        std::printf("  FALHOU [%s] linha %d: %s\n", CasoAtual, Linha, Descricao);
    }
}
#define CONFERIR(c) Conferir((c), #c, __LINE__)
#define PERTO(a, b) Conferir(std::fabs((a) - (b)) < 1e-3, #a " == " #b, __LINE__)

FGolpe GolpeSimples()
{
    FGolpe G;
    G.Chave = "long.soco1"; G.Lutador = "long"; G.Id = "soco1";
    G.Dano = 5; G.Inicio = 0.06f; G.Ativo = 0.08f; G.Total = 0.26f; G.Alcance = 155; G.Proximo = "long.soco2";
    return G;
}

std::string LerArquivo(const char* Caminho)
{
    std::ifstream Arquivo(Caminho, std::ios::binary);
    std::stringstream Conteudo;
    Conteudo << Arquivo.rdbuf();
    return Conteudo.str();
}

void FasesDoGolpe()
{
    CasoAtual = "fases do golpe";
    const FGolpe G = GolpeSimples();
    CONFERIR(FaseNoTempo(G, 0.0f) == EFaseDoGolpe::Preparo);
    CONFERIR(FaseNoTempo(G, 0.06f) == EFaseDoGolpe::Ativo);
    CONFERIR(FaseNoTempo(G, 0.14f) == EFaseDoGolpe::Ativo);
    CONFERIR(FaseNoTempo(G, 0.20f) == EFaseDoGolpe::Recuperacao);
    CONFERIR(FaseNoTempo(G, 0.26f) == EFaseDoGolpe::Terminado);
}

void SequenciaSoEmendaQuemAcertou()
{
    CasoAtual = "sequência";
    const FGolpe G = GolpeSimples();
    CONFERIR(PodeEmendar(G, 0.20f, true));
    CONFERIR(!PodeEmendar(G, 0.20f, false));   // errou: não encadeia
    CONFERIR(!PodeEmendar(G, 0.10f, true));    // ainda no ativo
    FGolpe Fim = G; Fim.Proximo.clear();
    CONFERIR(!PodeEmendar(Fim, 0.20f, true));  // último da sequência
}

void CancelarEmEspecial()
{
    CasoAtual = "cancelar em especial";
    const FGolpe G = GolpeSimples();
    FGolpe Especial; Especial.Chi = 30; Especial.Tipo = ETipoGolpe::Projetil;
    CONFERIR(PodeCancelarEmEspecial(G, 0.20f, true, 30, Especial));
    CONFERIR(!PodeCancelarEmEspecial(G, 0.20f, true, 29, Especial));
    CONFERIR(!PodeCancelarEmEspecial(G, 0.20f, false, 100, Especial));
    FGolpe Giro = G; Giro.Tipo = ETipoGolpe::Giro;
    CONFERIR(!PodeCancelarEmEspecial(Giro, 0.20f, true, 100, Especial));
}

void Defesa()
{
    CasoAtual = "defesa";
    FAcertoEntrada Golpe; Golpe.Dano = 12; Golpe.LadoDaOrigem = ELado::Inimigo;
    FAlvo Alvo; Alvo.Lado = ELado::Jogador; Alvo.Defendendo = true;
    FAcertoResultado R = ResolverAcerto(Golpe, Alvo, FDificuldade::Normal());
    CONFERIR(R.Reacao == EReacao::Bloqueou);
    PERTO(R.DanoAplicado, 2.f);                // 20% de 12 = 2,4 → 2

    Golpe.Dano = 2;
    R = ResolverAcerto(Golpe, Alvo, FDificuldade::Normal());
    PERTO(R.DanoAplicado, 1.f);                // defesa nunca zera o dano

    Golpe.Dano = 12;
    Alvo.GolpeVemDeFrente = false;             // defendendo de costas apanha inteiro
    R = ResolverAcerto(Golpe, Alvo, FDificuldade::Normal());
    CONFERIR(R.Reacao != EReacao::Bloqueou);
    PERTO(R.DanoAplicado, 12.f);

    Alvo.GolpeVemDeFrente = true;
    Golpe.IgnoraDefesa = true;                 // agarrão e afins passam a defesa
    R = ResolverAcerto(Golpe, Alvo, FDificuldade::Normal());
    PERTO(R.DanoAplicado, 12.f);
}

void DificuldadeSoMexeNoDanoDoInimigo()
{
    CasoAtual = "dificuldade";
    FAcertoEntrada Golpe; Golpe.Dano = 10; Golpe.LadoDaOrigem = ELado::Inimigo;
    FAlvo Jogador; Jogador.Lado = ELado::Jogador;
    PERTO(ResolverAcerto(Golpe, Jogador, FDificuldade::Dificil()).DanoAplicado, 14.f);
    PERTO(ResolverAcerto(Golpe, Jogador, FDificuldade::Facil()).DanoAplicado, 7.f);  // 6,5 arredonda para 7

    Golpe.LadoDaOrigem = ELado::Jogador;       // o golpe do jogador não muda com a dificuldade
    FAlvo Inimigo;
    PERTO(ResolverAcerto(Golpe, Inimigo, FDificuldade::Dificil()).DanoAplicado, 10.f);
}

void Reacoes()
{
    CasoAtual = "reações";
    FAcertoEntrada Golpe; Golpe.Dano = 10; Golpe.Recuo = 350;
    FAlvo Alvo;

    FAcertoResultado R = ResolverAcerto(Golpe, Alvo, FDificuldade::Normal());
    CONFERIR(R.Reacao == EReacao::Atingido);
    PERTO(R.VelocidadeHorizontal, 350.f);
    CONFERIR(!R.Forte);

    Golpe.Lanca = 1400;
    R = ResolverAcerto(Golpe, Alvo, FDificuldade::Normal());
    CONFERIR(R.Reacao == EReacao::Lancado);
    PERTO(R.VelocidadeVertical, 1400.f);
    CONFERIR(R.Forte);

    Golpe.Lanca = 0; Alvo.NoAr = true;         // malabarismo: no ar, quica de novo
    R = ResolverAcerto(Golpe, Alvo, FDificuldade::Normal());
    CONFERIR(R.Reacao == EReacao::Malabarismo);
    PERTO(R.VelocidadeVertical, VelocidadeMalabarismoMin);
    PERTO(R.VelocidadeHorizontal, 350.f * 0.7f);

    Alvo.NoAr = false; Golpe.Derruba = true;
    R = ResolverAcerto(Golpe, Alvo, FDificuldade::Normal());
    CONFERIR(R.Reacao == EReacao::Derrubado);

    Golpe.Derruba = false; Alvo.Armadura = true; Alvo.Atacando = true;  // o Bruto termina o que começou
    R = ResolverAcerto(Golpe, Alvo, FDificuldade::Normal());
    CONFERIR(R.Reacao == EReacao::Aguentou);
    PERTO(R.DanoAplicado, 10.f);

    Alvo.Atacando = false;                     // armadura parada não segura
    R = ResolverAcerto(Golpe, Alvo, FDificuldade::Normal());
    CONFERIR(R.Reacao == EReacao::Atingido);

    Alvo.Vida = 8;
    R = ResolverAcerto(Golpe, Alvo, FDificuldade::Normal());
    CONFERIR(R.Reacao == EReacao::Morto);
    PERTO(R.VidaRestante, 0.f);
}

void ComboPontosEChi()
{
    CasoAtual = "combo, pontos e chi";
    FCombo C;
    for (int i = 0; i < 4; ++i) RegistrarAcerto(C, 10, true);
    CONFERIR(C.Contagem == 4);
    CONFERIR(C.Pontos == 400);
    CONFERIR(C.Chi == 16);
    CONFERIR(RegistrarAcerto(C, 10, true) == 150);  // quinto acerto: ×1,5
    CONFERIR(RegistrarAcerto(C, 10, false) == 150);
    CONFERIR(C.Chi == 20);                          // projétil não enche chi

    AvancarCombo(C, 1.0f);
    CONFERIR(C.Contagem == 6);
    AvancarCombo(C, 0.7f);
    CONFERIR(C.Contagem == 0);                      // a janela de 1,6 s fechou

    for (int i = 0; i < 40; ++i) RegistrarAcerto(C, 1, true);
    CONFERIR(C.Chi == ChiMaximo);
    CONFERIR(GastarChi(C, 30));
    CONFERIR(C.Chi == 70);
    CONFERIR(!GastarChi(C, 71));
    CONFERIR(C.Chi == 70);
}

void Finalizacao()
{
    CasoAtual = "finalização";
    CONFERIR(FicaTontoAoLevantar(22, 100, false));
    CONFERIR(!FicaTontoAoLevantar(23, 100, false));
    CONFERIR(FicaTontoAoLevantar(20, 320, true));             // 20 ≤ 32: chefe fica tonto
    CONFERIR(!FicaTontoAoLevantar(40, 320, true));
    CONFERIR(!FicaTontoAoLevantar(0, 100, false));            // morto não fica tonto
}

void Fichas()
{
    CasoAtual = "fichas de ataque";
    FFichasDeAtaque F(2);
    CONFERIR(F.Pedir(1));
    CONFERIR(F.Pedir(2));
    CONFERIR(!F.Pedir(3));                     // o terceiro espera
    CONFERIR(F.Pedir(1));                      // quem já tem continua tendo
    F.Devolver(1);
    CONFERIR(F.Pedir(3));
    CONFERIR(F.EmUso() == 2);
    CONFERIR(!F.Tem(1) && F.Tem(2) && F.Tem(3));
}

void Projetil()
{
    CasoAtual = "projétil";
    std::vector<std::string> Erros;
    const std::vector<FGolpe> Golpes = LerGolpes(LerArquivo("Data/Golpes.csv"), Erros);
    const FGolpe* Sopro = AcharGolpe(Golpes, "long.especial");
    CONFERIR(Sopro != nullptr);
    if (!Sopro) return;

    FProjetil P = CriarProjetil(*Sopro, ELado::Jogador);
    PERTO(P.Dano, 22.f);
    CONFERIR(P.Derruba);
    PERTO(P.Velocidade, 1600.f);                   // 640 px/s do protótipo × 2,5
    PERTO(P.AlcanceMaximo, 4000.f);                // 2,5 s a 1600 cm/s
    PERTO(P.Congela, 0.04f);

    CONFERIR(AvancarProjetil(P, 1.0f));
    PERTO(P.Percorrido, 1600.f);
    CONFERIR(AvancarProjetil(P, 1.0f));
    CONFERIR(!AvancarProjetil(P, 0.6f));          // passou de 2,5 s

    // O acerto derruba e, pela frente, a defesa segura como qualquer golpe.
    const FAcertoEntrada Entrada = AcertoDoProjetil(CriarProjetil(*Sopro, ELado::Jogador));
    FAlvo Alvo;
    FAcertoResultado R = ResolverAcerto(Entrada, Alvo, FDificuldade::Normal());
    CONFERIR(R.Reacao == EReacao::Derrubado);
    PERTO(R.DanoAplicado, 22.f);
    CONFERIR(R.Forte);
    Alvo.Defendendo = true;
    R = ResolverAcerto(Entrada, Alvo, FDificuldade::Normal());
    CONFERIR(R.Reacao == EReacao::Bloqueou);
    PERTO(R.DanoAplicado, 4.f);                    // 20% de 22 = 4,4 → 4

    // Não enche chi, mas conta no combo e nos pontos.
    FCombo C;
    CONFERIR(RegistrarAcerto(C, 22, ProjetilEncheChi) == 220);
    CONFERIR(C.Chi == 0 && C.Contagem == 1);

    // A flecha do inimigo sente a dificuldade, como qualquer golpe dele.
    const FGolpe* Flecha = AcharGolpe(Golpes, "arqueiro.flecha");
    CONFERIR(Flecha != nullptr);
    if (Flecha)
    {
        FAlvo Jogador; Jogador.Lado = ELado::Jogador;
        PERTO(ResolverAcerto(AcertoDoProjetil(CriarProjetil(*Flecha, ELado::Inimigo)), Jogador, FDificuldade::Dificil()).DanoAplicado, 11.f);
    }
}

void LeituraDeCsv()
{
    CasoAtual = "leitura de CSV";
    std::vector<std::string> Erros;
    const std::string Csv =
        "Name,Lutador,Golpe,Nome,Tipo,Dano,Inicio,Ativo,Total,Alcance,Texto\n"
        "a.soco1,a,soco1,,normal,5,0.06,0.08,0.26,155,\"OLHA, AÍ\"\n"
        "a.ruim,a,ruim,,voador,5,0,0,1,1,\n"
        "a.curta,a,curta\n";
    const std::vector<FGolpe> G = LerGolpes(Csv, Erros);
    CONFERIR(G.size() == 1);
    CONFERIR(Erros.size() == 2);
    CONFERIR(G.size() == 1 && G[0].Texto == "OLHA, AÍ");
    CONFERIR(G.size() == 1 && std::fabs(G[0].Total - 0.26f) < 1e-5f);
}

void TabelaDoJogo()
{
    CasoAtual = "Data/Golpes.csv";
    const std::string Csv = LerArquivo("Data/Golpes.csv");
    CONFERIR(!Csv.empty());
    std::vector<std::string> Erros;
    const std::vector<FGolpe> Golpes = LerGolpes(Csv, Erros);
    for (const std::string& E : Erros) std::printf("  erro de leitura: %s\n", E.c_str());
    CONFERIR(Erros.empty());
    const std::vector<std::string> Problemas = ConferirGolpes(Golpes);
    for (const std::string& P : Problemas) std::printf("  problema: %s\n", P.c_str());
    CONFERIR(Problemas.empty());

    for (const char* Heroi : { "long", "shen" })
    {
        const std::string H = Heroi;
        for (const char* Golpe : { "soco1", "soco2", "soco3", "chute", "chuteAereo", "investida", "especial", "joelhada" })
            Conferir(AcharGolpe(Golpes, H + "." + Golpe) != nullptr, (H + "." + Golpe + " existe").c_str(), __LINE__);
    }
    const FGolpe* Sopro = AcharGolpe(Golpes, "long.especial");
    CONFERIR(Sopro && Sopro->Tipo == ETipoGolpe::Projetil && Sopro->Chi == 30);
    const FGolpe* Tempestade = AcharGolpe(Golpes, "shen.especial");
    CONFERIR(Tempestade && Tempestade->Tipo == ETipoGolpe::Giro && Tempestade->DosDoisLados);
}
} // namespace

int main()
{
    FasesDoGolpe();
    SequenciaSoEmendaQuemAcertou();
    CancelarEmEspecial();
    Defesa();
    DificuldadeSoMexeNoDanoDoInimigo();
    Reacoes();
    ComboPontosEChi();
    Finalizacao();
    Fichas();
    Projetil();
    LeituraDeCsv();
    TabelaDoJogo();
    std::printf("%d conferências, %d falhas\n", Conferidos, Falhas);
    return Falhas == 0 ? 0 : 1;
}
