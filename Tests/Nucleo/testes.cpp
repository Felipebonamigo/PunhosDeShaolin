// Testes das regras puras (Source/PunhosDeShaolin/Nucleo). Rodam na nuvem e no PC:
//   Tools/testar-nucleo.sh
// Cada caso confere uma decisão de design herdada do protótipo web.
#include "../../Source/PunhosDeShaolin/Nucleo/PDSAcessibilidade.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSArmadilha.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSIds.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSCamera.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSArmas.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSBestiario.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSDesafioDosQuatro.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSEstatisticas.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSCaminho.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSCreditos.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSChefe.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSConquistas.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSDesafioDoDia.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSDesafios.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSDicas.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSDesempenho.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSGravacao.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSDesenhosDeBotao.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSEsquiva.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSEstilo.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSFase.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSNevoa.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSBeira.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSComportas.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSSelos.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSSinos.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSFinalizacao.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSGolpeFinal.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSHistoria.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSIa.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSJuntos.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSPausa.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSPoderes.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSProgresso.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSRegras.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSResultado.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSReacao.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSSangue.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSControles.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSElites.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSEscolherFase.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSMedalhas.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSPlacar.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSSobrevivencia.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSTrajes.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSSom.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSDupla.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSListaDeGolpes.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSCorrida.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSCerco.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSBrasa.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSHabilidades.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSSantuario.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSVasos.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSAnuncios.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSModoFoto.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSCarregamento.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSProvocacao.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSCameraLenta.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSContinuar.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSVibracao.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSAvisoDeGolpe.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSReliquias.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSCaminhoDoMestre.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSLegendasDeSom.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSAparar.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSPisao.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSCorpo.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSPostura.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSQuique.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSCaminhoDaFase.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSTraducao.h"
#include "../../Source/PunhosDeShaolin/Nucleo/PDSTextosDaTela.h"

#include <algorithm>
#include <cmath>
#include <set>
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

    // O soco apertado cedo fica guardado só no fim do preparo e no ativo.
    const float Recupera = G.Inicio + G.Ativo;
    CONFERIR(GuardaOSoco(G, Recupera - 0.01f));
    CONFERIR(!GuardaOSoco(G, Recupera + 0.01f));   // já emenda direto
    CONFERIR(!GuardaOSoco(Fim, Recupera - 0.01f)); // não há próximo
    FGolpe Lento = G; Lento.Inicio = 0.5f; Lento.Total = 1.f;
    CONFERIR(!GuardaOSoco(Lento, 0.1f));           // cedo demais
    CONFERIR(GuardaOSoco(Lento, Lento.Inicio + Lento.Ativo - 0.14f));
}

void RitmoDaMontagemNoAcerto()
{
    CasoAtual = "ritmo da montagem";
    auto Perto = [](float A, float B) { return std::fabs(A - B) < 1e-3f; };
    FGolpe G; G.Inicio = 0.1f; G.Ativo = 0.1f; G.Total = 0.5f;
    // Montagem de 1 s em que o punho chega aos 40%: 0,4 s cabem no preparo e 0,6 s no resto.
    const float Antes = RitmoDaMontagem(G, 1.f, 0.4f, true);
    const float Depois = RitmoDaMontagem(G, 1.f, 0.4f, false);
    CONFERIR(Perto(Antes * G.Inicio, 0.4f));
    CONFERIR(Perto(Depois * (G.Total - G.Inicio), 0.6f));
    // Sem o instante do acerto, o ritmo é um só e a montagem dura o Total.
    CONFERIR(Perto(RitmoDaMontagem(G, 1.f, 0.f, true), 2.f) && Perto(RitmoDaMontagem(G, 1.f, 0.f, false), 2.f));
    CONFERIR(Perto(RitmoDaMontagem(G, 1.f, 1.f, true), 2.f));
    // Golpe sem preparo ou tabela vazia: nunca divide por zero.
    FGolpe SemPreparo = G; SemPreparo.Inicio = 0.f;
    CONFERIR(Perto(RitmoDaMontagem(SemPreparo, 1.f, 0.4f, true), 2.f));
    CONFERIR(Perto(RitmoDaMontagem(FGolpe(), 1.f, 0.4f, true), 1.f));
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
        for (const char* Golpe : { "soco1", "soco2", "soco3", "chute", "chuteAereo", "investida", "especial", "joelhada", "pisao" })
            Conferir(AcharGolpe(Golpes, H + "." + Golpe) != nullptr, (H + "." + Golpe + " existe").c_str(), __LINE__);
    }
    const FGolpe* Sopro = AcharGolpe(Golpes, "long.especial");
    CONFERIR(Sopro && Sopro->Tipo == ETipoGolpe::Projetil && Sopro->Chi == 30);
    const FGolpe* Tempestade = AcharGolpe(Golpes, "shen.especial");
    CONFERIR(Tempestade && Tempestade->Tipo == ETipoGolpe::Giro && Tempestade->DosDoisLados);
}
std::vector<FGolpe> GolpesDe(const std::vector<FGolpe>& Todos, const std::string& Lutador)
{
    std::vector<FGolpe> Saida;
    for (const FGolpe& G : Todos)
        if (G.Lutador == Lutador) Saida.push_back(G);
    return Saida;
}

struct FTabelas
{
    std::vector<FGolpe> Golpes;
    std::vector<FLutador> Lutadores;
};

FTabelas LerTabelas()
{
    FTabelas T;
    std::vector<std::string> Erros;
    T.Golpes = LerGolpes(LerArquivo("Data/Golpes.csv"), Erros);
    T.Lutadores = LerLutadores(LerArquivo("Data/Lutadores.csv"), Erros);
    for (const std::string& E : Erros) std::printf("  erro de leitura: %s\n", E.c_str());
    return T;
}

void TabelaDeLutadores()
{
    CasoAtual = "Data/Lutadores.csv";
    const FTabelas T = LerTabelas();
    CONFERIR(T.Lutadores.size() == 13);
    // Os inimigos novos das fases 2 a 4 (o protótipo não os tinha).
    const FLutador* Lobo = AcharLutador(T.Lutadores, "loboRaiz");
    const FLutador* Alma = AcharLutador(T.Lutadores, "almaPresa");
    const FLutador* Guarda = AcharLutador(T.Lutadores, "guardaDaTorre");
    CONFERIR(Lobo && Lobo->Ia.Investe > 0 && !Lobo->Chefe);
    CONFERIR(Alma && Alma->Teleporta == 2 && Alma->Ia.Arremessa > 0);
    CONFERIR(Guarda && Guarda->Ia.Defende >= 0.5f);
    CONFERIR(AcharGolpe(T.Golpes, "loboRaiz.investida") && AcharGolpe(T.Golpes, "almaPresa.lamento")
             && AcharGolpe(T.Golpes, "guardaDaTorre.investida"));
    const FLutador* Long = AcharLutador(T.Lutadores, "long");
    CONFERIR(Long && Long->Lado == ELado::Jogador && Long->Vida == 100.f);
    const FLutador* Sombra = AcharLutador(T.Lutadores, "sombra");
    CONFERIR(Sombra && Sombra->Lado == ELado::Inimigo && Sombra->Vida == 30.f);
    // O alcance da IA já vem na escala do lutador: 140 cm × 0,98.
    if (Sombra) PERTO(Sombra->Ia.Alcance, 137.2f);
    const FLutador* Mestre = AcharLutador(T.Lutadores, "mestreSombra");
    CONFERIR(Mestre && Mestre->Chefe && Mestre->Teleporta == 3);
    // Todo inimigo tem ao menos um golpe que a IA escolhe.
    for (const FLutador& L : T.Lutadores)
    {
        if (L.Lado != ELado::Inimigo) continue;
        std::vector<FGolpe> Seus = GolpesDe(T.Golpes, L.Id);
        FAleatorio Rng(7);
        Conferir(!EscolherGolpe(Seus, Rng).empty(), (L.Id + " tem golpe para a IA").c_str(), __LINE__);
    }
}

void DividirOsMonges()
{
    CasoAtual = "os inimigos dividem a atenção";
    CONFERIR(EscolherQuemAtacar({}) == -1);
    // Um monge só: é ele, com quantos já estiverem em cima.
    CONFERIR(EscolherQuemAtacar({ { 900.f, 7 } }) == 0);
    // Ninguém mirado: o mais perto.
    CONFERIR(EscolherQuemAtacar({ { 900.f, 0 }, { 500.f, 0 } }) == 1);
    // Cada um que já mira afasta o monge um tanto; empate fica com o primeiro.
    CONFERIR(EscolherQuemAtacar({ { 900.f, 0 }, { 600.f, 1 } }) == 0);
    CONFERIR(EscolherQuemAtacar({ { 1100.f, 0 }, { 600.f, 1 } }) == 1);
    CONFERIR(EscolherQuemAtacar({ { 700.f, 1 }, { 700.f, 1 } }) == 0);
    // Cinco que vêm do mesmo lado, contra quatro monges em fila: pelo menos três são atacados.
    const float Longe[4] = { 600.f, 1140.f, 1300.f, 1700.f };
    int Miram[4] = { 0, 0, 0, 0 };
    for (int I = 0; I < 5; ++I)
    {
        std::vector<FMongeNaMira> Monges;
        for (int J = 0; J < 4; ++J) Monges.push_back({ Longe[J], Miram[J] });
        ++Miram[EscolherQuemAtacar(Monges)];
    }
    CONFERIR((Miram[0] > 0) + (Miram[1] > 0) + (Miram[2] > 0) + (Miram[3] > 0) >= 3);
}

void Ia()
{
    DividirOsMonges();
    CasoAtual = "IA do inimigo";
    const FTabelas T = LerTabelas();
    const FLutador* Sombra = AcharLutador(T.Lutadores, "sombra");
    const FLutador* Arqueiro = AcharLutador(T.Lutadores, "arqueiro");
    const FLutador* Mestre = AcharLutador(T.Lutadores, "mestreSombra");
    const FLutador* Garra = AcharLutador(T.Lutadores, "garra");
    CONFERIR(Sombra && Arqueiro && Mestre && Garra);
    if (!Sombra || !Arqueiro || !Mestre || !Garra) return;
    const std::vector<FGolpe> GolpesSombra = GolpesDe(T.Golpes, "sombra");

    // Sorteio previsível e dentro de [0, 1).
    {
        FAleatorio A(99), B(99);
        bool Iguais = true, NoIntervalo = true;
        for (int i = 0; i < 1000; ++i)
        {
            const float X = A.Proximo();
            Iguais = Iguais && X == B.Proximo();
            NoIntervalo = NoIntervalo && X >= 0.f && X < 1.f;
        }
        CONFERIR(Iguais);
        CONFERIR(NoIntervalo);
    }

    // O Sombra escolhe soco 3 vezes mais que chute (pesos 3 e 1).
    {
        FAleatorio Rng(3);
        int Socos = 0;
        for (int i = 0; i < 4000; ++i) Socos += EscolherGolpe(GolpesSombra, Rng) == "soco1" ? 1 : 0;
        CONFERIR(Socos > 2800 && Socos < 3200);
    }

    FPerfilIa Bravo = Sombra->Ia;
    Bravo.Agressividade = 1.f;
    const float Dt = 1.f / 60.f;

    // Sem poder agir (apanhando, caído) a IA não mexe.
    {
        FAleatorio Rng; FCerebroIa C; FVisaoIa V; V.PodeAgir = false;
        CONFERIR(PensarIa(Bravo, GolpesSombra, C, V, Dt, Rng).Acao == EAcaoIa::Nada);
    }
    // Pausado espera; a pausa acaba.
    {
        FAleatorio Rng; FCerebroIa C; C.Pausa = 0.1f; FVisaoIa V; V.Distancia = 100;
        CONFERIR(PensarIa(Bravo, GolpesSombra, C, V, 0.05f, Rng).Acao == EAcaoIa::Esperar);
        CONFERIR(PensarIa(Bravo, GolpesSombra, C, V, 0.06f, Rng).Acao == EAcaoIa::Esperar);
        CONFERIR(PensarIa(Bravo, GolpesSombra, C, V, Dt, Rng).Acao == EAcaoIa::Atacar);
    }
    // Quem tem distância de espera (o lobo) só cola no alvo com ficha: sem ela, para longe, e vem quando abre.
    {
        FPerfilIa DeBando = Bravo;
        DeBando.Espera = 380.f;
        FAleatorio Rng; FCerebroIa C; FVisaoIa V;
        PERTO(DistanciaDoCerco(DeBando, C, false), 380.f);
        PERTO(DistanciaDoCerco(DeBando, C, true), DeBando.Alcance - RecuoDoCerco);
        PERTO(DistanciaDoCerco(Bravo, C, false), Bravo.Alcance - RecuoDoCerco);
        V.FichaLivre = false; V.Distancia = 800;
        FDecisaoIa D = PensarIa(DeBando, GolpesSombra, C, V, Dt, Rng);
        CONFERIR(D.Acao == EAcaoIa::Aproximar);
        PERTO(D.DistanciaAlvo, 380.f);
        V.Distancia = 390;
        CONFERIR(PensarIa(DeBando, GolpesSombra, C, V, Dt, Rng).Acao == EAcaoIa::Esperar);
        C.Pausa = 0; V.Distancia = 120;
        CONFERIR(PensarIa(DeBando, GolpesSombra, C, V, Dt, Rng).Acao == EAcaoIa::Esperar);
        C.Pausa = 0; V.FichaLivre = true; V.Distancia = 390;
        D = PensarIa(DeBando, GolpesSombra, C, V, Dt, Rng);
        CONFERIR(D.Acao == EAcaoIa::Aproximar);
        PERTO(D.DistanciaAlvo, DeBando.Alcance - RecuoDoCerco);
        // Mordeu: recua e deixa a vez para outro do bando, mesmo com ficha livre; depois volta.
        V.Distancia = 120;
        CONFERIR(PensarIa(DeBando, GolpesSombra, C, V, Dt, Rng).Acao == EAcaoIa::Atacar);
        PERTO(DistanciaDoCerco(DeBando, C, true), 380.f);
        bool Atacou = false;
        for (float Passou = 0; Passou < RecuoDoBandoMin - Dt; Passou += Dt)
            Atacou = Atacou || PensarIa(DeBando, GolpesSombra, C, V, Dt, Rng).Acao == EAcaoIa::Atacar;
        CONFERIR(!Atacou);
        for (float Passou = 0; Passou < RecuoDoBandoMax + DeBando.PausaMax; Passou += Dt)
            Atacou = Atacou || PensarIa(DeBando, GolpesSombra, C, V, Dt, Rng).Acao == EAcaoIa::Atacar;
        CONFERIR(Atacou);
        // Quem não tem distância de espera ataca de novo como antes.
        FCerebroIa Outro;
        CONFERIR(PensarIa(Bravo, GolpesSombra, Outro, V, Dt, Rng).Acao == EAcaoIa::Atacar);
        PERTO(Outro.Recuando, 0.f);
    }
    // Longe: aproxima até um pouco antes do alcance.
    {
        FAleatorio Rng; FCerebroIa C; FVisaoIa V; V.Distancia = 800;
        const FDecisaoIa D = PensarIa(Bravo, GolpesSombra, C, V, Dt, Rng);
        CONFERIR(D.Acao == EAcaoIa::Aproximar);
        PERTO(D.DistanciaAlvo, Bravo.Alcance - RecuoDoCerco);
    }
    // Perto e com ficha: ataca com um golpe de perto e pede a ficha.
    {
        FAleatorio Rng; FCerebroIa C; FVisaoIa V; V.Distancia = 120;
        const FDecisaoIa D = PensarIa(Bravo, GolpesSombra, C, V, Dt, Rng);
        CONFERIR(D.Acao == EAcaoIa::Atacar && D.PedeFicha);
        CONFERIR(D.Golpe == "soco1" || D.Golpe == "chute");
    }
    // Perto sem ficha: espera a vez (a pausa da tabela), não bate.
    {
        FAleatorio Rng; FCerebroIa C; FVisaoIa V; V.Distancia = 120; V.FichaLivre = false;
        const FDecisaoIa D = PensarIa(Bravo, GolpesSombra, C, V, Dt, Rng);
        CONFERIR(D.Acao == EAcaoIa::Esperar);
        CONFERIR(C.Pausa >= Bravo.PausaMin && C.Pausa <= Bravo.PausaMax);
    }
    // Defesa: o alvo começa um golpe perto; segura 0,55 s e solta.
    {
        FPerfilIa Defensor = Bravo; Defensor.Defende = 1.f;
        FAleatorio Rng; FCerebroIa C; FVisaoIa V; V.Distancia = 200; V.AlvoIniciandoGolpe = true;
        CONFERIR(PensarIa(Defensor, GolpesSombra, C, V, Dt, Rng).Acao == EAcaoIa::Defender);
        V.AlvoIniciandoGolpe = false;
        CONFERIR(PensarIa(Defensor, GolpesSombra, C, V, 0.5f, Rng).Acao == EAcaoIa::Defender);
        CONFERIR(PensarIa(Defensor, GolpesSombra, C, V, 0.1f, Rng).Acao == EAcaoIa::Esperar);
        // Longe demais não defende.
        FCerebroIa C2; V.Distancia = 400; V.AlvoIniciandoGolpe = true;
        CONFERIR(PensarIa(Defensor, GolpesSombra, C2, V, Dt, Rng).Acao != EAcaoIa::Defender);
    }
    // A defesa é sorteada uma vez por golpe, com a chance dos 3 quadros do protótipo (não sobe com o fps).
    {
        PERTO(ChanceDeDefenderNoGolpe(0.f), 0.f);
        PERTO(ChanceDeDefenderNoGolpe(1.f), 1.f);
        PERTO(ChanceDeDefenderNoGolpe(0.15f), 1.f - 0.85f * 0.85f * 0.85f);
        CONFERIR(ChanceDeDefenderNoGolpe(0.5f) > 0.5f && ChanceDeDefenderNoGolpe(2.f) <= 1.f);
        FPerfilIa Defensor = Bravo; Defensor.Defende = 0.15f;
        FAleatorio Rng; FVisaoIa V; V.Distancia = 200; V.AlvoIniciandoGolpe = true;
        int Defendeu = 0;
        const int Golpes = 4000;
        for (int I = 0; I < Golpes; ++I)
        {
            FCerebroIa C;
            Defendeu += PensarIa(Defensor, GolpesSombra, C, V, Dt, Rng).Acao == EAcaoIa::Defender ? 1 : 0;
        }
        CONFERIR(std::fabs(static_cast<float>(Defendeu) / Golpes - ChanceDeDefenderNoGolpe(0.15f)) < 0.03f);
    }
    // Arqueiro: recua se perto, vem se longe, atira na faixa e sem pedir ficha.
    {
        FPerfilIa Perfil = Arqueiro->Ia; Perfil.Agressividade = 1.f;
        const std::vector<FGolpe> Seus = GolpesDe(T.Golpes, "arqueiro");
        FAleatorio Rng; FCerebroIa C; FVisaoIa V;
        V.Distancia = Perfil.DistanciaMin - 100.f;
        CONFERIR(PensarIa(Perfil, Seus, C, V, Dt, Rng).Acao == EAcaoIa::Afastar);
        V.Distancia = Perfil.DistanciaMax + 100.f;
        CONFERIR(PensarIa(Perfil, Seus, C, V, Dt, Rng).Acao == EAcaoIa::Aproximar);
        V.Distancia = 0.5f * (Perfil.DistanciaMin + Perfil.DistanciaMax); V.FichaLivre = false;
        const FDecisaoIa D = PensarIa(Perfil, Seus, C, V, Dt, Rng);
        CONFERIR(D.Acao == EAcaoIa::Atacar && D.Golpe == "flecha" && !D.PedeFicha);
    }
    // Chefe arremessa de longe em menos de 2 s (chance por segundo de 4 × 0,35).
    {
        const std::vector<FGolpe> Seus = GolpesDe(T.Golpes, "mestreSombra");
        FAleatorio Rng(11); FCerebroIa C; FVisaoIa V; V.Distancia = 1000;
        bool Arremessou = false;
        for (int i = 0; i < 120 && !Arremessou; ++i)
        {
            const FDecisaoIa D = PensarIa(Mestre->Ia, Seus, C, V, Dt, Rng);
            Arremessou = D.Acao == EAcaoIa::Atacar && D.Golpe == "shuriken";
        }
        CONFERIR(Arremessou);
    }
    // A Garra investe de meia distância, mas só com ficha.
    {
        const std::vector<FGolpe> Seus = GolpesDe(T.Golpes, "garra");
        FAleatorio Rng(5); FCerebroIa C; FVisaoIa V; V.Distancia = 600;
        bool Investiu = false;
        V.FichaLivre = false;
        for (int i = 0; i < 300; ++i) Investiu = Investiu || PensarIa(Garra->Ia, Seus, C, V, Dt, Rng).Acao == EAcaoIa::Atacar;
        CONFERIR(!Investiu);
        V.FichaLivre = true;
        for (int i = 0; i < 300 && !Investiu; ++i)
        {
            const FDecisaoIa D = PensarIa(Garra->Ia, Seus, C, V, Dt, Rng);
            Investiu = D.Acao == EAcaoIa::Atacar && D.Golpe == "investida" && D.PedeFicha;
        }
        CONFERIR(Investiu);
    }
    // O cerco troca de lado às vezes, durante as pausas.
    {
        FAleatorio Rng(21); FCerebroIa C; C.LadoDoCerco = 1; FVisaoIa V; V.Distancia = 100; V.FichaLivre = false;
        bool Trocou = false;
        for (int i = 0; i < 50 && !Trocou; ++i) { C.Pausa = 0; PensarIa(Bravo, GolpesSombra, C, V, Dt, Rng); Trocou = C.LadoDoCerco == -1; }
        CONFERIR(Trocou);
    }
}
void Agarrao()
{
    CasoAtual = "agarrão";
    FAlvoDoAgarrao Ninguem;
    CONFERIR(DecidirAgarrar(Ninguem) == EAgarrar::Soco);           // no vazio vira soco
    FAlvoDoAgarrao Sombra; Sombra.Existe = true;
    CONFERIR(DecidirAgarrar(Sombra) == EAgarrar::Agarrar);
    FAlvoDoAgarrao Tonto = Sombra; Tonto.Tonto = true;
    CONFERIR(DecidirAgarrar(Tonto) == EAgarrar::Finalizar);
    // Segurar para trás afasta o monge antes do botão: contra o tonto a mão chega mais longe, e a finalização não falha.
    PERTO(AlcanceDaMao(EAgarrar::Agarrar), AlcanceDoAgarrao);
    PERTO(AlcanceDaMao(EAgarrar::Soco), AlcanceDoAgarrao);
    PERTO(AlcanceDaMao(EAgarrar::Finalizar), AlcanceDaFinalizacao);
    CONFERIR(AlcanceDaFinalizacao >= 90.f + 450.f * 0.2f);          // encostado, andando 0,2 s a 450 cm/s
    FAlvoDoAgarrao Bruto = Sombra; Bruto.Armadura = true;
    CONFERIR(DecidirAgarrar(Bruto) == EAgarrar::Soco);             // armadura só se agarra tonta...
    Bruto.Tonto = true;
    CONFERIR(DecidirAgarrar(Bruto) == EAgarrar::Finalizar);        // ...e tonto é finalização
    FAlvoDoAgarrao Chefe = Sombra; Chefe.Chefe = true;
    CONFERIR(DecidirAgarrar(Chefe) == EAgarrar::Soco);
    Chefe.Tonto = true;
    CONFERIR(DecidirAgarrar(Chefe) == EAgarrar::Finalizar);        // o chefe tonto se finaliza
    FAlvoDoAgarrao NoAr = Sombra; NoAr.NoChao = false;
    CONFERIR(DecidirAgarrar(NoAr) == EAgarrar::Soco);
    FAlvoDoAgarrao Caido = Sombra; Caido.EmPe = false;
    CONFERIR(DecidirAgarrar(Caido) == EAgarrar::Soco);

    // A mão acha quem está à frente, até 60° para cada lado. O tonto vale também pelo olhar de antes da virada: puxando o
    // direcional para longe dele (a finalização de trás), o monge lhe dá as costas em 0,2 s, antes de o botão descer.
    CONFERIR(AMaoAcha(0.9f, 0.9f, EAgarrar::Agarrar));
    CONFERIR(!AMaoAcha(0.4f, 0.4f, EAgarrar::Finalizar));          // de lado, nem o tonto
    CONFERIR(AMaoAcha(-1.f, 1.f, EAgarrar::Finalizar));            // puxou para trás e já virou
    CONFERIR(!AMaoAcha(-1.f, 1.f, EAgarrar::Agarrar));             // quem ainda luta, só de frente
    CONFERIR(AMaoAcha(1.f, -1.f, EAgarrar::Finalizar));            // virou para ele agora

    // Solta sozinho em 2,2 s; cada joelhada devolve 0,4 s; a quarta vira arremesso.
    FAgarrao A;
    CONFERIR(AvancarAgarrao(A, 2.0f));
    CONFERIR(PedirJoelhada(A) == EJoelhada::Joelhada);
    PERTO(A.Tempo, 1.6f);
    CONFERIR(PedirJoelhada(A) == EJoelhada::Joelhada);
    CONFERIR(PedirJoelhada(A) == EJoelhada::Joelhada);
    CONFERIR(PedirJoelhada(A) == EJoelhada::Arremesso);
    CONFERIR(A.Joelhadas == 3);
    FAgarrao B;
    CONFERIR(!AvancarAgarrao(B, 2.3f));

    // A joelhada machuca sem empurrar nem derrubar; o preso não se defende de costas para ninguém.
    FGolpe Joelhada; Joelhada.Dano = 7;
    FAlvo Preso; Preso.Vida = 30; Preso.VidaMax = 30;
    const FAcertoResultado RJ = ResolverAcerto(AcertoDaJoelhada(Joelhada), Preso, FDificuldade::Normal());
    CONFERIR(RJ.Reacao == EReacao::Atingido);
    PERTO(RJ.DanoAplicado, 7.f);

    // Atropelo derruba; a queda não se defende.
    CONFERIR(ResolverAcerto(AcertoDoAtropelo(), Preso, FDificuldade::Normal()).Reacao == EReacao::Derrubado);
    FAlvo Defendendo = Preso; Defendendo.Defendendo = true;
    PERTO(ResolverAcerto(AcertoDaQuedaDoArremesso(), Defendendo, FDificuldade::Normal()).DanoAplicado, 12.f);
    // Arremesso não enche chi: a ponte registra o acerto com EncheChi falso.
    FCombo C;
    RegistrarAcerto(C, 10, false);
    CONFERIR(C.Chi == 0 && C.Contagem == 1);

    // Finalização: 500 + o dobro do inimigo, chi cheio.
    FCombo F; F.Chi = 10;
    CONFERIR(Finalizou(F, 100) == 700);
    CONFERIR(F.Chi == ChiMaximo && F.Pontos == 700);
}
void Chefes()
{
    CasoAtual = "chefes";
    const FTabelas T = LerTabelas();
    const FLutador* Mestre = AcharLutador(T.Lutadores, "mestreSombra");
    const FLutador* Feiticeiro = AcharLutador(T.Lutadores, "feiticeiro");
    const FLutador* Sombra = AcharLutador(T.Lutadores, "sombra");
    const FLutador* Gigante = AcharLutador(T.Lutadores, "gigante");
    CONFERIR(Mestre && Feiticeiro && Sombra && Gigante);
    if (!Mestre || !Feiticeiro || !Sombra || !Gigante) return;
    CONFERIR(Mestre->Ia.Teleporta == 3 && !Mestre->Ia.Invoca);
    CONFERIR(Feiticeiro->Ia.Teleporta == 2 && Feiticeiro->Ia.Invoca);
    PERTO(Mestre->Ia.Escala, 1.12f);

    // Mestre Sombra: o terceiro golpe que passa o faz sumir, se puder; sumir zera a conta e dá uma pausa.
    {
        FMemoriaDoChefe M; FCerebroIa C;
        const float V = Mestre->Vida;
        ChefeApanhou(M); ChefeApanhou(M);
        CONFERIR(PensarChefe(Mestre->Ia, M, V, V, true, true) == EAcaoDoChefe::Nada);
        ChefeApanhou(M);
        CONFERIR(PensarChefe(Mestre->Ia, M, V, V, false, true) == EAcaoDoChefe::Nada);   // no ar ou caído: espera
        CONFERIR(PensarChefe(Mestre->Ia, M, V, V, true, false) == EAcaoDoChefe::Nada);   // sem alvo: não
        CONFERIR(PensarChefe(Mestre->Ia, M, V, V, true, true) == EAcaoDoChefe::Teleportar);
        Teleportou(M, C);
        CONFERIR(M.GolpesLevados == 0);
        PERTO(C.Pausa, PausaDepoisDoTeleporte);
        CONFERIR(PensarChefe(Mestre->Ia, M, V, V, true, true) == EAcaoDoChefe::Nada);
    }
    // Feiticeiro: chama ajuda aos 66% e aos 33%, uma vez cada, mesmo caído.
    {
        FMemoriaDoChefe M;
        const float V = Feiticeiro->Vida;
        CONFERIR(PensarChefe(Feiticeiro->Ia, M, V * 0.7f, V, false, true) == EAcaoDoChefe::Nada);
        CONFERIR(PensarChefe(Feiticeiro->Ia, M, V * 0.65f, V, false, true) == EAcaoDoChefe::Invocar);
        CONFERIR(PensarChefe(Feiticeiro->Ia, M, V * 0.65f, V, false, true) == EAcaoDoChefe::Nada);
        CONFERIR(PensarChefe(Feiticeiro->Ia, M, V * 0.2f, V, false, true) == EAcaoDoChefe::Invocar);
        CONFERIR(PensarChefe(Feiticeiro->Ia, M, V * 0.05f, V, false, true) == EAcaoDoChefe::Nada);
        CONFERIR(M.Invocacoes == MarcosDeInvocacao);
    }
    // Quem não é chefe nem o Gigante (só pancada) não têm poder extra.
    {
        FMemoriaDoChefe M;
        for (int i = 0; i < 10; ++i) ChefeApanhou(M);
        CONFERIR(PensarChefe(Sombra->Ia, M, 1, 30, true, true) == EAcaoDoChefe::Nada);
        CONFERIR(PensarChefe(Gigante->Ia, M, 1, 560, true, true) == EAcaoDoChefe::Nada);
    }
    // O chefe só fica tonto com 10% (o comum com 22%).
    CONFERIR(!FicaTontoAoLevantar(Mestre->Vida * 0.15f, Mestre->Vida, true));
    CONFERIR(FicaTontoAoLevantar(Mestre->Vida * 0.08f, Mestre->Vida, true));
    // A pancada do Gigante pega dos dois lados e derruba.
    const FGolpe* Pancada = AcharGolpe(T.Golpes, "gigante.pancada");
    CONFERIR(Pancada && Pancada->DosDoisLados && Pancada->Derruba);
}
void Fase()
{
    CasoAtual = "fase";
    std::vector<std::string> Erros;
    const std::vector<FFase> Fases = LerFases(LerArquivo("Data/Fases.csv"), Erros);
    const std::vector<FOnda> Ondas = LerOndas(LerArquivo("Data/Ondas.csv"), Erros);
    for (const std::string& E : Erros) std::printf("  erro de leitura: %s\n", E.c_str());
    CONFERIR(Erros.empty());
    CONFERIR(Fases.size() == 7 && Ondas.size() == 24);
    // A prova do caminho contínuo (PC-99) não é uma fase da história: não aparece no "Escolher fase".
    CONFERIR(AcharFase(Fases, 20) && FasesParaEscolher(Fases, UltimaFase, {}).size() == static_cast<size_t>(UltimaFase));
    CONFERIR(AcharFase(Fases, FaseDaSobrevivencia) && OndasDaFase(Ondas, FaseDaSobrevivencia).empty());

    // Toda onda tem lutadores que existem e todo chefe é chefe.
    const FTabelas T = LerTabelas();
    for (const FOnda& O : Ondas)
    {
        for (const auto& G : O.Inimigos)
            Conferir(AcharLutador(T.Lutadores, G.first) != nullptr, (G.first + " existe").c_str(), __LINE__);
        if (!O.Chefe.empty())
        {
            const FLutador* Chefe = AcharLutador(T.Lutadores, O.Chefe);
            Conferir(Chefe && Chefe->Chefe, (O.Chefe + " é chefe").c_str(), __LINE__);
        }
    }

    // Uma fase de quatro ondas que trancam, a última com o Mestre Sombra: o Pátio como era até 27/12/2026.
    const FFase* Patio = AcharFase(Fases, 1);
    CONFERIR(Patio && Patio->Nome == "Pátio do Templo" && Patio->Comprimento == 9000.f && Patio->Mapa == "L_Fase1_Patio");
    if (!Patio) return;
    const std::vector<FOnda> DoPatio = LerOndas("Name,Fase,Ordem,Distancia,Inimigos,Chefe\na,1,1,1250,sombrax2,\nb,1,2,2875,sombrax3,\n"
        "c,1,3,4625,sombrax2 garrax1 brutox1,\nd,1,4,6625,sombrax2,mestreSombra\n", Erros);
    CONFERIR(DoPatio.size() == 4);
    if (DoPatio.size() != 4) return;
    CONFERIR(DoPatio[0].Distancia < DoPatio[1].Distancia && DoPatio[3].Chefe == "mestreSombra");
    CONFERIR(QuemNasce(DoPatio[2], 1).size() == 4);       // sombrax2 garrax1 brutox1
    CONFERIR(QuemNasce(DoPatio[2], 2).size() == 5);       // dois jogadores: um a mais...
    CONFERIR(QuemNasce(DoPatio[2], 2).back() == "sombra"); // ...do primeiro tipo
    FOnda SoChefe; SoChefe.Chefe = "feiticeiro";
    CONFERIR(QuemNasce(SoChefe, 1).empty() && QuemNasce(SoChefe, 2).size() == 1);
    // A entrada: ninguém nasce em cima de outro (a Unreal o empurrava para cima da cabeça dele).
    CONFERIR(LadoLivreNaEntrada(100.f, {}, 450.f) == 100.f);
    CONFERIR(LadoLivreNaEntrada(100.f, {FPlano{300.f, 100.f}}, 450.f) == 100.f);      // está longe no caminho: não atrapalha
    const float Desviou = LadoLivreNaEntrada(100.f, {FPlano{0.f, 120.f}}, 450.f);
    CONFERIR(std::fabs(Desviou - 120.f) >= EspacoNaEntrada && std::fabs(Desviou) <= 450.f);
    // Na beira, desvia para dentro.
    const float DaBeira = LadoLivreNaEntrada(440.f, {FPlano{0.f, 440.f}}, 450.f);
    CONFERIR(DaBeira <= 440.f - EspacoNaEntrada && DaBeira >= -450.f);
    // Cheio de ponta a ponta: fica no lugar sorteado.
    std::vector<FPlano> Cheio;
    for (float Y = -450.f; Y <= 450.f; Y += 100.f) { Cheio.push_back(FPlano{0.f, Y}); }
    CONFERIR(LadoLivreNaEntrada(30.f, Cheio, 450.f) == 30.f);
    // Até 4 jogadores: um a mais por jogador, revezando os tipos da onda; acima de 4 não cresce.
    const std::vector<std::string> Quatro = QuemNasce(DoPatio[2], 4);
    CONFERIR(Quatro.size() == 7 && Quatro[4] == "sombra" && Quatro[5] == "garra" && Quatro[6] == "bruto");
    CONFERIR(QuemNasce(DoPatio[2], 9).size() == 7);
    CONFERIR(QuemNasce(SoChefe, 4).size() == 3);

    // Andar a fase inteira.
    FEstadoDaFase E;
    const float C = Patio->Comprimento;
    CONFERIR(AvancarFase(E, DoPatio, C, 100, 100, 0) == EEventoDaFase::Nada);
    CONFERIR(AvancarFase(E, DoPatio, C, DoPatio[0].Distancia, 500, 0) == EEventoDaFase::OndaComecou);
    CONFERIR(E.Travado);
    PERTO(E.CentroDaArena, LarguraDaArena * 0.5f);          // perto do começo, a arena não passa do início
    float Min = 0, Max = 0;
    LimitesDoJogador(E, C, Min, Max);
    CONFERIR(Min >= 0.f && Max <= LarguraDaArena && Max > Min);
    // Quem é jogado longe para na parede da arena, aonde o monge ainda alcança; quem apanhou lá fora não vai mais longe.
    const float Parede = E.CentroDaArena + LarguraDaArena * 0.5f;
    PERTO(EixoDoJogado(E, Parede - 100.f, Parede - 40.f), Parede - 40.f);
    PERTO(EixoDoJogado(E, Parede - 10.f, Parede + 60.f), Parede);
    PERTO(EixoDoJogado(E, Parede + 150.f, Parede + 220.f), Parede + 150.f);
    PERTO(EixoDoJogado(E, Parede + 150.f, Parede + 90.f), Parede + 90.f);
    PERTO(EixoDoJogado(E, 10.f, -50.f), E.CentroDaArena - LarguraDaArena * 0.5f);
    // Quem atira de longe recua, mas não além de onde o monge chega: a onda ficaria presa.
    LimitesDoJogador(E, C, Min, Max);
    PERTO(EixoNaArena(E, Parede + 550.f), Max);
    PERTO(EixoNaArena(E, -900.f), Min);
    PERTO(EixoNaArena(E, E.CentroDaArena + 300.f), E.CentroDaArena + 300.f);
    // A porta fechou com alguém ainda lá fora: ele é trazido para dentro, aos poucos, e quem já está dentro não se mexe.
    PERTO(EixoComPortaFechada(E, Parede + 175.f, 12.f), Parede + 163.f);
    PERTO(EixoComPortaFechada(E, Parede - 15.f, 30.f), Parede - FolgaDaPorta);
    PERTO(EixoComPortaFechada(E, Parede - 60.f, 12.f), Parede - 60.f);
    PERTO(EixoComPortaFechada(E, E.CentroDaArena - LarguraDaArena * 0.5f - 50.f, 12.f), E.CentroDaArena - LarguraDaArena * 0.5f - 38.f);
    CONFERIR(AvancarFase(E, DoPatio, C, 5000, 5000, 2) == EEventoDaFase::Nada);   // travado: não pula onda
    CONFERIR(AvancarFase(E, DoPatio, C, 1300, 1300, 0) == EEventoDaFase::OndaVencida);
    CONFERIR(!E.Travado && E.Onda == 1);
    PERTO(EixoDoJogado(E, Parede - 10.f, Parede + 60.f), Parede + 60.f);      // sem arena, voa livre
    PERTO(EixoNaArena(E, Parede + 550.f), Parede + 550.f);
    PERTO(EixoComPortaFechada(E, Parede + 175.f, 12.f), Parede + 175.f);
    LimitesDoJogador(E, C, Min, Max);
    CONFERIR(Min == 0.f && Max == C);
    for (int i = 1; i < 3; ++i)
    {
        AvancarFase(E, DoPatio, C, DoPatio[static_cast<size_t>(i)].Distancia, DoPatio[static_cast<size_t>(i)].Distancia, 0);
        AvancarFase(E, DoPatio, C, DoPatio[static_cast<size_t>(i)].Distancia, DoPatio[static_cast<size_t>(i)].Distancia, 0);
    }
    CONFERIR(E.Onda == 3);
    CONFERIR(AvancarFase(E, DoPatio, C, 8900, 8900, 0) == EEventoDaFase::OndaComecou);   // o chefe
    PERTO(E.CentroDaArena, C - LarguraDaArena * 0.5f);      // perto do fim, a arena não passa do fim
    CONFERIR(AvancarFase(E, DoPatio, C, 8900, 8900, 0) == EEventoDaFase::CaminhoLivre);
    CONFERIR(AvancarFase(E, DoPatio, C, 8700, 8700, 0) == EEventoDaFase::Nada);
    CONFERIR(AvancarFase(E, DoPatio, C, 8850, 8850, 0) == EEventoDaFase::FaseConcluida);
    CONFERIR(AvancarFase(E, DoPatio, C, 8950, 8950, 0) == EEventoDaFase::Nada);         // só uma vez

    // A sala de treino não tem ondas: conclui no fim.
    FEstadoDaFase Treino;
    CONFERIR(AvancarFase(Treino, OndasDaFase(Ondas, 0), 10000, 9900, 9900, 0) == EEventoDaFase::FaseConcluida);

    // Tabela com erro.
    std::vector<std::string> ErrosRuins;
    LerOndas("Name,Fase,Ordem,Distancia,Inimigos,Chefe\na,1,1,100,sombra2,\nb,1,2,200,sombrax0,\n", ErrosRuins);
    CONFERIR(ErrosRuins.size() == 2);
}

// O caminho vivo (docs/caminho-vivo.md): inimigos que já estavam lá, emboscada, corrida, cerco e chefe menor.
void CaminhoVivo()
{
    CasoAtual = "caminho vivo";
    std::vector<std::string> Erros;
    const std::vector<FOnda> Ondas = LerOndas(LerArquivo("Data/Ondas.csv"), Erros);
    const std::vector<FOnda> Mata = OndasDaFase(Ondas, 2);
    CONFERIR(Erros.empty() && Mata.size() == 8);
    if (Mata.size() != 8) return;
    const std::vector<FOnda> Patio = OndasDaFase(Ondas, 1);
    CONFERIR(Patio.size() == 5);
    if (Patio.size() != 5) return;
    // As regras do desenho: nunca duas lutas seguidas do mesmo jeito, e a tela tranca no máximo duas vezes além do chefe.
    for (const std::vector<FOnda>& Lutas : {Patio, Mata})
    {
        int Trancas = 0;
        for (size_t i = 0; i < Lutas.size(); ++i)
        {
            CONFERIR(i == 0 || (Lutas[i].Tipo != Lutas[i - 1].Tipo || !Lutas[i].Chefe.empty()));
            CONFERIR(i == 0 || Lutas[i].Distancia > Lutas[i - 1].Distancia);
            Trancas += Tranca(Lutas[i]) && Lutas[i].Chefe.empty() ? 1 : 0;
            // Quem já estava ali tem lugar e o que fazer.
            if (JaEstavamAli(Lutas[i].Tipo))
                CONFERIR(!Lutas[i].Fazendo.empty() && Lutas[i].Lugares.size() >= QuemNasce(Lutas[i], 1).size());
            // Trancou sem chefe: algo fecha o caminho à vista.
            CONFERIR(!Tranca(Lutas[i]) || !Lutas[i].Chefe.empty() || !Lutas[i].Barreira.empty());
        }
        CONFERIR(Trancas <= 2 && Tranca(Lutas.back()) && FaseViva(Lutas));
    }
    CONFERIR(Mata.back().Chefe == "graoPresa" && Patio.back().Chefe == "mestreSombra");
    // Quem foge para avisar é um só, com qualquer grupo; o aviso é para a luta seguinte.
    CONFERIR(Patio[2].Tipo == ETipoDeLuta::Fuga && JaEstavamAli(ETipoDeLuta::Fuga) && !Tranca(Patio[2]));
    CONFERIR(QuemNasce(Patio[2], 4) == std::vector<std::string>{"garra"});
    CONFERIR(Patio[3].Tipo == ETipoDeLuta::ChefeMenor && Patio[3].Inimigos[0].first == "bruto" && !Patio[3].NomeDoChefe.empty());
    // Calado a tempo, ele não volta: a luta seguinte tem um a menos do tipo dele, e só um.
    const std::vector<std::string> Avisados = QuemNasce(Patio[3], 1);
    const std::vector<std::string> SemAviso = SemQuemFoiCalado(Avisados, "garra");
    CONFERIR(std::count(Avisados.begin(), Avisados.end(), std::string("garra")) == 1 && SemAviso.size() == Avisados.size() - 1);
    CONFERIR(std::count(SemAviso.begin(), SemAviso.end(), std::string("garra")) == 0 && SemAviso[0] == "bruto");
    CONFERIR(SemQuemFoiCalado({"garra", "garra"}, "garra").size() == 1 && SemQuemFoiCalado(Avisados, "lobo") == Avisados);
    CONFERIR(SemQuemFoiCalado(Avisados, "") == Avisados);
    // Some quando já não se vê; antes disso, ainda dá para derrubar.
    CONFERIR(!FugiuDeVez(5000.f, 5000.f - LarguraDaArena * 0.5f) && FugiuDeVez(5000.f, 5000.f - DistanciaDaFuga - 1.f) && !FugiuDeVez(4000.f, 5000.f));
    // O chefe menor é um só, com qualquer grupo: quem vem a mais são os outros da luta.
    const std::vector<std::string> ComQuatro = QuemNasce(Mata[5], 4);
    CONFERIR(Mata[5].Tipo == ETipoDeLuta::ChefeMenor && std::count(ComQuatro.begin(), ComQuatro.end(), std::string("bruto")) == 1 && ComQuatro.size() == 6);
    CONFERIR(FaseViva(Mata) && FaseViva(OndasDaFase(Ondas, 3)) && FaseViva(OndasDaFase(Ondas, 4)));
    // Tabela sem as colunas novas: a luta é o cerco de sempre.
    const std::vector<FOnda> Antiga = LerOndas("Name,Fase,Ordem,Distancia,Inimigos,Chefe\na,1,1,100,sombrax2,\n", Erros);
    CONFERIR(Antiga.size() == 1 && Antiga[0].Tipo == ETipoDeLuta::Cerco && Tranca(Antiga[0]) && Antiga[0].Lugares.empty());
    std::vector<std::string> Ruins;
    LerOndas("Name,Fase,Ordem,Distancia,Inimigos,Chefe,Tipo,Fazendo,Lugares\na,1,1,100,sombrax2,,festa,,\n"
             "b,1,2,200,sombrax2,,ocupados,dormir,0:0\nc,1,3,300,sombrax2,,ocupados,comer,0;0\n", Ruins);
    CONFERIR(Ruins.size() == 3);

    // Uma fase pequena: ocupados em 1000, emboscada em 3000, cerco em 5000, ocupados em 9000.
    auto Luta = [](float Onde, ETipoDeLuta Tipo) { FOnda O; O.Distancia = Onde; O.Tipo = Tipo; O.Inimigos = {{"sombra", 2}}; return O; };
    const std::vector<FOnda> F = {Luta(1000, ETipoDeLuta::Ocupados), Luta(3000, ETipoDeLuta::Emboscada),
                                  Luta(5000, ETipoDeLuta::Cerco), Luta(9000, ETipoDeLuta::Ocupados)};
    const float C = 12000;
    FEstadoDaFase E;
    // São postos no lugar muito antes de se ver; os de longe esperam, e cada um só uma vez.
    CONFERIR(QuemPorNoLugar(E, F, 0.f) == 0 && QuemPorNoLugar(E, F, 0.f) == -1);
    CONFERIR(QuemPorNoLugar(E, F, 9000.f - AntesDeVer - 10.f) == -1 && QuemPorNoLugar(E, F, 9000.f - AntesDeVer) == 3);
    // Enquanto não notam, nada acontece; notaram, a luta começa sem trancar.
    CONFERIR(AvancarFase(E, F, C, 700, 700, 2) == EEventoDaFase::Nada && !E.Solta);
    CONFERIR(AvancarFase(E, F, C, 700, 700, 2, true) == EEventoDaFase::Notaram && E.Solta && !E.Travado);
    CONFERIR(AvancarFase(E, F, C, 900, 900, 1, true) == EEventoDaFase::Nada);
    float Min = 0, Max = 0;
    LimitesDoJogador(E, C, Min, Max);
    CONFERIR(Min == 0.f && Max == C);
    CONFERIR(AvancarFase(E, F, C, 900, 900, 0) == EEventoDaFase::OndaVencida && E.Onda == 1 && !E.Solta);
    // A emboscada nasce em volta, sem trancar. Quem passa correndo até a próxima a deixa para trás.
    CONFERIR(AvancarFase(E, F, C, 2900, 2900, 0) == EEventoDaFase::Nada);
    CONFERIR(AvancarFase(E, F, C, 3000, 3000, 0) == EEventoDaFase::OndaComecou && E.Solta && !E.Travado && E.Onda == 1);
    CONFERIR(AvancarFase(E, F, C, 4900, 4900, 2) == EEventoDaFase::Nada);
    CONFERIR(AvancarFase(E, F, C, 5000, 5000, 2) == EEventoDaFase::OndaComecou && E.Onda == 2 && E.Travado && !E.Solta);
    CONFERIR(AvancarFase(E, F, C, 5000, 5000, 0) == EEventoDaFase::OndaVencida && !E.Travado);
    // Mortos antes de notar (jogaram alguém neles): conta como vencida.
    CONFERIR(AvancarFase(E, F, C, 8300, 8300, 0) == EEventoDaFase::Notaram);
    CONFERIR(AvancarFase(E, F, C, 8300, 8300, 0) == EEventoDaFase::CaminhoLivre && E.Onda == 4);
    CONFERIR(AvancarFase(E, F, C, 11900, 11900, 0) == EEventoDaFase::FaseConcluida);
    // Passou sem ser visto por quem estava ocupado: a luta seguinte vale do mesmo jeito.
    FEstadoDaFase Quieto;
    QuemPorNoLugar(Quieto, F, 0.f);
    CONFERIR(AvancarFase(Quieto, F, C, 3000, 3000, 2) == EEventoDaFase::OndaComecou && Quieto.Onda == 1);

    // Notar: de frente, de longe; de costas, só de perto; levou, na hora.
    CONFERIR(NotaOMonge(DistanciaParaNotar - 1.f, 1.f) && !NotaOMonge(DistanciaParaNotar + 1.f, 1.f));
    CONFERIR(!NotaOMonge(DistanciaDeCostas + 1.f, -1.f) && NotaOMonge(DistanciaDeCostas - 1.f, -1.f));
    CONFERIR(DistanciaDeCostas < DistanciaParaNotar && DistanciaParaNotar < AntesDeVer);
    // Quem ficou longe para trás desiste; quem está perto, ou adiante, não.
    CONFERIR(DesisteDoGrupo(1000.f, 1000.f + DistanciaParaDesistir + 1.f) && !DesisteDoGrupo(1000.f, 2000.f) && !DesisteDoGrupo(9000.f, 1000.f));
    // A corrida: do gatilho dela até a luta seguinte trancar.
    const std::vector<FOnda> Corre = {Luta(1000, ETipoDeLuta::Correndo), Luta(2500, ETipoDeLuta::ChefeMenor)};
    FEstadoDaFase R;
    CONFERIR(!NaCorrida(R, Corre, 900.f));
    CONFERIR(AvancarFase(R, Corre, C, 1000, 1000, 0) == EEventoDaFase::OndaComecou && NaCorrida(R, Corre, 1000.f));
    CONFERIR(AvancarFase(R, Corre, C, 1500, 1500, 0) == EEventoDaFase::OndaVencida && NaCorrida(R, Corre, 1600.f));
    CONFERIR(AvancarFase(R, Corre, C, 2500, 2500, 0) == EEventoDaFase::OndaComecou && R.Travado && !NaCorrida(R, Corre, 2500.f));
    CONFERIR(VidaDoChefeMenor(1) > 1.5f && VidaDoChefeMenor(4) > VidaDoChefeMenor(1));
}

// O puzzle do Bambuzal (PC-101): três trilhas iguais, e só numa as lanternas balançam contra o vento.
void CaminhoDaNevoa()
{
    CasoAtual = "caminho da névoa";
    FAleatorio Sorte(7);
    int Vezes[TrilhasDaNevoa] = {};
    for (int i = 0; i < 300; ++i)
    {
        const FPuzzleDaNevoa P = ComecarNevoa(Sorte);
        CONFERIR(P.Certa >= 0 && P.Certa < TrilhasDaNevoa);
        ++Vezes[P.Certa];
    }
    for (int V : Vezes) CONFERIR(V > 60);       // nenhuma é a de sempre

    FPuzzleDaNevoa P;
    P.Certa = 1;
    // Antes de alguém chegar à clareira, o relógio não anda e nenhuma trilha vale.
    CONFERIR(!AvancarNevoa(P, 100.f).AbriuSozinho && EntrarNaTrilha(P, 1) == EEventoDaNevoa::Nada && !P.Aberto);
    AcordarNevoa(P);
    // Errar devolve ao começo; os dois primeiros erros chamam lobos, do terceiro em diante, não.
    CONFERIR(EntrarNaTrilha(P, 0) == EEventoDaNevoa::ErradaComLobos);
    CONFERIR(EntrarNaTrilha(P, 2) == EEventoDaNevoa::ErradaComLobos);
    CONFERIR(EntrarNaTrilha(P, 0) == EEventoDaNevoa::Errada && P.Erros == 3 && P.Certa == 1 && !P.Aberto);
    CONFERIR(EntrarNaTrilha(P, -1) == EEventoDaNevoa::Nada && EntrarNaTrilha(P, TrilhasDaNevoa) == EEventoDaNevoa::Nada);
    CONFERIR(EntrarNaTrilha(P, 1) == EEventoDaNevoa::Resolvido && P.Aberto && P.ComPremio);
    CONFERIR(EntrarNaTrilha(P, 0) == EEventoDaNevoa::Nada && P.Erros == 3);

    // Ninguém fica preso: a dica e a abertura, nas mesmas horas dos sinos.
    FPuzzleDaNevoa Q;
    Q.Certa = 2;
    AcordarNevoa(Q);
    CONFERIR(!AvancarNevoa(Q, TempoDaDica - 0.1f).AcendeuDica && TrilhaDaDica(Q) == -1);
    CONFERIR(AvancarNevoa(Q, 0.2f).AcendeuDica && TrilhaDaDica(Q) == 2 && !AvancarNevoa(Q, 0.2f).AcendeuDica);
    CONFERIR(AvancarNevoa(Q, TempoDeAbrir).AbriuSozinho && Q.Aberto && !Q.ComPremio && TrilhaDaDica(Q) == -1);
    CONFERIR(!AvancarNevoa(Q, 1.f).AbriuSozinho);

    // As lanternas: a certa vai para onde o vento não vai, com o mesmo tanto e o mesmo ritmo das outras.
    CONFERIR(InclinacaoDaLanterna(P, 0, 0.f) > 0.f && InclinacaoDaLanterna(P, 1, 0.f) < 0.f);
    for (float T = 0; T < 20; T += 0.13f)
    {
        CONFERIR(InclinacaoDaLanterna(P, 0, T) >= InclinacaoMinima && InclinacaoDaLanterna(P, 1, T) <= -InclinacaoMinima);
        CONFERIR(std::fabs(InclinacaoDaLanterna(P, 0, T) + InclinacaoDaLanterna(P, 1, T)) < 1e-3f);
    }
}

void BeiraQueCai()
{
    CasoAtual = "a beira que cai";
    // Quatro lajes, uma a cada 3 m. A pisada pega a de pé mais perto, dentro do alcance; ela treme antes de cair.
    FBeira B = ComecarBeira({ 0.f, 300.f, 600.f, 900.f });
    CONFERIR(PisarNaBeira(B, 5000.f) == -1);                        // longe da beira, nada treme
    CONFERIR(PisarNaBeira(B, 340.f) == 1 && LajesDePe(B) == 4);     // treme, mas ainda segura
    CONFERIR(PisarNaBeira(B, 340.f) == -1);                         // uma de cada vez
    CONFERIR(AvancarBeira(B, TempoDeTremer - 0.1f) == -1 && LajesDePe(B) == 4);
    CONFERIR(AvancarBeira(B, 0.2f) == 1 && LajesDePe(B) == 3 && !B.DePe[1]);
    CONFERIR(AvancarBeira(B, 10.f) == -1);                          // caiu uma vez só
    // A que já caiu não treme de novo: a pisada no mesmo lugar pega a vizinha.
    CONFERIR(PisarNaBeira(B, 340.f) == 2);
    CONFERIR(AvancarBeira(B, 1e6f) == 2);
    // Até a última; depois, a pisada não derruba mais nada.
    CONFERIR(PisarNaBeira(B, 0.f) == 0 && AvancarBeira(B, 5.f) == 0);
    CONFERIR(PisarNaBeira(B, 900.f) == 3 && AvancarBeira(B, 5.f) == 3 && LajesDePe(B) == 0);
    CONFERIR(PisarNaBeira(B, 0.f) == -1);
    // Sem laje nenhuma, tudo responde em paz.
    FBeira Vazia = ComecarBeira({});
    CONFERIR(PisarNaBeira(Vazia, 0.f) == -1 && AvancarBeira(Vazia, 1.f) == -1 && LajesDePe(Vazia) == 0);
}

void QuatroSelos()
{
    CasoAtual = "os quatro selos da torre";
    const EGolpeDoSelo Ordem[] = { EGolpeDoSelo::Fraco, EGolpeDoSelo::Forte, EGolpeDoSelo::Arremesso, EGolpeDoSelo::Poder };
    FPuzzleDosSelos P;
    // Dormindo, nada quebra e nenhum selo está aceso.
    CONFERIR(BaterNoSelo(P, 0, EGolpeDoSelo::Fraco) == EEventoDosSelos::Nada && SeloAceso(P) == -1);
    AcordarSelos(P);
    for (int k = 0; k < QuantosSelos; ++k) CONFERIR(GolpeDoSelo(k) == Ordem[k]);
    CONFERIR(SeloAceso(P) == 0 && !PedeAlguemParaArremessar(P) && !PedeChi(P));

    // Só o aceso responde: bater nos outros, no meio de uma luta, não custa nada.
    CONFERIR(BaterNoSelo(P, 1, EGolpeDoSelo::Forte) == EEventoDosSelos::Nada && BaterNoSelo(P, 3, EGolpeDoSelo::Fraco) == EEventoDosSelos::Nada);
    CONFERIR(BaterNoSelo(P, -1, EGolpeDoSelo::Fraco) == EEventoDosSelos::Nada && BaterNoSelo(P, QuantosSelos, EGolpeDoSelo::Fraco) == EEventoDosSelos::Nada);
    CONFERIR(P.Erros == 0 && P.Passo == 0);

    // O golpe errado no aceso é um erro só por sequência, e não apaga o que já quebrou.
    CONFERIR(BaterNoSelo(P, 0, EGolpeDoSelo::Fraco) == EEventoDosSelos::Quebrou && SeloAceso(P) == 1);
    CONFERIR(BaterNoSelo(P, 1, EGolpeDoSelo::Fraco) == EEventoDosSelos::Errado && P.Erros == 1);
    AvancarSelos(P, 0.4f);
    CONFERIR(BaterNoSelo(P, 1, EGolpeDoSelo::Fraco) == EEventoDosSelos::Nada && P.Erros == 1);
    // Quem emenda o golpe certo logo depois do errado acerta.
    CONFERIR(BaterNoSelo(P, 1, EGolpeDoSelo::Forte) == EEventoDosSelos::Quebrou && P.Passo == 2);
    CONFERIR(PedeAlguemParaArremessar(P) && !PedeChi(P));
    AvancarSelos(P, JanelaDoMesmoToque + 0.1f);
    CONFERIR(BaterNoSelo(P, 2, EGolpeDoSelo::Poder) == EEventoDosSelos::Errado && P.Erros == 2);
    CONFERIR(BaterNoSelo(P, 2, EGolpeDoSelo::Arremesso) == EEventoDosSelos::Quebrou);
    CONFERIR(!PedeAlguemParaArremessar(P) && PedeChi(P));
    CONFERIR(BaterNoSelo(P, 3, EGolpeDoSelo::Poder) == EEventoDosSelos::Resolvido && P.Aberto && P.ComPremio);
    CONFERIR(SeloAceso(P) == -1 && !PedeChi(P) && BaterNoSelo(P, 3, EGolpeDoSelo::Poder) == EEventoDosSelos::Nada);

    // Ninguém fica preso: a dica aos 40 s, uma vez, e a porta aos 90 s, sem prêmio.
    FPuzzleDosSelos D;
    CONFERIR(!AvancarSelos(D, 100.f).AbriuSozinho && !D.Aberto);
    AcordarSelos(D);
    CONFERIR(!AvancarSelos(D, TempoDaDica - 0.1f).AcendeuDica && !MostraODesenho(D));
    CONFERIR(AvancarSelos(D, 0.2f).AcendeuDica && MostraODesenho(D) && !AvancarSelos(D, 0.2f).AcendeuDica);
    CONFERIR(AvancarSelos(D, TempoDeAbrir).AbriuSozinho && D.Aberto && !D.ComPremio && SeloAceso(D) == -1);
    CONFERIR(!AvancarSelos(D, 1.f).AbriuSozinho);

    // O que cada golpe do monge é para o selo: o que gasta chi (ou voa) é poder; o que derruba ou lança é forte; o resto é fraco.
    FGolpe G;
    CONFERIR(QueGolpeE(G) == EGolpeDoSelo::Fraco);
    G.Derruba = true;
    CONFERIR(QueGolpeE(G) == EGolpeDoSelo::Forte);
    G.Derruba = false;
    G.Lanca = 1400.f;
    CONFERIR(QueGolpeE(G) == EGolpeDoSelo::Forte);
    G.Chi = 30;
    CONFERIR(QueGolpeE(G) == EGolpeDoSelo::Poder);
    G = FGolpe();
    G.Tipo = ETipoGolpe::Projetil;
    CONFERIR(QueGolpeE(G) == EGolpeDoSelo::Poder);

    // Brigando ao pé do selo, o golpe que sobra nele não é erro; o golpe certo continua valendo.
    FPuzzleDosSelos L;
    AcordarSelos(L);
    CONFERIR(BaterNoSelo(L, 0, EGolpeDoSelo::Forte, true) == EEventoDosSelos::Nada && L.Erros == 0);
    CONFERIR(BaterNoSelo(L, 0, EGolpeDoSelo::Fraco, true) == EEventoDosSelos::Quebrou);
}

void QuatroComportas()
{
    CasoAtual = "as quatro comportas";
    // O sorteio: sempre duas ou três batidas para sair, e não é sempre o mesmo.
    FAleatorio Sorte(11);
    std::set<int> Comecos;
    for (int i = 0; i < 300; ++i)
    {
        const FPuzzleDasComportas S = ComecarComportas(Sorte);
        const int Faltam = BatidasQueFaltam(S);
        CONFERIR(Faltam >= 2 && Faltam <= 3 && CamarasCheias(S) > 0 && !S.Aberto && !S.Acordado);
        PERTO(S.Altura, CamarasCheias(S) / 4.f);
        int Desenho = 0;
        for (int k = 0; k < QuantasComportas; ++k) Desenho |= S.Cheia[k] ? 1 << k : 0;
        Comecos.insert(Desenho);
    }
    CONFERIR(Comecos.size() == 10);                 // 6 pares e 4 trios

    // Bater vira a câmara e a seguinte; a última, só a dela. Antes de alguém chegar, nada.
    FPuzzleDasComportas P;
    CONFERIR(BaterNaComporta(P, 0) == EEventoDasComportas::Nada && CamarasCheias(P) == 4);
    AcordarComportas(P);
    CONFERIR(BaterNaComporta(P, 0) == EEventoDasComportas::Virou && !P.Cheia[0] && !P.Cheia[1] && P.Cheia[2] && P.Cheia[3]);
    // A sequência de socos na mesma comporta é uma batida só; noutra, vale na hora.
    AvancarComportas(P, 0.4f);
    CONFERIR(BaterNaComporta(P, 0) == EEventoDasComportas::Nada && P.Batidas == 1);
    CONFERIR(BaterNaComporta(P, 3) == EEventoDasComportas::Virou && P.Cheia[2] && !P.Cheia[3] && P.Batidas == 2);
    AvancarComportas(P, JanelaDoMesmoToque + 0.1f);
    CONFERIR(BaterNaComporta(P, 3) == EEventoDasComportas::Virou && P.Cheia[3]);       // duas vezes: volta ao que era
    CONFERIR(BatidasQueFaltam(P) == 1);
    CONFERIR(BaterNaComporta(P, -1) == EEventoDasComportas::Nada && BaterNaComporta(P, QuantasComportas) == EEventoDasComportas::Nada);
    CONFERIR(BaterNaComporta(P, 2) == EEventoDasComportas::Resolvido && P.Aberto && P.ComPremio && CamarasCheias(P) == 0);
    CONFERIR(BaterNaComporta(P, 1) == EEventoDasComportas::Nada && CamarasCheias(P) == 0);

    // Seguindo a dica, sai no número certo de batidas, de qualquer começo.
    for (int i = 0; i < 50; ++i)
    {
        FPuzzleDasComportas D = ComecarComportas(Sorte);
        AcordarComportas(D);
        CONFERIR(ComportaDaDica(D) == -1);
        CONFERIR(AvancarComportas(D, TempoDaDica + 0.1f).AcendeuDica);
        for (int Faltam = BatidasQueFaltam(D); Faltam > 0; --Faltam)
        {
            CONFERIR(BatidasQueFaltam(D) == Faltam);
            CONFERIR(BaterNaComporta(D, ComportaDaDica(D)) == (Faltam > 1 ? EEventoDasComportas::Virou : EEventoDasComportas::Resolvido));
        }
        CONFERIR(D.Aberto && ComportaDaDica(D) == -1);
    }

    // A água do caminho segue as câmaras devagar, um andar por TempoDaAgua, e também desce depois de aberto.
    PERTO(P.Altura, 1.f - (JanelaDoMesmoToque + 0.5f) / (4.f * TempoDaAgua));
    for (int i = 0; i < 100; ++i) AvancarComportas(P, 0.1f);
    PERTO(P.Altura, 0.f);

    // O tempo abre sozinho, sem prêmio, e esvazia tudo.
    FPuzzleDasComportas Q;
    AcordarComportas(Q);
    CONFERIR(AvancarComportas(Q, TempoDeAbrir).AbriuSozinho && Q.Aberto && !Q.ComPremio && CamarasCheias(Q) == 0);
    CONFERIR(!AvancarComportas(Q, 1.f).AbriuSozinho);
}

void Vidas()
{
    CasoAtual = "vidas e itens";
    CONFERIR(DepoisDaMorte(1.0f, 2) == EDepoisDaMorte::Esperar);
    CONFERIR(DepoisDaMorte(1.7f, 2) == EDepoisDaMorte::Renascer);
    CONFERIR(DepoisDaMorte(1.7f, 0) == EDepoisDaMorte::Fora);
    FSituacaoDoJogador Morto; Morto.Vivo = false; Morto.Vidas = 0;
    FSituacaoDoJogador Vivo;
    FSituacaoDoJogador Esperando; Esperando.Vivo = false; Esperando.Vidas = 1;
    CONFERIR(FimDeJogo({ Morto }));
    CONFERIR(!FimDeJogo({ Morto, Vivo }));          // o parceiro segura a fase
    CONFERIR(!FimDeJogo({ Morto, Esperando }));
    CONFERIR(!FimDeJogo({}));

    FAleatorio Rng(17);
    int Itens = 0, Chas = 0;
    for (int i = 0; i < 10000; ++i)
    {
        const EItem Item = SortearItem(false, true, Rng);
        Itens += Item != EItem::Nenhum ? 1 : 0;
        Chas += Item == EItem::Cha ? 1 : 0;
    }
    CONFERIR(Itens > 1200 && Itens < 1600);         // 14%
    CONFERIR(Chas == Itens);                        // alguém precisa de vida: só chá
    CONFERIR(SortearItem(false, false, Rng) != EItem::Cha);
    bool ChefeSoltou = false;
    for (int i = 0; i < 1000; ++i) ChefeSoltou = ChefeSoltou || SortearItem(true, true, Rng) != EItem::Nenhum;
    CONFERIR(!ChefeSoltou);

    float Vida = 80; FCombo Combo; Combo.Chi = 70;
    PegarItem(EItem::Cha, Vida, 100, Combo);
    PERTO(Vida, 100.f);                             // não passa do máximo
    PegarItem(EItem::Pergaminho, Vida, 100, Combo);
    CONFERIR(Combo.Chi == ChiMaximo && Combo.Pontos == 2 * PontosDoItem);
}
void Progresso()
{
    CasoAtual = "progresso";
    // Vazio, lixo e valores fora da faixa viram padrão; o resto é ignorado.
    const FProgresso Vazio = LerProgresso("");
    CONFERIR(Vazio.FaseAlcancada == 1 && Vazio.Recorde == 0 && Vazio.Dificuldade == ENivelDeDificuldade::Normal);
    CONFERIR(Vazio.Opcoes.Tremor && Vazio.Opcoes.Sangue);
    const FProgresso Lixo = LerProgresso("\x01\x02 nada=aqui\nfase=99\nrecorde=-5\nmusica=7\nefeitos=abc\ndificuldade=impossivel\n"
                                         "tremor=talvez\nchave sem igual\n=\nqualidade=media\r\n");
    CONFERIR(Lixo.FaseAlcancada == UltimaFase);       // preso na última fase
    CONFERIR(Lixo.Recorde == 0);                      // negativo não entra
    PERTO(Lixo.Opcoes.Musica, 1.f);                   // preso em 0..1
    PERTO(Lixo.Opcoes.Efeitos, 0.8f);                 // inválido: padrão
    CONFERIR(Lixo.Dificuldade == ENivelDeDificuldade::Normal);
    CONFERIR(Lixo.Opcoes.Tremor);
    CONFERIR(Lixo.Opcoes.Qualidade == EQualidade::Media);   // com \r do Windows
    CONFERIR(LerProgresso("fase=0").FaseAlcancada == 1);

    // Escrever e ler devolve o mesmo.
    FProgresso P;
    P.FaseAlcancada = 3; P.Recorde = 123456; P.Dificuldade = ENivelDeDificuldade::Dificil;
    P.Opcoes.Musica = 0.3f; P.Opcoes.Tremor = false; P.Opcoes.Sangue = false; P.Opcoes.Qualidade = EQualidade::Media;
    P.Estatisticas.Finalizacoes = 42; P.Estatisticas.TempoJogado = 3600;
    const FProgresso Volta = LerProgresso(EscreverProgresso(P));
    // Inteiro só com a última linha "fim=1": um pedaço do começo (gravação cortada) não vale como salvo.
    const std::string Inteiro = EscreverProgresso(P);
    CONFERIR(ProgressoInteiro(Inteiro) && ProgressoInteiro(Inteiro + "\r\n"));
    CONFERIR(!ProgressoInteiro(Inteiro.substr(0, Inteiro.size() / 2)) && !ProgressoInteiro("") && !ProgressoInteiro("fim=10"));
    CONFERIR(!ProgressoInteiro("versao=5\nfase=3\n") && ProgressoInteiro("fim=1"));
    CONFERIR(Volta.FaseAlcancada == 3 && Volta.Recorde == 123456 && Volta.Dificuldade == ENivelDeDificuldade::Dificil);
    PERTO(Volta.Opcoes.Musica, 0.3f);
    CONFERIR(!Volta.Opcoes.Tremor && !Volta.Opcoes.Sangue && Volta.Opcoes.Qualidade == EQualidade::Media);
    CONFERIR(Volta.Estatisticas.Finalizacoes == 42 && Volta.Estatisticas.TempoJogado == 3600);

    // Fase alcançada nunca volta; recorde só sobe; apagar guarda as opções.
    RegistrarFaseAlcancada(P, 2);
    CONFERIR(P.FaseAlcancada == 3);
    RegistrarFaseAlcancada(P, 9);
    CONFERIR(P.FaseAlcancada == UltimaFase);
    CONFERIR(!RegistrarRecorde(P, 100));
    CONFERIR(RegistrarRecorde(P, 200000) && P.Recorde == 200000);
    P.Teclas.Perfis[0].Mudado = true;
    P.Teclas.Perfis[0].Tecla[0] = "K";
    ApagarProgresso(P);
    CONFERIR(P.FaseAlcancada == 1 && P.Recorde == 0 && P.Estatisticas.Finalizacoes == 0);
    CONFERIR(!P.Opcoes.Tremor && P.Opcoes.Qualidade == EQualidade::Media);
    CONFERIR(P.Teclas.Perfis[0].Mudado && P.Teclas.Perfis[0].Tecla[0] == "K");     // os botões trocados ficam

    PERTO(DificuldadeDoNivel(ENivelDeDificuldade::Facil).Vida, 0.7f);
    PERTO(DificuldadeDoNivel(ENivelDeDificuldade::Dificil).Dano, 1.4f);

    // Menu: "Continuar" e "Escolher fase" só depois da fase 1; o Desafio dos Quatro só depois de vencer.
    FProgresso Novo;
    auto Tem = [](const std::vector<EItemDoMenu>& Itens, EItemDoMenu Item)
    { return std::find(Itens.begin(), Itens.end(), Item) != Itens.end(); };
    std::vector<EItemDoMenu> Menu = ItensDoMenu(Novo);
    CONFERIR(Menu.size() == 12 && Menu.front() == EItemDoMenu::NovoJogo && Menu.back() == EItemDoMenu::Sair);
    CONFERIR(!Tem(Menu, EItemDoMenu::Continuar) && !Tem(Menu, EItemDoMenu::EscolherFase) && !Tem(Menu, EItemDoMenu::DesafioDosQuatro));
    CONFERIR(Tem(Menu, EItemDoMenu::SalaDeTreino) && Tem(Menu, EItemDoMenu::Sobrevivencia) && Tem(Menu, EItemDoMenu::Bestiario) && Tem(Menu, EItemDoMenu::Creditos)
             && Tem(Menu, EItemDoMenu::Placar) && Tem(Menu, EItemDoMenu::Trajes));
    // No console, o mesmo menu sem "Sair".
    const std::vector<EItemDoMenu> NoConsole = ItensDoMenu(Novo, EPlataforma::Console);
    CONFERIR(NoConsole.size() == 11 && !Tem(NoConsole, EItemDoMenu::Sair) && NoConsole.back() == EItemDoMenu::Creditos);
    Novo.FaseAlcancada = 2;
    Novo.FaseDaVolta = 2;
    Menu = ItensDoMenu(Novo);
    CONFERIR(Menu.size() == 14 && Menu[0] == EItemDoMenu::Continuar && Menu[1] == EItemDoMenu::NovoJogo
             && Menu[2] == EItemDoMenu::EscolherFase);
    Novo.Estatisticas.Vitorias = 1;
    Menu = ItensDoMenu(Novo);
    CONFERIR(Menu.size() == static_cast<size_t>(NumeroDeItensDoMenu) && Tem(Menu, EItemDoMenu::DesafioDosQuatro));
    // Nenhum repetido e todos com nome.
    for (size_t I = 0; I < Menu.size(); ++I)
    {
        CONFERIR(!NomeDoItemDoMenu(Menu[I]).empty());
        for (size_t J = I + 1; J < Menu.size(); ++J) CONFERIR(Menu[I] != Menu[J]);
    }
    CONFERIR(NomeDoItemDoMenu(EItemDoMenu::Bestiario) == "Bestiário");

    // De uma fase para a outra: pelo menos metade da vida.
    FJogadorSalvo Salvo; Salvo.Vida = 20;
    PERTO(VidaAoEntrarNaFase(Salvo, 100), 50.f);
    Salvo.Vida = 80;
    PERTO(VidaAoEntrarNaFase(Salvo, 100), 80.f);
    Salvo.Vida = 500;
    PERTO(VidaAoEntrarNaFase(Salvo, 120), 120.f);
}

void Escolha()
{
    CasoAtual = "escolha dos monges";
    FEscolha E;
    CONFERIR(!EscolhaPronta(E));
    CONFERIR(JogadoresNaEscolha(E) == 1);
    MudarMonge(E, 1, +1);
    CONFERIR(E.Monge[0] == 1);
    MudarMonge(E, 1, +1);
    CONFERIR(E.Monge[0] == 0);                         // dá a volta
    MudarMonge(E, 1, -1);
    CONFERIR(E.Monge[0] == 1);
    MudarMonge(E, 2, +1);
    CONFERIR(E.Monge[1] == 1);                         // o 2 não mexe sem entrar
    ConfirmarMonge(E, 2);
    CONFERIR(!E.Confirmou[1]);                         // nem confirma
    ConfirmarMonge(E, 1);
    MudarMonge(E, 1, +1);
    CONFERIR(E.Monge[0] == 1);                         // confirmado não muda
    CONFERIR(EscolhaPronta(E));
    CONFERIR(MongeDoJogador(E, 1) == "shen" && MongeDoJogador(E, 2).empty());

    EntrarJogador(E, 2);
    CONFERIR(MongeDoJogador(E, 2) == "long");          // entra no outro monge
    CONFERIR(!EscolhaPronta(E));                       // espera o 2 confirmar
    EntrarJogador(E, 4);
    CONFERIR(MongeDoJogador(E, 4) == "shen");          // o seguinte ao do 2
    EntrarJogador(E, 3);
    CONFERIR(MongeDoJogador(E, 3) == "shen");          // o seguinte ao do 2 (quem entrou antes dele na fila)
    CONFERIR(JogadoresNaEscolha(E) == 4);
    MudarMonge(E, 2, +1);
    CONFERIR(MongeDoJogador(E, 2) == "shen");          // podem ser todos o mesmo monge
    ConfirmarMonge(E, 2);
    ConfirmarMonge(E, 3);
    CONFERIR(!EscolhaPronta(E));                       // o 4 ainda não confirmou
    ConfirmarMonge(E, 4);
    CONFERIR(EscolhaPronta(E));
    EntrarJogador(E, 5);                               // não existe
    CONFERIR(JogadoresNaEscolha(E) == 4 && MongeDoJogador(E, 5).empty());

    // Voltar é de cada um: desfaz a confirmação, depois sai. Só o 1 volta ao menu.
    CONFERIR(VoltarNaEscolha(E, 3) && !E.Confirmou[2] && E.Entrou[2]);
    CONFERIR(VoltarNaEscolha(E, 3) && !E.Entrou[2]);
    CONFERIR(EscolhaPronta(E));                        // quem saiu não segura os outros
    CONFERIR(VoltarNaEscolha(E, 1) && !E.Confirmou[0]);
    CONFERIR(!VoltarNaEscolha(E, 1));
    CONFERIR(E.Entrou[0]);                             // o 1 nunca sai
}

void Controles()
{
    CasoAtual = "controles de até 4 jogadores";
    using A = EArranjoDosControles;
    // Sozinho: teclado e o controle 0.
    FDistribuicao D = DistribuirControles(1, 1, A::ControleNoUm);
    CONFERIR(D.Jogadores.size() == 1 && D.Jogadores[0].Teclado == ETeclado::Inteiro && D.Jogadores[0].Controle == 0);
    CONFERIR(!D.ControlesDepoisDoTeclado);
    // Sem controle o teclado já começa dividido, mesmo sozinho; dois sem controle: um em cada metade.
    D = DistribuirControles(0, 1, A::Dividido);
    CONFERIR(D.Jogadores[0].Teclado == ETeclado::Setas && D.Jogadores[0].Pode);
    D = DistribuirControles(0, 2, A::Dividido);
    CONFERIR(D.Jogadores[0].Teclado == ETeclado::Setas && D.Jogadores[1].Teclado == ETeclado::Wasd);
    CONFERIR(D.Jogadores[0].Pode && D.Jogadores[1].Pode);
    // Dividido, um controle ligado depois não dá lugar a um terceiro (espera a próxima partida).
    D = DistribuirControles(2, 3, A::Dividido);
    CONFERIR(!D.ControlesDepoisDoTeclado && D.Jogadores[1].Teclado == ETeclado::Wasd && !D.Jogadores[2].Pode);
    // Dois com um controle e o 1 no teclado: o 2 no controle 0.
    D = DistribuirControles(1, 2, A::TecladoSozinho);
    CONFERIR(D.ControlesDepoisDoTeclado && D.Jogadores[0].Controle == -1 && D.Jogadores[1].Controle == 0);
    CONFERIR(D.Jogadores[0].Teclado == ETeclado::Inteiro && D.Jogadores[1].Pode);
    // Dois com um controle e o controle com o 1: o 2 não tem com o que jogar.
    D = DistribuirControles(1, 2, A::ControleNoUm);
    CONFERIR(D.Jogadores[0].Controle == 0 && !D.Jogadores[1].Pode);
    // Quatro com três controles e o 1 no teclado; com quatro controles e o controle com o 1, cada um o seu.
    D = DistribuirControles(3, 4, A::TecladoSozinho);
    CONFERIR(D.Jogadores[3].Controle == 2 && D.Jogadores[3].Pode);
    D = DistribuirControles(4, 4, A::ControleNoUm);
    CONFERIR(!D.ControlesDepoisDoTeclado && D.Jogadores[0].Controle == 0 && D.Jogadores[3].Controle == 3);
    // Faltando controle, o último não pode.
    D = DistribuirControles(1, 3, A::TecladoSozinho);
    CONFERIR(D.Jogadores[1].Pode && !D.Jogadores[2].Pode);
    CONFERIR(DistribuirControles(9, 9, A::ControleNoUm).Jogadores.size() == 4);
    // O arranjo: sozinho, ele segue os controles; quem pega o controle 0 do 1 que joga no teclado vira o 2.
    CONFERIR(ArranjoDosControles(0, 1, A::ControleNoUm, false) == A::Dividido);
    CONFERIR(ArranjoDosControles(1, 1, A::Dividido, false) == A::ControleNoUm);
    CONFERIR(ArranjoDosControles(2, 1, A::TecladoSozinho, false) == A::ControleNoUm);   // o 2 saiu: o 1 volta ao controle
    CONFERIR(ArranjoDosControles(1, 1, A::ControleNoUm, true) == A::TecladoSozinho);
    CONFERIR(ArranjoDosControles(0, 1, A::ControleNoUm, true) == A::Dividido);          // sem controle não há novato nele
    // Com dois ou mais dentro, ninguém troca de aparelho: nem fase nova, nem controle que liga ou cai.
    CONFERIR(ArranjoDosControles(2, 2, A::TecladoSozinho, false) == A::TecladoSozinho);
    CONFERIR(ArranjoDosControles(1, 2, A::Dividido, false) == A::Dividido);
    CONFERIR(ArranjoDosControles(0, 3, A::ControleNoUm, false) == A::ControleNoUm);
    CONFERIR(ArranjoDosControles(1, 2, A::ControleNoUm, true) == A::ControleNoUm);      // novato só com o 1 sozinho
    // A tela da escolha: cada aparelho lido por conta própria.
    CONFERIR(TeclaNaEscolha("Gamepad_Special_Right", false).Comando == EComandoDaEscolha::Confirmar);
    CONFERIR(TeclaNaEscolha("Gamepad_FaceButton_Bottom", false).Comando == EComandoDaEscolha::Confirmar);
    CONFERIR(TeclaNaEscolha("Gamepad_FaceButton_Right", false).Comando == EComandoDaEscolha::Voltar);
    CONFERIR(TeclaNaEscolha("Gamepad_FaceButton_Right", true).Comando == EComandoDaEscolha::Confirmar);  // Nintendo
    CONFERIR(TeclaNaEscolha("Gamepad_FaceButton_Bottom", true).Comando == EComandoDaEscolha::Voltar);
    CONFERIR(TeclaNaEscolha("Gamepad_DPad_Left", false).Comando == EComandoDaEscolha::Esquerda);
    CONFERIR(TeclaNaEscolha("Gamepad_DPad_Down", false).Comando == EComandoDaEscolha::TrajeAbaixo);
    CONFERIR(TeclaNaEscolha("Gamepad_FaceButton_Top", false).Comando == EComandoDaEscolha::Aprendiz);
    CONFERIR(TeclaNaEscolha("Gamepad_FaceButton_Top", true).Comando == EComandoDaEscolha::Aprendiz);   // Nintendo
    CONFERIR(TeclaNaEscolha("Tab", false).Comando == EComandoDaEscolha::Aprendiz && !TeclaNaEscolha("Tab", false).DoWasd);
    CONFERIR(TeclaNaEscolha("L", false).Comando == EComandoDaEscolha::Aprendiz && TeclaNaEscolha("L", false).DoWasd);
    CONFERIR(TeclaNaEscolha("Gamepad_LeftShoulder", false).Comando == EComandoDaEscolha::Nenhum);
    CONFERIR(TeclaNaEscolha("Enter", false).Comando == EComandoDaEscolha::Confirmar && !TeclaNaEscolha("Enter", false).DoWasd);
    CONFERIR(TeclaNaEscolha("Escape", false).Comando == EComandoDaEscolha::Voltar);
    CONFERIR(TeclaNaEscolha("Right", false).Comando == EComandoDaEscolha::Direita);
    CONFERIR(TeclaNaEscolha("J", false).Comando == EComandoDaEscolha::Confirmar && TeclaNaEscolha("J", false).DoWasd);
    CONFERIR(TeclaNaEscolha("A", false).Comando == EComandoDaEscolha::Esquerda && TeclaNaEscolha("A", false).DoWasd);
    CONFERIR(TeclaNaEscolha("K", true).Comando == EComandoDaEscolha::Voltar);
    CONFERIR(TeclaNaEscolha("Q", false).Comando == EComandoDaEscolha::Nenhum && !TeclaNaEscolha("Q", false).DoWasd);
    // Console: sem teclado; cada jogador com o controle do usuário dele, mesmo com buraco (o 2 caiu).
    D = DistribuirControlesNoConsole({true, false, true}, 3);
    CONFERIR(!D.ControlesDepoisDoTeclado && D.Jogadores.size() == 3);
    CONFERIR(D.Jogadores[0].Controle == 0 && D.Jogadores[0].Teclado == ETeclado::Nenhum && D.Jogadores[0].Pode);
    CONFERIR(D.Jogadores[1].Controle == -1 && !D.Jogadores[1].Pode);
    CONFERIR(D.Jogadores[2].Controle == 2 && D.Jogadores[2].Pode);
    D = DistribuirControlesNoConsole({}, 1);
    CONFERIR(D.Jogadores.size() == 1 && !D.Jogadores[0].Pode && D.Jogadores[0].Teclado == ETeclado::Nenhum);
    D = DistribuirControlesNoConsole({true, true, true, true}, 2);     // mais controles que jogadores
    CONFERIR(D.Jogadores.size() == 2 && D.Jogadores[1].Pode);
    D = DistribuirControlesNoConsole({true}, 0);                        // ao menos 1
    CONFERIR(D.Jogadores.size() == 1 && D.Jogadores[0].Pode);
    CONFERIR(DistribuirControlesNoConsole({true, true, true, true, true}, 9).Jogadores.size() == 4);
    CONFERIR(JogadoresPossiveis(0) == 2 && JogadoresPossiveis(1) == 2 && JogadoresPossiveis(2) == 3);
    CONFERIR(JogadoresPossiveis(3) == 4 && JogadoresPossiveis(8) == 4);
}

void Camera()
{
    CasoAtual = "câmera do grupo";
    FEstadoDaFase Livre;
    FEnquadramento Atual;
    // Um jogador: perto, olhando um pouco adiante.
    FEnquadramento A = EnquadrarGrupo({ { 1000, 0 } }, Livre, 9000, Atual);
    PERTO(A.Eixo, 1000 + OlharAdiante);
    PERTO(A.Distancia, DistanciaMinimaDaCamera);
    // O campo de visão da ponte e a conta da largura andam juntos.
    PERTO(std::tan(CampoDeVisaoDaCamera * 3.14159265f / 360.f), MeiaLarguraPorDistancia);
    // Todos os jogadores entre Min e Max cabem na imagem, com a margem.
    const auto Cabem = [](const FEnquadramento& E, float Min, float Max)
    {
        return std::max(Max - E.Eixo, E.Eixo - Min) + MargemNaTela <= E.Distancia * MeiaLarguraPorDistancia + 0.5f;
    };
    CONFERIR(Cabem(A, 1000, 1000));
    // Quatro espalhados: olha o meio da caixa (o olhar adiante some para o de trás caber) e se afasta, sem passar
    // do máximo.
    A = EnquadrarGrupo({ { 1000, -200 }, { 1100, 200 }, { 1200, 0 }, { 2400, 0 } }, Livre, 9000, Atual);
    CONFERIR(A.Eixo > 1690.f && A.Eixo < 1710.f);
    CONFERIR(A.Distancia > DistanciaMinimaDaCamera && A.Distancia <= DistanciaMaximaDaCamera);
    CONFERIR(Cabem(A, 1000, 2400));
    // Um pouco espalhados: ainda olha adiante, menos que sozinho, e todos cabem.
    A = EnquadrarGrupo({ { 1000, 0 }, { 1600, 0 } }, Livre, 9000, Atual);
    CONFERIR(A.Eixo > 1300.f && A.Eixo < 1300 + OlharAdiante);
    CONFERIR(Cabem(A, 1000, 1600));
    // O grupo mais espalhado que LimitesNoGrupo deixa cabe, fora e dentro da arena.
    A = EnquadrarGrupo({ { 1000, 0 }, { 1000 + SeparacaoMaxima, 0 } }, Livre, 9000, Atual);
    CONFERIR(Cabem(A, 1000, 1000 + SeparacaoMaxima) && A.Distancia <= DistanciaMaximaDaCamera);
    A = EnquadrarGrupo({ { 0, 0 }, { 5000, 0 } }, Livre, 9000, Atual);
    PERTO(A.Distancia, RecuoDeEmergencia);
    // Abertos na profundidade ou na largura, a distância é só a que cabe, sem folga a mais.
    const FEnquadramento Fundo = EnquadrarGrupo({ { 1000, -400 }, { 1000, 400 } }, Livre, 9000, Atual);
    const FEnquadramento Lado = EnquadrarGrupo({ { 600, 0 }, { 1400, 0 } }, Livre, 9000, Atual);
    PERTO(Fundo.Distancia, Fundo.Caber);
    PERTO(Lado.Distancia, Lado.Caber);
    // Não olha além do fim da fase; arena trancada segura o meio perto do centro.
    PERTO(EnquadrarGrupo({ { 8990, 0 } }, Livre, 9000, Atual).Eixo, 9000.f);
    FEstadoDaFase Travado; Travado.Travado = true; Travado.CentroDaArena = 3000;
    PERTO(EnquadrarGrupo({ { 4000, 0 } }, Travado, 9000, Atual).Eixo, 3000 + FolgaNaArena);
    // Arena: quem foi até a parede cabe, sozinho (o meio anda com ele, sem recuar) ou com o grupo no máximo de separação.
    float ParedeMin = 0, ParedeMax = 0;
    LimitesDoJogador(Travado, 9000, ParedeMin, ParedeMax);
    A = EnquadrarGrupo({ { ParedeMax, 0 } }, Travado, 9000, Atual);
    CONFERIR(Cabem(A, ParedeMax, ParedeMax));
    CONFERIR(A.Distancia >= DistanciaMinimaNaArena && A.Distancia < DistanciaMinimaNaArena + 20.f);
    A = EnquadrarGrupo({ { ParedeMin, 0 }, { ParedeMin + SeparacaoMaxima, 0 } }, Travado, 9000, Atual);
    CONFERIR(Cabem(A, ParedeMin, ParedeMin + SeparacaoMaxima) && A.Distancia <= DistanciaMaximaDaCamera);
    // A profundidade conta: quem luta mais perto da câmera cabe em menos largura. Nos cantos da arena e do grupo
    // espalhado, o corpo inteiro (60 cm para cada lado, com o braço) fica na imagem.
    const auto CorpoInteiro = [](const FEnquadramento& E, const FNoChao& P)
    {
        return std::fabs(P.Eixo - E.Eixo) + 60.f <= (E.Distancia - (P.Lado - E.Lado)) * MeiaLarguraPorDistancia;
    };
    for (const float DeLado : { -460.f, 460.f })
    {
        for (const FNoChao& Canto : { FNoChao{ ParedeMin, DeLado }, FNoChao{ ParedeMax, DeLado } })
        {
            CONFERIR(CorpoInteiro(EnquadrarGrupo({ Canto }, Travado, 9000, Atual), Canto));
        }
        const FNoChao Perto{ 1000, DeLado }, Longe{ 1000 + SeparacaoMaxima, -DeLado };
        A = EnquadrarGrupo({ Perto, Longe }, Livre, 9000, Atual);
        CONFERIR(CorpoInteiro(A, Perto) && CorpoInteiro(A, Longe));
    }
    // O inimigo encostado na parede entra no cerco.
    CONFERIR(EnquadrarGrupo({ { 3000, 0 } }, Travado, 9000, Atual, { { ParedeMax, 0 } }).Distancia >
             DistanciaMinimaNaArena);
    // Arena: recua e olha mais de cima mesmo com um monge só; o cerco afasta mais; inimigo de longe não conta.
    const FEnquadramento ArenaSo = EnquadrarGrupo({ { 3000, 0 } }, Travado, 9000, Atual);
    PERTO(ArenaSo.Distancia, DistanciaMinimaNaArena);
    PERTO(ArenaSo.Inclinacao, InclinacaoNaArena);
    PERTO(EnquadrarGrupo({ { 3000, 0 } }, Livre, 9000, Atual).Inclinacao, 0.f);
    const FEnquadramento Cercado = EnquadrarGrupo({ { 3000, 0 } }, Travado, 9000, Atual,
        { { 2300, -500 }, { 3700, 500 } });
    CONFERIR(Cercado.Distancia > ArenaSo.Distancia && Cercado.Distancia <= DistanciaMaximaNaArena);
    PERTO(EnquadrarGrupo({ { 3000, 0 } }, Travado, 9000, Atual, { { 6000, 0 } }).Distancia, DistanciaMinimaNaArena);
    PERTO(EnquadrarGrupo({ { 3000, 0 } }, Livre, 9000, Atual, { { 2300, -500 }, { 3700, 500 } }).Distancia,
          DistanciaMinimaDaCamera);
    // Muitos e espalhados: não passa do máximo da arena.
    PERTO(EnquadrarGrupo({ { 2600, 0 }, { 3400, 0 } }, Travado, 9000, Atual, { { 2100, -2000 }, { 3900, 2000 } }).Distancia,
          DistanciaMaximaNaArena);

    // Trechos: valem dentro, misturam na borda, a média onde dois se encostam.
    FTrechoDaCamera Ponte; Ponte.Inicio = 1000; Ponte.Fim = 2000; Ponte.DistanciaExtra = 400; Ponte.InclinacaoExtra = -10;
    PERTO(PesoDoTrecho(Ponte, 1500), 1.f);
    PERTO(PesoDoTrecho(Ponte, 1000), 0.5f);
    PERTO(PesoDoTrecho(Ponte, 2000 + TransicaoDoTrecho), 0.f);
    PERTO(PesoDoTrecho(Ponte, 0), 0.f);
    FTrechoDaCamera Invertido = Ponte; Invertido.Inicio = 2000; Invertido.Fim = 1000;
    PERTO(PesoDoTrecho(Invertido, 1500), 1.f);
    FEnquadramento Base; Base.Eixo = 1500; Base.Distancia = 900;
    PERTO(AplicarTrechos(Base, { Ponte }).Distancia, 1300.f);
    PERTO(AplicarTrechos(Base, { Ponte }).Inclinacao, -10.f);
    Base.Eixo = 1000;
    PERTO(AplicarTrechos(Base, { Ponte }).Distancia, 1100.f);
    FTrechoDaCamera Patio; Patio.Inicio = 2000; Patio.Fim = 3000; Patio.DistanciaExtra = -200; Patio.LadoExtra = 100;
    Base.Eixo = 2000;
    const FEnquadramento Emenda = AplicarTrechos(Base, { Ponte, Patio });
    PERTO(Emenda.Distancia, 1000.f);       // (400 × 0,5 − 200 × 0,5) / 1
    PERTO(Emenda.Lado, 50.f);
    FTrechoDaCamera Perto; Perto.Inicio = 0; Perto.Fim = 5000; Perto.DistanciaExtra = -5000;
    PERTO(AplicarTrechos(Base, { Perto }).Distancia, DistanciaMinimaAbsoluta);
    // Um trecho que aproxima não corta ninguém do quadro.
    const FEnquadramento Espalhados = EnquadrarGrupo({ { 1000, 0 }, { 2200, 0 } }, Livre, 9000, Atual);
    CONFERIR(Espalhados.Caber > DistanciaMinimaAbsoluta);
    PERTO(AplicarTrechos(Espalhados, { Perto }).Distancia, Espalhados.Caber);
    // Na arena trancada o trecho não aproxima nem afasta (o cerco manda), mas inclina e leva o olhar de lado.
    PERTO(AplicarTrechos(Base, { Perto }, true).Distancia, Base.Distancia);
    PERTO(AplicarTrechos(Base, { Ponte, Patio }, true).Distancia, Base.Distancia);
    PERTO(AplicarTrechos(Base, { Ponte, Patio }, true).Lado, 50.f);
    // O trilho gira para mostrar o que vem à frente; na arena trancada a câmera volta a ser de lado.
    FTrechoDaCamera Descida; Descida.Inicio = 1000; Descida.Fim = 5000; Descida.GiroExtra = 35;
    Base.Eixo = 3000;
    PERTO(AplicarTrechos(Base, { Descida }).Giro, 35.f);
    PERTO(AplicarTrechos(Base, { Descida }, true).Giro, 0.f);
    const FEnquadramento Girado = SuavizarCamera(Base, AplicarTrechos(Base, { Descida }), 0.1f);
    CONFERIR(Girado.Giro > 0.f && Girado.Giro < 35.f);
    Base.Eixo = 9000;
    PERTO(AplicarTrechos(Base, { Ponte, Patio }).Distancia, 900.f);
    // Ultrawide: abre o horizontal e mantém a altura vista do 16:9; 16:10, 4:3 e tela inválida ficam no de sempre.
    PERTO(CampoDeVisaoNaTela(16.f / 9.f), CampoDeVisaoDaCamera);
    PERTO(CampoDeVisaoNaTela(1.6f), CampoDeVisaoDaCamera);
    PERTO(CampoDeVisaoNaTela(0.f), CampoDeVisaoDaCamera);
    const float Largo = CampoDeVisaoNaTela(21.f / 9.f);
    CONFERIR(Largo > 68.f && Largo < 69.f);
    PERTO(std::tan(Largo * 0.5f / 57.29578f) / (21.f / 9.f), MeiaLarguraPorDistancia / (16.f / 9.f));
    FEnquadramento Inclinado; Inclinado.Inclinacao = -10;
    PERTO(SuavizarCamera(FEnquadramento(), Inclinado, 100.f).Inclinacao, -10.f);

    // Ninguém vivo: fica onde está.
    Atual.Eixo = 123;
    PERTO(EnquadrarGrupo({}, Livre, 9000, Atual).Eixo, 123.f);
    // Suaviza sem passar do alvo e chega com o tempo.
    FEnquadramento Alvo; Alvo.Eixo = 1000; Alvo.Distancia = 900;
    FEnquadramento Meio = SuavizarCamera(Atual, Alvo, 1.f / 60.f);
    CONFERIR(Meio.Eixo > Atual.Eixo && Meio.Eixo < Alvo.Eixo);
    for (int i = 0; i < 300; ++i) Meio = SuavizarCamera(Meio, Alvo, 1.f / 60.f);
    PERTO(Meio.Eixo, 1000.f);
    PERTO(SuavizarCamera(Atual, Alvo, 0).Eixo, Atual.Eixo);

    CasoAtual = "câmera de passeio";
    // Andando sem luta: perto, baixa e quase por trás, olhando para onde o caminho vai.
    Atual = FEnquadramento();
    const FEnquadramento Passeio = EnquadrarGrupo({ { 1000, 0 } }, Livre, 9000, Atual, {}, 1.f);
    PERTO(Passeio.Giro, GiroNoPasseio);
    PERTO(Passeio.Distancia, DistanciaNoPasseio);
    PERTO(Passeio.Inclinacao, InclinacaoNoPasseio);
    PERTO(EnquadrarGrupo({ { 1000, 0 } }, Livre, 9000, Atual).Giro, 0.f);
    // Na luta solta fica no meio do caminho; na arena trancada, nada muda.
    const FEnquadramento Solta = EnquadrarGrupo({ { 1000, 0 } }, Livre, 9000, Atual, {}, PasseioNaLutaSolta);
    CONFERIR(Solta.Giro > 0.f && Solta.Giro < Passeio.Giro && Solta.Distancia > Passeio.Distancia && Solta.Distancia < DistanciaMinimaDaCamera);
    PERTO(EnquadrarGrupo({ { 3000, 0 } }, Travado, 9000, Atual, {}, 1.f).Giro, 0.f);
    PERTO(EnquadrarGrupo({ { 3000, 0 } }, Travado, 9000, Atual, {}, 1.f).Distancia, DistanciaMinimaNaArena);
    // De um a quatro, juntos ou espalhados, em qualquer peso: todos de corpo inteiro na imagem, na largura e na altura.
    const auto NaImagem = [](const FEnquadramento& E, const FNoChao& P)
    {
        const float G = E.Giro / 57.29578f, DeEixo = P.Eixo - E.Eixo, DeLado = P.Lado - E.Lado;
        const float I = (E.Base + E.Inclinacao) / 57.29578f, Rente = DeEixo * std::sin(G) - DeLado * std::cos(G);
        bool Dentro = std::fabs(DeEixo * std::cos(G) + DeLado * std::sin(G)) + 60.f <= (E.Distancia + Rente * std::cos(I)) * MeiaLarguraPorDistancia;
        for (const float Alto : { 0.f, 180.f })     // dos pés à cabeça
        {
            const float Fundura = E.Distancia + Rente * std::cos(I) + (Alto - AlturaDoOlhar) * std::sin(I);
            const float NaAltura = (Alto - AlturaDoOlhar) * std::cos(I) - Rente * std::sin(I);
            Dentro = Dentro && Fundura > 0.f && std::fabs(NaAltura) <= Fundura * MeiaLarguraPorDistancia / AspectoDaCamera;
        }
        return Dentro;
    };
    for (const float Peso : { 0.f, PasseioNaLutaSolta, 0.8f, 1.f })
    {
        for (float Espalha = 0.f; Espalha <= SeparacaoMaxima; Espalha += 100.f)
        {
            for (const float DeLado : { -460.f, 0.f, 460.f })
            {
                const std::vector<FNoChao> Quatro = { { 2000, DeLado }, { 2000 + Espalha, -DeLado }, { 2000 + Espalha * 0.4f, 0 }, { 2000 + Espalha, DeLado } };
                const FEnquadramento E = EnquadrarGrupo(Quatro, Livre, 9000, Atual, {}, Peso);
                for (const FNoChao& P : Quatro) CONFERIR(NaImagem(E, P));
            }
        }
    }

    CasoAtual = "câmera de dois a quatro";
    // O ângulo não balança: juntos, espalhados, andando ou na luta solta, é o mesmo; só a distância muda. Na arena trancada, de lado.
    const std::vector<FNoChao> Juntos = { { 2000, 0 }, { 1870, 120 }, { 2110, -130 }, { 1940, -170 } };
    const std::vector<FNoChao> EmFila = { { 1400, 40 }, { 1800, -60 }, { 2200, 60 }, { 2600, -40 } };
    const std::vector<FNoChao> Abertos = { { 1940, -400 }, { 2060, -140 }, { 1960, 140 }, { 2050, 400 } };
    const std::vector<FNoChao> Misturados = { { 1500, -260 }, { 2420, 240 }, { 1900, 260 }, { 2500, -300 } };
    for (const std::vector<FNoChao>& Grupo : { Juntos, EmFila, Abertos, Misturados })
    {
        for (const float P : { PasseioNaLutaSolta, 0.8f, 1.f })
        {
            const FEnquadramento E = EnquadrarGrupo(Grupo, Livre, 9000, Atual, {}, P);
            PERTO(E.Giro, GiroDoGrupo);
            PERTO(E.Base + E.Inclinacao, InclinacaoDoGrupo);
        }
        PERTO(EnquadrarGrupo(Grupo, Livre, 9000, Atual, {}, 0.f).Giro, 0.f);
    }
    const FEnquadramento Junto = EnquadrarGrupo(Juntos, Livre, 9000, Atual, {}, 1.f);
    PERTO(Junto.Distancia, DistanciaMinimaDoGrupo);
    CONFERIR(Junto.Eixo > 1980.f);                  // juntos, sobra imagem: olha adiante
    // O tamanho de cada monge na imagem (fração da altura): a câmera não recua mais que o preciso.
    const auto MenorMonge = [](const FEnquadramento& E, const std::vector<FNoChao>& Grupo)
    {
        const float G = E.Giro / 57.29578f, I = (E.Base + E.Inclinacao) / 57.29578f;
        float Menor = 1.f;
        for (const FNoChao& P : Grupo)
        {
            const float DeEixo = P.Eixo - E.Eixo, DeLado = P.Lado - E.Lado;
            const float Fundura = E.Distancia + (DeEixo * std::sin(G) - DeLado * std::cos(G)) * std::cos(I);
            Menor = std::min(Menor, 180.f * std::cos(I) / (2.f * Fundura * MeiaLarguraPorDistancia / AspectoDaCamera));
        }
        return Menor;
    };
    CONFERIR(MenorMonge(Junto, Juntos) > 0.24f);
    CONFERIR(MenorMonge(EnquadrarGrupo(EmFila, Livre, 9000, Atual, {}, 1.f), EmFila) > 0.16f);
    CONFERIR(MenorMonge(EnquadrarGrupo(Abertos, Livre, 9000, Atual, {}, 1.f), Abertos) > 0.19f);
    CONFERIR(MenorMonge(EnquadrarGrupo(Misturados, Livre, 9000, Atual, {}, 1.f), Misturados) > 0.15f);
    // O recuo que o lugar pede é um mínimo, e não uma soma ao que o grupo já pediu.
    FTrechoDaCamera Largo_; Largo_.Inicio = 0; Largo_.Fim = 9000; Largo_.DistanciaExtra = 100;
    PERTO(AplicarTrechos(Junto, { Largo_ }, false, Juntos).Distancia, DistanciaMinimaDoGrupo + 100.f);
    const FEnquadramento Fila = EnquadrarGrupo(EmFila, Livre, 9000, Atual, {}, 1.f);
    CONFERIR(Fila.Distancia > DistanciaMinimaDoGrupo + 100.f);
    PERTO(AplicarTrechos(Fila, { Largo_ }, false, EmFila).Distancia, Fila.Distancia);
    // Na arena trancada o lugar não recua mais: o cerco já manda.
    PERTO(AplicarTrechos(Base, { Largo_ }, true).Distancia, Base.Distancia);
    // Ela recua depressa, para ninguém sair, e chega perto devagar: quatro indo e vindo não fazem a imagem respirar.
    FEnquadramento De, Para; De.Distancia = 1000; Para.Distancia = 1400;
    const float Recuou = SuavizarCamera(De, Para, 0.1f).Distancia - 1000.f;
    De.Distancia = 1400; Para.Distancia = 1000;
    CONFERIR(Recuou > 2.f * (1400.f - SuavizarCamera(De, Para, 0.1f).Distancia));
    CasoAtual = "câmera de passeio";
    // O trecho do mapa não soma com o passeio: vale o que vira mais.
    FTrechoDaCamera Vista; Vista.Inicio = 0; Vista.Fim = 5000; Vista.GiroExtra = 35;
    PERTO(AplicarTrechos(Passeio, { Vista }).Giro, GiroNoPasseio);
    // O trecho que vira mais que o passeio (três bocas de frente) só vira tudo com o grupo junto e sem luta, e ninguém sai da imagem.
    FTrechoDaCamera Bocas = Vista; Bocas.GiroExtra = 82; Bocas.DistanciaExtra = 450;
    PERTO(AplicarTrechos(Passeio, { Bocas }).Giro, 82.f);
    FEnquadramento Metade = Passeio; Metade.Giro = GiroNoPasseio * 0.5f;
    PERTO(AplicarTrechos(Metade, { Bocas }).Giro, 41.f);
    Metade.Giro = 0;
    PERTO(AplicarTrechos(Metade, { Bocas }).Giro, 0.f);
    // O teto de giro: segura a câmera de lado onde o que importa está na parede do fundo; mistura na borda e não mexe em quem já está abaixo.
    FTrechoDaCamera Parede = Vista; Parede.GiroExtra = 0; Parede.GiroMaximo = 15;
    PERTO(AplicarTrechos(Passeio, { Parede }).Giro, 15.f);
    FEnquadramento NaBorda = Passeio; NaBorda.Eixo = Parede.Fim;
    PERTO(AplicarTrechos(NaBorda, { Parede }).Giro, (GiroNoPasseio + 15.f) * 0.5f);
    Metade.Giro = 8;
    PERTO(AplicarTrechos(Metade, { Parede }).Giro, 8.f);
    for (const FTrechoDaCamera& Trecho : { Vista, Bocas, Parede })
        for (float Espalha = 0; Espalha <= SeparacaoMaxima; Espalha += 100)
            for (float DeLado = 0; DeLado <= 400; DeLado += 100)
            {
                const std::vector<FNoChao> Quatro = { { 2000, DeLado }, { 2000 + Espalha, -DeLado }, { 2000 + Espalha * 0.4f, 0 }, { 2000 + Espalha, DeLado } };
                const FEnquadramento E = AplicarTrechos(EnquadrarGrupo(Quatro, Livre, 9000, Atual, {}, 1.f), { Trecho }, false, Quatro);
                for (const FNoChao& P : Quatro) CONFERIR(NaImagem(E, P));
            }
    // O peso: a luta abre a câmera em menos de um segundo; vencida, ela espera um pouco e volta devagar.
    float Peso = 1.f, Espera = 0.f;
    AvancarPasseio(Peso, Espera, PasseioNaLutaSolta, 0.1f);
    CONFERIR(Peso < 1.f && Peso > PasseioNaLutaSolta);
    for (int i = 0; i < 9; ++i) AvancarPasseio(Peso, Espera, PasseioNaLutaSolta, 0.1f);
    PERTO(Peso, PasseioNaLutaSolta);
    AvancarPasseio(Peso, Espera, 1.f, 0.5f);
    PERTO(Peso, PasseioNaLutaSolta);
    for (int i = 0; i < 40; ++i) AvancarPasseio(Peso, Espera, 1.f, 0.1f);
    PERTO(Peso, 1.f);

    CasoAtual = "passagem de uma fase para a outra";
    // A passagem só acaba com o último do grupo lá, e sem briga: ninguém fica para trás quando a fase troca.
    PERTO(AvancoNaPassagem(6800, 0), 6800.f);
    PERTO(AvancoNaPassagem(6800, 2), 0.f);
    // A câmera não pula quando outro diretor assume: o mesmo rumo, a mesma inclinação e a mesma distância no mundo.
    FEnquadramento Velho; Velho.Eixo = 6900; Velho.Lado = 40; Velho.Distancia = 700; Velho.Inclinacao = 4; Velho.Giro = 50;
    const FEnquadramento Herdado = PassarEnquadramento(Velho, { 120, 35 }, -90.f, 0.f, -14.f, -20.f);
    PERTO(Herdado.Eixo, 120.f);
    PERTO(Herdado.Lado, 35.f);
    PERTO(Herdado.Distancia, 700.f);
    PERTO(-20.f + Herdado.Inclinacao, -14.f + Velho.Inclinacao);
    PERTO(Herdado.Giro, -40.f);
    PERTO(PassarEnquadramento(Velho, { 0, 0 }, 170.f, -170.f, 0.f, 0.f).Giro, 30.f);     // pelo lado curto da volta

    CasoAtual = "câmera da finalização";
    // Sozinho: chega perto, na altura dos olhos, e gira o mínimo para ver os dois de lado.
    FFocoNoPar Foco = FocarNoPar({ 3000, 0 }, 90.f, {}, 1250.f, -24.f);
    CONFERIR(Foco.Vale);
    PERTO(Foco.Distancia, DistanciaNoPar);
    PERTO(Foco.Inclinacao, InclinacaoNoPar);
    PERTO(Foco.Giro, 0.f);                                                              // já está de lado
    PERTO(FocarNoPar({ 3000, 0 }, -90.f, {}, 1250.f, -24.f).Giro, 0.f);                 // virado para o outro lado, também
    PERTO(FocarNoPar({ 3000, 0 }, 120.f, {}, 1250.f, -24.f).Giro, 0.f);                 // 60 graus da linha: de lado o bastante
    // Na linha do olhar um esconde o outro: gira, e o par fica a LinhaDoPar graus do olhar, para o lado mais perto.
    PERTO(FocarNoPar({ 3000, 0 }, 20.f, {}, 1250.f, -24.f).Giro, 20.f - LinhaDoPar);
    PERTO(FocarNoPar({ 3000, 0 }, -20.f, {}, 1250.f, -24.f).Giro, LinhaDoPar - 20.f);
    PERTO(FocarNoPar({ 3000, 0 }, 170.f, {}, 1250.f, -24.f).Giro, LinhaDoPar - 10.f);
    PERTO(FocarNoPar({ 3000, 0 }, -170.f, {}, 1250.f, -24.f).Giro, 10.f - LinhaDoPar);
    for (float Linha = -360.f; Linha <= 360.f; Linha += 7.f)
    {
        const float Fica = (Linha - FocarNoPar({ 0, 0 }, Linha, {}, 1250.f, -24.f).Giro) / 57.29578f;
        CONFERIR(std::fabs(std::sin(Fica)) >= std::sin(LinhaDoPar / 57.29578f) - 0.001f);
    }
    // A câmera nunca se afasta para focar.
    PERTO(FocarNoPar({ 3000, 0 }, 90.f, {}, 450.f, -24.f).Distancia, 450.f);
    // Quem salta alto na finalização continua inteiro no quadro: ela se afasta junto, até onde já estava.
    PERTO(FocarNoPar({ 3000, 0 }, 90.f, {}, 1250.f, -24.f, 150.f).Distancia, DistanciaNoPar + 150.f * AfastarNoSalto);
    PERTO(FocarNoPar({ 3000, 0 }, 90.f, {}, 1250.f, -24.f, -30.f).Distancia, DistanciaNoPar);   // agachado, nada muda
    PERTO(FocarNoPar({ 3000, 0 }, 90.f, {}, 650.f, -24.f, 150.f).Distancia, 650.f);
    // Com outro jogador na luta, ela não gira nem muda a inclinação: chega só até onde ele ainda cabe.
    const FNoChao Ali = { 3420, 60 };
    Foco = FocarNoPar({ 3000, 0 }, 0.f, { Ali }, 1250.f, -24.f);
    CONFERIR(Foco.Vale);
    PERTO(Foco.Giro, 0.f);
    PERTO(Foco.Inclinacao, -24.f);
    CONFERIR(Foco.Distancia > DistanciaNoPar && Foco.Distancia < 1250.f);
    CONFERIR((Ali.Eixo - 3000.f) + MargemNaTela <= (Foco.Distancia - Ali.Lado) * MeiaLarguraPorDistancia + 0.5f);
    PERTO(FocarNoPar({ 3000, 0 }, 0.f, { { 3050, 0 } }, 1250.f, -24.f).Distancia, DistanciaNoPar);
    // Longe demais para caber mais perto do que já está: a câmera fica com o grupo.
    CONFERIR(!FocarNoPar({ 3000, 0 }, 0.f, { { 3900, 0 } }, 1250.f, -24.f).Vale);

    CasoAtual = "grupo na mesma tela";
    float Minimo = 0, Maximo = 9000;
    LimitesNoGrupo({}, Minimo, Maximo);
    PERTO(Minimo, 0.f); PERTO(Maximo, 9000.f);
    LimitesNoGrupo({ 2000, 2500 }, Minimo, Maximo);
    PERTO(Minimo, 2500 - SeparacaoMaxima);
    PERTO(Maximo, 2000 + SeparacaoMaxima);
    // Outros longe demais entre si: não prende ninguém.
    Minimo = 0; Maximo = 9000;
    LimitesNoGrupo({ 0, 5000 }, Minimo, Maximo);
    PERTO(Minimo, 0.f); PERTO(Maximo, 9000.f);
    // Entrar no meio da fase: atrás do meio do grupo, dentro dos limites.
    PERTO(EixoDeEntrada({ { 1000, 0 }, { 1400, 0 } }, Livre, 9000), 1200 - EntradaAtrasDoGrupo);
    PERTO(EixoDeEntrada({ { 50, 0 } }, Livre, 9000), 0.f);
    const float NaArena = EixoDeEntrada({}, Travado, 9000);
    PERTO(NaArena, 3000.f);
}
void Sangue()
{
    CasoAtual = "natureza dos golpes";
    std::vector<std::string> Erros;
    const std::vector<FGolpe> Golpes = LerGolpes(LerArquivo("Data/Golpes.csv"), Erros);
    const FGolpe* Soco = AcharGolpe(Golpes, "long.soco1");
    const FGolpe* Chute = AcharGolpe(Golpes, "long.chute");
    const FGolpe* Sopro = AcharGolpe(Golpes, "long.especial");
    const FGolpe* Garra = AcharGolpe(Golpes, "garra.soco1");
    const FGolpe* Flecha = AcharGolpe(Golpes, "arqueiro.flecha");
    const FGolpe* Bastao = AcharGolpe(Golpes, "shen.especial");
    CONFERIR(Soco && Chute && Sopro && Garra && Flecha && Bastao);
    if (!Soco || !Chute || !Sopro || !Garra || !Flecha || !Bastao) return;
    CONFERIR(NaturezaDoGolpe(*Soco) == ENatureza::Pancada);
    CONFERIR(NaturezaDoGolpe(*Sopro) == ENatureza::Fogo);
    CONFERIR(NaturezaDoGolpe(*Garra) == ENatureza::Corte);
    CONFERIR(NaturezaDoGolpe(*Flecha) == ENatureza::Corte);
    CONFERIR(AcertoDoGolpe(*Chute).ComOPe && !AcertoDoGolpe(*Soco).ComOPe);
    CONFERIR(AcertoDoGolpe(*Bastao).Especial && !AcertoDoGolpe(*Soco).Especial);
    PERTO(AcertoDoGolpe(*Chute).Dano, Chute->Dano);
    CONFERIR(AcertoDoProjetil(CriarProjetil(*Flecha, ELado::Inimigo)).Natureza == ENatureza::Corte);
    CONFERIR(AcertoDoProjetil(CriarProjetil(*Sopro, ELado::Jogador)).Especial);

    CasoAtual = "sangue de cada acerto";
    const FAcertoEntrada Fraco = AcertoDoGolpe(*Soco);
    const FSangue SFraco = SangueDoAcerto(Fraco, EReacao::Atingido, true);
    CONFERIR(SFraco.Intensidade >= IntensidadeMinima && SFraco.Jatos >= 1 && !SFraco.Poca);
    const FSangue SForte = SangueDoAcerto(AcertoDoGolpe(*Chute), EReacao::Atingido, true);
    CONFERIR(SForte.Intensidade > SFraco.Intensidade && SForte.Jatos >= SFraco.Jatos);
    const FSangue SCorte = SangueDoAcerto(AcertoDoGolpe(*Garra), EReacao::Atingido, true);
    CONFERIR(SCorte.Jatos > SForte.Jatos - 1 && SCorte.SujarCorpo > 0.f);
    const FSangue SMorte = SangueDoAcerto(Fraco, EReacao::Morto, true);
    PERTO(SMorte.Intensidade, 1.f);
    CONFERIR(SMorte.Poca && SMorte.Respingo && SMorte.Jatos <= JatosNoMaximo);
    CONFERIR(SangueDoAcerto(Fraco, EReacao::Bloqueou, true).Jatos == 0);    // defesa não sangra
    CONFERIR(SangueDoAcerto(Fraco, EReacao::Morto, false).Jatos == 0);      // desligado no menu
    const FSangue Fogo = SangueDoAcerto(AcertoDoGolpe(*Sopro), EReacao::Morto, true);
    CONFERIR(Fogo.Queima && Fogo.Jatos == 0);

    CasoAtual = "desmembramento";
    FAleatorio Rng(7);
    FPedidoDeCorte Pedido;
    Pedido.Entrada = AcertoDoGolpe(*Garra);
    // Vivo não perde membro.
    FCorpo Corpo;
    CONFERIR(DecidirCorte(Pedido, Corpo, Rng).Parte == EParte::Nenhuma);
    // Finalização: sempre a cabeça, voando alto; não arranca duas vezes.
    FPedidoDeCorte Final = Pedido; Final.Morreu = true; Final.Finalizacao = true;
    const FCorte Cabeca = DecidirCorte(Final, Corpo, Rng);
    CONFERIR(Cabeca.Parte == EParte::Cabeca && Cabeca.Subida == SubidaDaCabeca && Cabeca.Impulso > ImpulsoBase);
    CONFERIR(DecidirCorte(Final, Corpo, Rng).Parte == EParte::Nenhuma);
    // Desligado no menu: nada, nem na finalização.
    FCorpo Outro; FPedidoDeCorte SemSangue = Final; SemSangue.SangueLigado = false;
    CONFERIR(DecidirCorte(SemSangue, Outro, Rng).Parte == EParte::Nenhuma);
    // Chefe só na finalização; fogo nunca arranca.
    FPedidoDeCorte Chefe = Pedido; Chefe.Morreu = true; Chefe.Chefe = true;
    int Arrancou = 0;
    for (int i = 0; i < 50; ++i) { FCorpo C; Arrancou += DecidirCorte(Chefe, C, Rng).Parte != EParte::Nenhuma ? 1 : 0; }
    CONFERIR(Arrancou == 0);
    FPedidoDeCorte Queimado = Pedido; Queimado.Morreu = true; Queimado.Entrada = AcertoDoGolpe(*Sopro);
    for (int i = 0; i < 50; ++i) { FCorpo C; Arrancou += DecidirCorte(Queimado, C, Rng).Parte != EParte::Nenhuma ? 1 : 0; }
    CONFERIR(Arrancou == 0);
    // Corte que mata arranca muito mais que soco fraco (em 400 sorteios).
    FPedidoDeCorte Corta = Pedido; Corta.Morreu = true;
    FPedidoDeCorte Soca = Corta; Soca.Entrada = Fraco;
    int Cortes = 0, Socos = 0, Cabecas = 0;
    for (int i = 0; i < 400; ++i)
    {
        FCorpo A, B;
        const FCorte C = DecidirCorte(Corta, A, Rng);
        Cortes += C.Parte != EParte::Nenhuma ? 1 : 0;
        Cabecas += C.Parte == EParte::Cabeca ? 1 : 0;
        Socos += DecidirCorte(Soca, B, Rng).Parte != EParte::Nenhuma ? 1 : 0;
    }
    CONFERIR(Cortes > 330);                     // ~90%
    CONFERIR(Socos > 90 && Socos < 200);        // ~35%
    CONFERIR(Cabecas > 50 && Cabecas < 140);   // ~1 em 4 dos cortes
    // Pancada forte também leva a cabeça, às vezes; e o golpe brutal leva mais de uma parte.
    FPedidoDeCorte Pesada = Corta; Pesada.Entrada = Fraco; Pesada.Entrada.Dano = 20;
    int CabecasNaPancada = 0, Segundas = 0, SegundasDoFraco = 0;
    for (int i = 0; i < 400; ++i)
    {
        FCorpo A, B;
        const FCorte C = DecidirCorte(Pesada, A, Rng);
        CabecasNaPancada += C.Parte == EParte::Cabeca ? 1 : 0;
        const FCorte Outra = DecidirOutroCorte(Pesada, A, Rng);
        Segundas += Outra.Parte != EParte::Nenhuma ? 1 : 0;
        CONFERIR(Outra.Parte == EParte::Nenhuma || Outra.Parte != C.Parte);
        SegundasDoFraco += DecidirOutroCorte(Soca, B, Rng).Parte != EParte::Nenhuma ? 1 : 0;
    }
    CONFERIR(CabecasNaPancada > 30 && CabecasNaPancada < 130);
    CONFERIR(Segundas > 120 && Segundas < 240 && SegundasDoFraco == 0);
    // Sem perder nada na primeira, não perde a "outra"; chefe e fogo também não.
    { FCorpo Inteiro; CONFERIR(DecidirOutroCorte(Pesada, Inteiro, Rng).Parte == EParte::Nenhuma); }

    CasoAtual = "pedaços de carne";
    CONFERIR(SangueDoAcerto(Fraco, EReacao::Atingido, true).Pedacos == 0);
    CONFERIR(SangueDoAcerto(Pesada.Entrada, EReacao::Atingido, true).Pedacos == 2);
    CONFERIR(SangueDoAcerto(Fraco, EReacao::Morto, true).Pedacos == 4);
    CONFERIR(SangueDoAcerto(Pesada.Entrada, EReacao::Morto, false).Pedacos == 0);
    CONFERIR(SangueNoCorpo(SangueDoAcerto(Pesada.Entrada, EReacao::Morto, true), ECorpo::Pedra).Pedacos == 0);
    // Chute arranca perna, do lado de onde veio; o outro lado depois.
    FPedidoDeCorte Chuta = Corta; Chuta.Entrada = AcertoDoGolpe(*Chute); Chuta.Entrada.Especial = true;
    Chuta.Entrada.Dano = 12; Chuta.GolpeDaDireita = true;      // sem força para levar a cabeça
    FCorpo Pernas;
    FCorte P1;
    for (int i = 0; i < 50 && P1.Parte == EParte::Nenhuma; ++i) P1 = DecidirCorte(Chuta, Pernas, Rng);
    CONFERIR(P1.Parte == EParte::PernaDireita);
    FCorte P2;
    for (int i = 0; i < 50 && P2.Parte == EParte::Nenhuma; ++i) P2 = DecidirCorte(Chuta, Pernas, Rng);
    CONFERIR(P2.Parte == EParte::PernaEsquerda);
    FCorte P3;
    for (int i = 0; i < 50 && P3.Parte == EParte::Nenhuma; ++i) P3 = DecidirCorte(Chuta, Pernas, Rng);
    CONFERIR(P3.Parte == EParte::Nenhuma);      // sem pernas para arrancar
    // Soco arranca braço.
    FPedidoDeCorte Braco = Chuta; Braco.Entrada.ComOPe = false; Braco.GolpeDaDireita = false;
    FCorpo Bracos; FCorte B1;
    for (int i = 0; i < 50 && B1.Parte == EParte::Nenhuma; ++i) B1 = DecidirCorte(Braco, Bracos, Rng);
    CONFERIR(B1.Parte == EParte::BracoEsquerdo);

    CasoAtual = "limites de partes e manchas";
    // Quem sobrevive ao fogo esfria até ficar só chamuscado; não anda em brasa até o fim da luta.
    PERTO(EsfriarQueimado(1.f, 0.f), 1.f);
    CONFERIR(EsfriarQueimado(1.f, 0.5f) < 1.f && EsfriarQueimado(1.f, 0.5f) > QueimadoDepoisDoFogo);
    PERTO(EsfriarQueimado(1.f, 10.f), QueimadoDepoisDoFogo);
    PERTO(EsfriarQueimado(0.05f, 10.f), 0.05f);
    CONFERIR(QuantosTirar(0, PartesNoChaoNoMaximo) == 0);
    CONFERIR(QuantosTirar(PartesNoChaoNoMaximo - 1, PartesNoChaoNoMaximo) == 0);
    CONFERIR(QuantosTirar(PartesNoChaoNoMaximo, PartesNoChaoNoMaximo) == 1);
    CONFERIR(QuantosTirar(PartesNoChaoNoMaximo + 5, PartesNoChaoNoMaximo) == 6);
}
void ReacaoAoGolpe()
{
    CasoAtual = "reação ao golpe";
    CONFERIR(QualReacao(5.f, true) == EReacaoDoCorpo::Leve);
    CONFERIR(QualReacao(DanoDaReacaoForte, true) == EReacaoDoCorpo::Forte);
    CONFERIR(QualReacao(5.f, false) == EReacaoDoCorpo::Costas && QualReacao(20.f, false) == EReacaoDoCorpo::Costas);
    // Dois golpes seguidos nunca mostram o mesmo tranco, se há mais de um.
    CONFERIR(ProximaReacao(-1, 4) == 0 && ProximaReacao(0, 4) == 1 && ProximaReacao(3, 4) == 0);
    CONFERIR(ProximaReacao(0, 1) == 0 && ProximaReacao(5, 0) == -1);
    // A tremida: já no primeiro quadro, de um lado e do outro, menor no fim; sem pausa, nada.
    const float A = TremidaDoImpacto(0, 0.06f, 0.06f, 10.f), B = TremidaDoImpacto(1, 0.05f, 0.06f, 10.f);
    CONFERIR(A > 1.5f && B < 0.f && std::fabs(B) < A);
    CONFERIR(TremidaDoImpacto(2, 0.f, 0.06f, 10.f) == 0.f && TremidaDoImpacto(0, 0.06f, 0.f, 10.f) == 0.f);
    CONFERIR(TremidaDoImpacto(0, 0.06f, 0.06f, 20.f) > A && TremidaDoImpacto(0, 0.06f, 0.06f, 500.f) <= TremidaNoMaximo);
}
void ApertoDoBando()
{
    CasoAtual = "aperto do bando";
    // Dois lobos se revezando a cada 0,22 s prendiam o monge até a morte: o quarto golpe seguido derruba.
    FAperto A;
    for (int Golpe = 1; Golpe < GolpesQueDerrubam; ++Golpe)
    {
        CONFERIR(!ApanhouNoAperto(A));
        AvancarAperto(A, 0.22f);
    }
    CONFERIR(ApanhouNoAperto(A));
    // Derrubado, a conta recomeça.
    CONFERIR(!ApanhouNoAperto(A));
    // Quem respira entre um golpe e outro nunca cai por isto.
    FAperto Folgado;
    for (int Golpe = 0; Golpe < 12; ++Golpe)
    {
        CONFERIR(!ApanhouNoAperto(Folgado));
        AvancarAperto(Folgado, JanelaDoAperto + 0.05f);
    }
}
void AlturaDoTiro()
{
    CasoAtual = "altura do tiro";
    // O Gigante solta a pedra a 238 cm; o monge a 5,4 m tem o peito a 93: ela desce até ele, em vez de passar por cima.
    const float S = SubidaDoTiro(238.f, 93.f, 540.f);
    CONFERIR(std::fabs(238.f + S * 540.f - 93.f) < 0.1f);
    CONFERIR(SubidaDoTiro(93.f, 93.f, 540.f) == 0.f);
    // Colado, não vira um tiro para o chão; e nunca passa de uns 35 graus.
    CONFERIR(SubidaDoTiro(238.f, 93.f, 10.f) == -SubidaDoTiroNoMaximo && SubidaDoTiro(0.f, 900.f, 300.f) == SubidaDoTiroNoMaximo);
}
void Finalizacoes()
{
    CasoAtual = "tabela de finalizações";
    std::vector<std::string> Erros;
    const std::vector<FFinalizacao> Todas = LerFinalizacoes(LerArquivo("Data/Finalizacoes.csv"), Erros);
    CONFERIR(Erros.empty());
    for (const std::string& E : Erros) std::printf("  %s\n", E.c_str());
    CONFERIR(Todas.size() == 13);        // 4 de cada monge e 5 que usam o cenário
    // Cada monge com as 4: agarrar, frente, trás, especial.
    for (const char* Monge : { "long", "shen" })
        for (EComandoDeFinalizacao C : { EComandoDeFinalizacao::Agarrar, EComandoDeFinalizacao::Frente,
                                         EComandoDeFinalizacao::Tras, EComandoDeFinalizacao::Especial })
        {
            const FFinalizacao* F = EscolherFinalizacao(Todas, Monge, C, 100, false);
            CONFERIR(F && F->Lutador == Monge && F->Comando == C);
        }
    const FFinalizacao* Garras = EscolherFinalizacao(Todas, "long", EComandoDeFinalizacao::Frente, 0, false);
    CONFERIR(Garras && Garras->Nome == "Garras do Tigre" && Garras->Cortes.size() == 3 && Garras->Natureza == ENatureza::Corte);
    if (Garras) CONFERIR(Garras->Cortes[0].Parte == EParte::BracoDireito && Garras->Cortes[2].Parte == EParte::Cabeca);
    const FFinalizacao* Montanha = EscolherFinalizacao(Todas, "shen", EComandoDeFinalizacao::Especial, 50, false);
    CONFERIR(Montanha && Montanha->Cortes.size() == 5 && Montanha->Chi == 50);

    CasoAtual = "linhas erradas";
    const std::string Cab = "Chave,Lutador,Id,Nome,Comando,Natureza,Duracao,Morte,Cortes,Chi,Pontos,LentaEm,LentaPor,NoChefe\n";
    Erros.clear();
    CONFERIR(LerFinalizacoes(Cab + "a.b,a,b,B,de lado,pancada,1,0.5,,0,0,0,0,True\n", Erros).empty() && Erros.size() == 1);
    Erros.clear();
    CONFERIR(LerFinalizacoes(Cab + "a.b,a,b,B,agarrar,pancada,1,2,,0,0,0,0,True\n", Erros).empty() && Erros.size() == 1);
    Erros.clear();
    CONFERIR(LerFinalizacoes(Cab + "a.b,a,b,B,agarrar,pancada,2,1,1.5:cabeca,0,0,0,0,True\n", Erros).empty());
    Erros.clear();
    CONFERIR(LerFinalizacoes(Cab + "a.b,a,b,B,agarrar,pancada,2,1,0.5:asa,0,0,0,0,True\n", Erros).empty());
    Erros.clear();
    CONFERIR(LerFinalizacoes(Cab + "a.b,a,b,B,agarrar,pancada,2,1,,30,0,0,0,True\n", Erros).empty());   // chi fora do especial
    Erros.clear();
    CONFERIR(LerFinalizacoes(Cab + "a.b,a,b,B,agarrar,pancada,2,1,,0,0,1.8,0.5,True\n", Erros).empty()); // lenta passa do fim
    Erros.clear();
    const std::vector<FFinalizacao> Fora = LerFinalizacoes(Cab + "a.b,a,b,B,frente,corte,2,1,0.9:cabeca 0.3:bracoEsquerdo,0,0,0,0,False\n", Erros);
    CONFERIR(Fora.size() == 1 && Fora[0].Cortes[0].Parte == EParte::BracoEsquerdo);   // cortes em ordem

    CasoAtual = "finalização usando o cenário";
    // Perto do lugar, o botão parado ou para a frente usa o cenário; para trás e a de chi seguem as do monge.
    for (const char* Monge : { "long", "shen", "lian" })
        for (const char* Lugar : { "estacas", "braseiro", "sino", "raizes", "espetos" })
        {
            const FFinalizacao* F = EscolherNoLugar(Todas, Monge, EComandoDeFinalizacao::Agarrar, Lugar, false);
            CONFERIR(F && F->Lugar == Lugar && F->Chega > 0.f && F->Solta >= F->Chega && F->Morte > F->Solta);
            CONFERIR(EscolherNoLugar(Todas, Monge, EComandoDeFinalizacao::Frente, Lugar, false) == F);
        }
    CONFERIR(EscolherNoLugar(Todas, "long", EComandoDeFinalizacao::Tras, "estacas", false) == nullptr);
    CONFERIR(EscolherNoLugar(Todas, "long", EComandoDeFinalizacao::Especial, "estacas", false) == nullptr);
    CONFERIR(EscolherNoLugar(Todas, "long", EComandoDeFinalizacao::Agarrar, "escadaria", false) == nullptr);
    CONFERIR(EscolherNoLugar(Todas, "long", EComandoDeFinalizacao::Agarrar, "estacas", true) == nullptr);     // o chefe tem a cena dele
    // Longe do cenário, ela nunca sai: a do monge é a do monge.
    CONFERIR(EscolherFinalizacao(Todas, "todos", EComandoDeFinalizacao::Agarrar, 100, false) == nullptr);
    {
        const FFinalizacao* F = EscolherNoLugar(Todas, "long", EComandoDeFinalizacao::Agarrar, "estacas", false);
        if (F)
        {
            const FPassoNoLugar Comeco = PassoNoLugar(*F, 0.f), Chegou = PassoNoLugar(*F, F->Chega), Meio = PassoNoLugar(*F, (F->Solta + F->Morte) / 2), Fim = PassoNoLugar(*F, F->Morte);
            CONFERIR(Comeco.Arrasto == 0.f && Comeco.Voo == 0.f);
            CONFERIR(Chegou.Arrasto == 1.f && Chegou.Voo == 0.f);           // arrastado até lá, ainda na mão
            CONFERIR(std::fabs(Meio.Voo - 0.5f) < 0.001f && Meio.Altura > 30.f);  // no ar
            CONFERIR(Fim.Voo == 1.f && std::fabs(Fim.Altura) < 0.01f);      // chega na hora da morte
            CONFERIR(PassoNoLugar(*F, F->Duracao).Voo == 1.f);
        }
    }
    const std::string CabDoLugar = "Chave,Lutador,Id,Nome,Comando,Natureza,Duracao,Morte,Cortes,Chi,Pontos,LentaEm,LentaPor,NoChefe,Lugar,Chega,Solta\n";
    Erros.clear();
    CONFERIR(LerFinalizacoes(CabDoLugar + "a.b,a,b,B,agarrar,pancada,2,1,,0,0,0,0,False,sino,0.4,1.2\n", Erros).empty() && Erros.size() == 1);  // solta depois da morte
    Erros.clear();
    CONFERIR(LerFinalizacoes(CabDoLugar + "a.b,a,b,B,agarrar,pancada,2,1,,0,0,0,0,False,sino,0,0.5\n", Erros).empty() && Erros.size() == 1);    // sem a hora de chegar

    CasoAtual = "comando da finalização";
    CONFERIR(ComandoPelaMira(1.f, 1.f, true) == EComandoDeFinalizacao::Especial);
    CONFERIR(ComandoPelaMira(1.f, 0.1f, false) == EComandoDeFinalizacao::Agarrar);     // analógico solto
    CONFERIR(ComandoPelaMira(0.9f, 1.f, false) == EComandoDeFinalizacao::Frente);
    CONFERIR(ComandoPelaMira(-0.9f, 1.f, false) == EComandoDeFinalizacao::Tras);
    CONFERIR(ComandoPelaMira(0.f, 1.f, false) == EComandoDeFinalizacao::Agarrar);      // de lado
    // Especial sem chi: não é finalização (é o especial comum).
    CONFERIR(EscolherFinalizacao(Todas, "long", EComandoDeFinalizacao::Especial, 49, false) == nullptr);
    // Chefe: frente e trás não valem, cai na de agarrar; a do especial vale.
    const FFinalizacao* NoChefe = EscolherFinalizacao(Todas, "long", EComandoDeFinalizacao::Frente, 0, true);
    CONFERIR(NoChefe && NoChefe->Comando == EComandoDeFinalizacao::Agarrar);
    CONFERIR(EscolherFinalizacao(Todas, "long", EComandoDeFinalizacao::Especial, 100, true) != nullptr);
    CONFERIR(EscolherFinalizacao(Todas, "sombra", EComandoDeFinalizacao::Agarrar, 0, false) == nullptr);

    CasoAtual = "pontos da finalização";
    FCombo Combo; Combo.Chi = 70;
    const FFinalizacao* Coice = EscolherFinalizacao(Todas, "long", EComandoDeFinalizacao::Agarrar, 0, false);
    CONFERIR(Coice != nullptr);
    if (Coice) { CONFERIR(FinalizouCom(Combo, 100, *Coice) == 700); CONFERIR(Combo.Chi == ChiMaximo); }
    FCombo ComChi; ComChi.Chi = 80;
    const FFinalizacao* Brasa = EscolherFinalizacao(Todas, "long", EComandoDeFinalizacao::Especial, 80, false);
    CONFERIR(Brasa != nullptr);
    if (Brasa) { CONFERIR(FinalizouCom(ComChi, 100, *Brasa) == 1300); CONFERIR(ComChi.Chi == 30 && ComChi.Pontos == 1300); }

    CasoAtual = "roteiro da finalização";
    if (!Garras) return;
    FRoteiro R = ComecarRoteiro(*Garras);
    CONFERIR(AvancarRoteiro(R, 0.5f).empty());
    std::vector<FEventoDaFinalizacao> E = AvancarRoteiro(R, 0.3f);                       // 0,8 s
    CONFERIR(E.size() == 1 && E[0].Tipo == EEventoDaFinalizacao::Corte && E[0].Parte == EParte::BracoDireito);
    E = AvancarRoteiro(R, 1.1f);                                                         // 1,9 s: lenta, braço, cabeça, morte
    CONFERIR(E.size() == 4);
    if (E.size() == 4)
    {
        CONFERIR(E[0].Tipo == EEventoDaFinalizacao::Corte && E[0].Parte == EParte::BracoEsquerdo);
        CONFERIR(E[1].Tipo == EEventoDaFinalizacao::ComecarLenta);
        CONFERIR(E[2].Tipo == EEventoDaFinalizacao::Corte && E[2].Parte == EParte::Cabeca);
        CONFERIR(E[3].Tipo == EEventoDaFinalizacao::Morte);
    }
    E = AvancarRoteiro(R, Garras->Duracao - 1.8f);                                       // 0,1 s depois do fim que a tabela diz
    CONFERIR(E.size() == 2 && E[0].Tipo == EEventoDaFinalizacao::TerminarLenta && E[1].Tipo == EEventoDaFinalizacao::Fim);
    CONFERIR(R.Acabou && AvancarRoteiro(R, 1.f).empty());
    // Um quadro enorme solta tudo de uma vez, em ordem, e termina.
    FRoteiro Tudo = ComecarRoteiro(*Garras);
    E = AvancarRoteiro(Tudo, 10.f);
    CONFERIR(E.size() == 7 && E.back().Tipo == EEventoDaFinalizacao::Fim);
    // Tabela torta feita à mão (corte depois do fim) não trava: o fim espera o corte.
    FFinalizacao Torta = *Garras; Torta.Cortes.push_back({ 5.f, EParte::PernaDireita });
    FRoteiro T = ComecarRoteiro(Torta);
    E = AvancarRoteiro(T, 3.f);
    CONFERIR(!T.Acabou);
    E = AvancarRoteiro(T, 3.f);
    CONFERIR(T.Acabou && E.size() == 2 && E[0].Parte == EParte::PernaDireita);
}
} // namespace

void LutaDosChefes()
{
    CasoAtual = "Data/Chefes.csv";
    std::vector<std::string> Erros;
    std::vector<FGolpe> Golpes = LerGolpes(LerArquivo("Data/Golpes.csv"), Erros);
    const std::vector<FGolpe> DosChefes = LerGolpes(LerArquivo("Data/GolpesDosChefes.csv"), Erros);
    Golpes.insert(Golpes.end(), DosChefes.begin(), DosChefes.end());
    const std::vector<FChefe> Chefes = LerChefes(LerArquivo("Data/Chefes.csv"), Erros);
    for (const std::string& E : Erros) std::printf("  erro de leitura: %s\n", E.c_str());
    CONFERIR(Erros.empty());
    CONFERIR(DosChefes.size() == 6);
    const std::vector<std::string> Problemas = ConferirGolpes(Golpes);
    for (const std::string& P : Problemas) std::printf("  problema: %s\n", P.c_str());
    CONFERIR(Problemas.empty());
    CONFERIR(Chefes.size() == 4);
    const std::vector<FLutador> Lutadores = LerLutadores(LerArquivo("Data/Lutadores.csv"), Erros);
    for (const FChefe& C : Chefes)
    {
        const FLutador* L = AcharLutador(Lutadores, C.Lutador);
        Conferir(L && L->Chefe, (C.Lutador + " é chefe em Lutadores.csv").c_str(), __LINE__);
        for (const std::string& Id : C.GolpesDaFuria)
            Conferir(AcharGolpe(Golpes, C.Lutador + "." + Id) != nullptr, (C.Lutador + "." + Id + " existe").c_str(), __LINE__);
    }

    // Linhas ruins não entram.
    Erros.clear();
    const std::string Cab = "Name,FuriaEm,Grito,RaioDoGrito,EmpurraoDoGrito,RapidezNaFuria,InvesteNaFuria,ArremessaNaFuria,GolpesDaFuria,Corpo,Fim,Fuga,Transformacao,SegundaVida,ProtecaoEm\n";
    const std::vector<FChefe> Ruins = LerChefes(Cab +
        "a,0.5,0,0,0,1,0,0,,vidro,morre,0,0,0,0\n"       // corpo desconhecido
        "b,0.5,0,0,0,1,0,0,,carne,renasce,0,0,0,0\n"     // renasce sem segunda vida
        "c,0.5,0,0,0,1,0,0,,carne,foge,0,0,0,0\n"        // foge sem tempo de fuga
        "d,0.3,0,0,0,1,0,0,,carne,morre,0,0,0,0.5\n"     // proteção depois da fúria
        "e,0.5,0,0,0,0,0,0,,carne,morre,0,0,0,0\n"       // rapidez zero
        "f,0.5,0,0,0,1,0,0,x y,carne,morre,0,0,0,0\n", Erros);
    CONFERIR(Ruins.size() == 1);
    CONFERIR(Erros.size() == 5);
    if (!Ruins.empty()) CONFERIR(Ruins[0].GolpesDaFuria.size() == 2);

    const FChefe* Mestre = AcharChefe(Chefes, "mestreSombra");
    const FChefe* Presa = AcharChefe(Chefes, "graoPresa");
    const FChefe* Gigante = AcharChefe(Chefes, "gigante");
    const FChefe* Feiticeiro = AcharChefe(Chefes, "feiticeiro");
    CONFERIR(Mestre && Presa && Gigante && Feiticeiro);
    if (!Mestre || !Presa || !Gigante || !Feiticeiro) return;

    // Grão-Presa: fúria aos 50% com grito; morre de verdade e fica tonta.
    CasoAtual = "chefes: Grão-Presa";
    FEstadoDoChefe E;
    CONFERIR(PisoDeVida(*Presa, E, 450) == 0.f);
    CONFERIR(ChefePodeFicarTonto(*Presa));
    CONFERIR(AvancarChefe(*Presa, E, 300, 450, 0.016f).empty());
    std::vector<EEventoDoChefe> Ev = AvancarChefe(*Presa, E, 225, 450, 0.016f);
    CONFERIR(Ev.size() == 1 && Ev[0] == EEventoDoChefe::Gritar);
    CONFERIR(E.Etapa == EEtapaDoChefe::Gritando);
    CONFERIR(ChefeIntocavel(E) && !ChefePodeAgir(E));
    CONFERIR(AvancarChefe(*Presa, E, 225, 450, 0.5f).empty());
    Ev = AvancarChefe(*Presa, E, 225, 450, 1.0f);
    CONFERIR(Ev.size() == 1 && Ev[0] == EEventoDoChefe::VirarFuria);
    CONFERIR(ChefeNaFuria(E) && ChefePodeAgir(E) && !ChefeIntocavel(E));
    CONFERIR(AvancarChefe(*Presa, E, 0, 450, 0.016f).empty());   // morre pelo combate, não pelo chefe

    // Na fúria: mais rápida, menos pausa, investida e golpes novos primeiro.
    FPerfilIa P;
    P.PausaMin = 0.3f; P.PausaMax = 0.8f; P.Investe = 0.45f;
    FEstadoDoChefe Calmo;
    const FPerfilIa Brava = PerfilNaEtapa(P, *Presa, E);
    PERTO(Brava.PausaMax, 0.8f / 1.3f);
    PERTO(Brava.Investe, 0.9f);
    PERTO(PerfilNaEtapa(P, *Presa, Calmo).PausaMax, 0.8f);
    PERTO(VelocidadeNaEtapa(100, *Presa, E), 130.f);
    std::vector<FGolpe> DaPresa;
    for (const FGolpe& G : Golpes) if (G.Lutador == "graoPresa") DaPresa.push_back(G);
    CONFERIR(DaPresa.size() == 6);
    const std::vector<FGolpe> Antes = GolpesNaEtapa(DaPresa, *Presa, Calmo);
    const std::vector<FGolpe> Depois = GolpesNaEtapa(DaPresa, *Presa, E);
    CONFERIR(Antes.size() == 4);
    CONFERIR(Depois.size() == 6);
    if (Depois.size() == 6) CONFERIR(Depois[0].Id == "salto" && Depois[1].Id == "retalho");

    // Mestre Sombra: nenhum golpe mata; no fim joga a fumaça e some (vencido).
    CasoAtual = "chefes: Mestre Sombra";
    E = FEstadoDoChefe();
    CONFERIR(PisoDeVida(*Mestre, E, 320) == 1.f);
    CONFERIR(!ChefePodeFicarTonto(*Mestre));
    AvancarChefe(*Mestre, E, 100, 320, 0.016f);     // grita
    AvancarChefe(*Mestre, E, 100, 320, 1.0f);       // fúria
    CONFERIR(E.Etapa == EEtapaDoChefe::Furia);
    // O golpe que o leva a 1 já é a queda (a fuga sai no quadro seguinte, ou quando ele toca o chão).
    CONFERIR(!ChefeVencidoNoPiso(*Mestre, E, 100, 320) && ChefeVencidoNoPiso(*Mestre, E, 1, 320));
    Ev = AvancarChefe(*Mestre, E, 1, 320, 0.016f);
    CONFERIR(Ev.size() == 1 && Ev[0] == EEventoDoChefe::Fugir);
    CONFERIR(ChefeIntocavel(E) && !ChefeVencidoNoPiso(*Mestre, E, 1, 320));
    CONFERIR(AvancarChefe(*Mestre, E, 1, 320, 1.0f).empty());
    Ev = AvancarChefe(*Mestre, E, 1, 320, 0.6f);
    CONFERIR(Ev.size() == 1 && Ev[0] == EEventoDoChefe::Sumir);
    CONFERIR(E.Etapa == EEtapaDoChefe::Vencido);
    CONFERIR(PisoDeVida(*Mestre, E, 320) == 0.f);

    // Gigante: de pedra, não sangra nem perde parte; rende-se no fim.
    CasoAtual = "chefes: Gigante";
    CONFERIR(Gigante->Corpo == ECorpo::Pedra);
    CONFERIR(!CorpoPerdeParte(ECorpo::Pedra));
    FAcertoEntrada Forte;
    Forte.Dano = 26;
    const FSangue Lasca = SangueNoCorpo(SangueDoAcerto(Forte, EReacao::Morto, true), ECorpo::Pedra);
    CONFERIR(Lasca.Jatos > 0 && !Lasca.Respingo && !Lasca.Poca && Lasca.SujarCorpo == 0.f);
    FPedidoDeCorte Pedido;
    Pedido.Entrada = Forte; Pedido.Morreu = true; Pedido.Finalizacao = true; Pedido.Corpo = ECorpo::Pedra;
    FCorpo Corpo;
    FAleatorio Rng(7);
    CONFERIR(DecidirCorte(Pedido, Corpo, Rng).Parte == EParte::Nenhuma);
    E = FEstadoDoChefe();
    E.Etapa = EEtapaDoChefe::Furia;
    CONFERIR(ChefeVencidoNoPiso(*Gigante, E, 1, 560));
    Ev = AvancarChefe(*Gigante, E, 1, 560, 0.016f);
    CONFERIR(Ev.size() == 1 && Ev[0] == EEventoDoChefe::Render);
    CONFERIR(E.Etapa == EEtapaDoChefe::Rendido && ChefeIntocavel(E));
    CONFERIR(AvancarChefe(*Gigante, E, 1, 560, 5.f).empty());

    // Feiticeiro: corpo de sombra, transforma-se no liberto (carne, vida cheia, na fúria), que ergue a proteção.
    CasoAtual = "chefes: Feiticeiro";
    E = FEstadoDoChefe();
    CONFERIR(CorpoNaEtapa(*Feiticeiro, E) == ECorpo::Sombra);
    CONFERIR(PisoDeVida(*Feiticeiro, E, 640) == 1.f);
    CONFERIR(!ChefeVencidoNoPiso(*Feiticeiro, E, 1, 640));     // transforma-se: a luta não acabou
    Ev = AvancarChefe(*Feiticeiro, E, 1, 640, 0.016f);
    CONFERIR(Ev.size() == 1 && Ev[0] == EEventoDoChefe::Transformar);
    CONFERIR(ChefeIntocavel(E));
    CONFERIR(AvancarChefe(*Feiticeiro, E, 1, 640, 5.f).empty());
    Ev = AvancarChefe(*Feiticeiro, E, 1, 640, 1.f);
    CONFERIR(Ev.size() == 1 && Ev[0] == EEventoDoChefe::Libertar);
    CONFERIR(E.SegundaEtapa && E.Etapa == EEtapaDoChefe::Furia);
    PERTO(VidaAoLibertar(*Feiticeiro, 640), 640.f);
    CONFERIR(CorpoNaEtapa(*Feiticeiro, E) == ECorpo::Carne);
    PERTO(PisoDeVida(*Feiticeiro, E, 640), 96.f);                   // 15%
    CONFERIR(AvancarChefe(*Feiticeiro, E, 200, 640, 0.016f).empty());
    Ev = AvancarChefe(*Feiticeiro, E, 96, 640, 0.016f);
    CONFERIR(Ev.size() == 1 && Ev[0] == EEventoDoChefe::ErguerProtecao);
    CONFERIR(E.Etapa == EEtapaDoChefe::Protegido && ChefePodeAgir(E) && ChefeNaFuria(E));
    CONFERIR(!ChefePodeFicarTonto(*Feiticeiro));
    FEstadoDoChefe SemProtecao;
    CONFERIR(!ConjuntoAcertouChefe(SemProtecao));
    CONFERIR(ConjuntoAcertouChefe(E));
    CONFERIR(E.Etapa == EEtapaDoChefe::Vencido);
    CONFERIR(PisoDeVida(*Feiticeiro, E, 640) == 0.f);
}

void GolpeConjunto()
{
    CasoAtual = "golpe conjunto";
    FMongeNoConjunto A, B, C;
    A.ChiCheioAoPedir = true; A.PediuHa = 0.1f;
    B.ChiCheioAoPedir = true; B.PediuHa = 0.0f; B.X = 300;
    C.ChiCheioAoPedir = true; C.PediuHa = 0.2f; C.X = 200;

    FConjunto R = TentarConjunto({ A, B }, false);
    CONFERIR(R.Sai && R.A == 0 && R.B == 1 && !R.Solo);
    R = TentarConjunto({ A, B, C }, false);
    CONFERIR(R.Sai && R.A == 1 && R.B == 2);           // o par mais perto (100 cm)

    FMongeNoConjunto Tarde = B; Tarde.PediuHa = 0.5f;
    CONFERIR(!TentarConjunto({ A, Tarde }, false).Sai);  // fora da janela
    FMongeNoConjunto Longe = B; Longe.X = 1000;
    CONFERIR(!TentarConjunto({ A, Longe }, false).Sai);
    FMongeNoConjunto SemChi = B; SemChi.ChiCheioAoPedir = false;
    CONFERIR(!TentarConjunto({ A, SemChi }, false).Sai);
    FMongeNoConjunto Caido = B; Caido.Vivo = false;
    CONFERIR(!TentarConjunto({ A, Caido }, false).Sai);

    // Sozinho: só contra a proteção do chefe, e o outro monge entra.
    CONFERIR(!TentarConjunto({ A }, false).Sai);
    R = TentarConjunto({ A }, true);
    CONFERIR(R.Sai && R.Solo && R.A == 0 && R.B == -1);
    R = TentarConjunto({ A, Caido }, true);
    CONFERIR(R.Sai && R.Solo);
    FMongeNoConjunto Parado = B; Parado.PediuHa = 9;
    CONFERIR(!TentarConjunto({ A, Parado }, true).Sai);  // dois vivos: precisa dos dois

    const FAcertoEntrada Acerto = AcertoDoConjunto();
    PERTO(Acerto.Dano, DanoDoConjunto);
    CONFERIR(Acerto.IgnoraDefesa && Acerto.Derruba && Acerto.Natureza == ENatureza::Fogo);
}

void PoderesEFuria()
{
    CasoAtual = "Data/Poderes.csv";
    std::vector<std::string> Erros;
    std::vector<FGolpe> Golpes = LerGolpes(LerArquivo("Data/Golpes.csv"), Erros);
    const std::vector<FGolpe> DosPoderes = LerGolpes(LerArquivo("Data/GolpesDosPoderes.csv"), Erros);
    Golpes.insert(Golpes.end(), DosPoderes.begin(), DosPoderes.end());
    const std::vector<FPoder> Poderes = LerPoderes(LerArquivo("Data/Poderes.csv"), Erros);
    for (const std::string& E : Erros) std::printf("  erro de leitura: %s\n", E.c_str());
    CONFERIR(Erros.empty());
    CONFERIR(DosPoderes.size() == 4);
    CONFERIR(Poderes.size() == 6);
    const std::vector<std::string> Problemas = ConferirGolpes(Golpes);
    for (const std::string& P : Problemas) std::printf("  problema: %s\n", P.c_str());
    CONFERIR(Problemas.empty());
    for (const FPoder& P : Poderes)
    {
        const FGolpe* G = AcharGolpe(Golpes, P.Lutador + "." + P.Golpe);
        Conferir(G != nullptr, (P.Chave + " tem golpe").c_str(), __LINE__);
        if (G) Conferir(G->Chi > 0 && !G->Nome.empty(), (P.Chave + " custa chi e tem nome").c_str(), __LINE__);
    }

    // As colunas novas: Garra atravessa, Racha-Montanha atravessa, Bastão Eco volta.
    const FGolpe* Garra = AcharGolpe(Golpes, "long.garraFlamejante");
    const FGolpe* Racha = AcharGolpe(Golpes, "shen.rachaMontanha");
    const FGolpe* Eco = AcharGolpe(Golpes, "shen.bastaoEco");
    CONFERIR(Garra && Garra->Atravessa && !Garra->Volta);
    CONFERIR(Racha && Racha->Atravessa);
    CONFERIR(Eco && Eco->Volta);
    const FGolpe* Sopro = AcharGolpe(Golpes, "long.especial");
    CONFERIR(Sopro && !Sopro->Atravessa && !Sopro->Volta);      // a tabela antiga não tem as colunas: falso

    // Linhas ruins.
    Erros.clear();
    const std::vector<FPoder> Ruins = LerPoderes("Name,Lutador,Golpe,Comando,Capitulo\n"
                                                 "a,long,especial,parado,1\n"
                                                 "b,long,outro,parado,1\n"      // dois no mesmo comando
                                                 "c,long,x,cima,1\n"            // comando desconhecido
                                                 "d,long,y,frente,0\n"          // capítulo zero
                                                 "e,,z,tras,1\n", Erros);       // sem lutador
    CONFERIR(Ruins.size() == 1);
    CONFERIR(Erros.size() == 4);

    CasoAtual = "poderes";
    CONFERIR(ComandoDoPoder(1.f, 0.1f) == EComandoDoPoder::Parado);
    CONFERIR(ComandoDoPoder(0.9f, 1.f) == EComandoDoPoder::Frente);
    CONFERIR(ComandoDoPoder(-0.9f, 1.f) == EComandoDoPoder::Tras);
    CONFERIR(ComandoDoPoder(0.f, 1.f) == EComandoDoPoder::Parado);      // de lado
    // Capítulo 1: só o primeiro; pedir outro dá o primeiro.
    CONFERIR(EscolherPoder(Poderes, "long", EComandoDoPoder::Frente, 1) == "especial");
    CONFERIR(EscolherPoder(Poderes, "long", EComandoDoPoder::Frente, 2) == "garraFlamejante");
    CONFERIR(EscolherPoder(Poderes, "long", EComandoDoPoder::Tras, 2) == "especial");
    CONFERIR(EscolherPoder(Poderes, "shen", EComandoDoPoder::Tras, 3) == "bastaoEco");
    CONFERIR(EscolherPoder(Poderes, "shen", EComandoDoPoder::Tras, 0) == "bastaoEco");   // treino: tudo
    CONFERIR(EscolherPoder(Poderes, "sombra", EComandoDoPoder::Parado, 1).empty());
    CONFERIR(PoderesLiberados(Poderes, "long", 1).size() == 1);
    CONFERIR(PoderesLiberados(Poderes, "long", 4).size() == 3);
    // Rejogar a fase 1 depois de chegar à 3 mantém os poderes; a arena vale o progresso; o treino, tudo.
    CONFERIR(FaseQueLiberaPoderes(1, 3) == 3);
    CONFERIR(FaseQueLiberaPoderes(2, 1) == 2);
    CONFERIR(FaseQueLiberaPoderes(UltimaFase + 6, 1) == 1);
    CONFERIR(FaseQueLiberaPoderes(UltimaFase + 6, 4) == 4);
    CONFERIR(FaseQueLiberaPoderes(UltimaFase + 6, 0) == 1);
    CONFERIR(FaseQueLiberaPoderes(0, 2) == 0);
    CONFERIR(PoderesLiberados(Poderes, "shen", FaseQueLiberaPoderes(UltimaFase + 6, 1)).size() == 1);

    CasoAtual = "fúria";
    FFuria Furia;
    FCombo Combo;
    Combo.Chi = 99;
    CONFERIR(!ComecarFuria(Furia, Combo, false));
    Combo.Chi = ChiMaximo;
    CONFERIR(ComecarFuria(Furia, Combo, false));
    CONFERIR(Combo.Chi == 0 && EstaNaFuria(Furia));
    CONFERIR(!ComecarFuria(Furia, Combo, true));     // já está
    FAcertoEntrada E;
    E.Dano = 10;
    PERTO(GolpeNaFuria(E, Furia).Dano, 15.f);
    CONFERIR(!AvancarFuria(Furia, 7.9f));
    CONFERIR(AvancarFuria(Furia, 0.2f));
    CONFERIR(!EstaNaFuria(Furia));
    PERTO(GolpeNaFuria(E, Furia).Dano, 10.f);
    CONFERIR(!AvancarFuria(Furia, 1.f));

    CasoAtual = "fúria: o chi não enche nela";
    Furia = FFuria();
    Combo.Chi = ChiMaximo;
    CONFERIR(ComecarFuria(Furia, Combo, false, 2.f));
    PERTO(Furia.Resta, 10.f);
    PERTO(FracaoDaFuria(Furia), 1.f);
    Combo.Chi = 60;                                  // pergaminho na Fúria
    SegurarChiNaFuria(Combo, Furia);
    CONFERIR(Combo.Chi == 0);
    CONFERIR(!AvancarFuria(Furia, 5.f));
    PERTO(FracaoDaFuria(Furia), 0.5f);
    CONFERIR(AvancarFuria(Furia, 5.f));
    PERTO(FracaoDaFuria(Furia), 0.f);
    Combo.Chi = 60;                                  // acabou: volta a encher
    SegurarChiNaFuria(Combo, Furia);
    CONFERIR(Combo.Chi == 60);
    // Chi infinito (ensaio): não gasta, e o chi fica onde estava.
    Combo.Chi = 40;
    CONFERIR(ComecarFuria(Furia, Combo, true));
    PERTO(Furia.Resta, DuracaoDaFuria);
    Combo.Chi = 30;                                  // gastou num poder: 30 é o novo teto
    SegurarChiNaFuria(Combo, Furia);
    Combo.Chi = 34;
    SegurarChiNaFuria(Combo, Furia);
    CONFERIR(Combo.Chi == 30);
    CONFERIR(EncerrarFuria(Furia));                  // morreu nela
    CONFERIR(!EstaNaFuria(Furia) && FracaoDaFuria(Furia) == 0.f);
    CONFERIR(!EncerrarFuria(Furia));

    CasoAtual = "projétil que volta";
    if (!Eco || !Racha) return;
    FProjetil B = CriarProjetil(*Eco, ELado::Jogador);
    CONFERIR(B.Volta && B.Atravessa && !B.Voltando);
    PERTO(B.AlcanceMaximo, 2.f * Eco->Alcance);                          // a ida e a volta
    CONFERIR(Eco->Alcance >= 600.f && Eco->Alcance <= 900.f);           // dentro da tela, e de volta em pouco mais de 1 s
    CONFERIR(AvancarProjetil(B, 0.9f * Eco->Alcance / Eco->Velocidade) && !B.VirouAgora);
    CONFERIR(AvancarProjetil(B, 0.2f * Eco->Alcance / Eco->Velocidade) && B.VirouAgora && B.Voltando);
    CONFERIR(AvancarProjetil(B, 0.1f) && !B.VirouAgora);                // vira uma vez só
    CONFERIR(AvancarProjetil(B, 1.2f) && B.Voltando);                   // na volta, o prazo da ida não vale
    CONFERIR(AvancarProjetil(B, VoltaMaximaDoProjetil - 1.4f));         // 2,9 s voltando
    CONFERIR(!AvancarProjetil(B, 0.2f) && B.Voltando);                  // passou do teto: a ponte o pega
    FGolpe SemAlcance = *Eco;                                            // sem alcance na tabela: o prazo manda, como nos outros
    SemAlcance.Alcance = 0.f;
    PERTO(CriarProjetil(SemAlcance, ELado::Jogador).AlcanceMaximo, Eco->Velocidade * 2.5f);
    FProjetil O = CriarProjetil(*Racha, ELado::Jogador);
    CONFERIR(O.Atravessa && !O.Volta);
    CONFERIR(AvancarProjetil(O, 2.f) && !O.VirouAgora);
}

void Armadilhas()
{
    CasoAtual = "Data/Armadilhas.csv";
    std::vector<std::string> Erros;
    const std::vector<FArmadilha> Todas = LerArmadilhas(LerArquivo("Data/Armadilhas.csv"), Erros);
    for (const std::string& E : Erros) std::printf("  erro de leitura: %s\n", E.c_str());
    CONFERIR(Erros.empty());
    CONFERIR(Todas.size() == 13);
    const FArmadilha* Braseiro = AcharArmadilha(Todas, "braseiro");
    const FArmadilha* Sino = AcharArmadilha(Todas, "sino");
    const FArmadilha* Estacas = AcharArmadilha(Todas, "estacas");
    const FArmadilha* Raizes = AcharArmadilha(Todas, "raizes");
    const FArmadilha* Raio = AcharArmadilha(Todas, "raio");
    CONFERIR(Braseiro && Sino && Estacas && Raizes && Raio);
    CONFERIR(AcharArmadilha(Todas, "nada") == nullptr);
    if (!Braseiro || !Sino || !Estacas || !Raizes || !Raio) return;

    // Inimigo comum arremessado nas estacas: morre, e quem jogou ganha estilo.
    FContato Voo;
    Voo.Como = EComoChegou::Arremessado;
    FEfeitoDaArmadilha E = TocarArmadilha(*Estacas, Voo);
    CONFERIR(!E.Nada && E.Mata && E.DaEstilo && E.Acerto.IgnoraDefesa && E.Acerto.Derruba);
    CONFERIR(E.Acerto.Natureza == ENatureza::Corte);
    // Chefe só leva o dano.
    FContato Chefe = Voo;
    Chefe.Chefe = true;
    E = TocarArmadilha(*Estacas, Chefe);
    CONFERIR(!E.Nada && !E.Mata && E.Acerto.Dano > 0.f);
    // O monge sabe onde pisa nas estacas (AfetaMonges falso)...
    FContato Monge = Voo;
    Monge.Lado = ELado::Jogador;
    CONFERIR(TocarArmadilha(*Estacas, Monge).Nada);
    // ...mas o braseiro queima monge lançado, sem dar estilo e sem matar.
    Monge.Como = EComoChegou::Lancado;
    E = TocarArmadilha(*Braseiro, Monge);
    CONFERIR(!E.Nada && !E.Mata && !E.DaEstilo && E.Acerto.Natureza == ENatureza::Fogo);

    // Andando no braseiro: queima pouco, sem derrubar; logo em seguida, nada (recarga).
    FContato Andando;
    Andando.DesdeOUltimo = 5.f;
    E = TocarArmadilha(*Braseiro, Andando);
    CONFERIR(!E.Nada && !E.Acerto.Derruba && E.Acerto.Dano < Braseiro->DanoNoVoo && !E.DaEstilo);
    Andando.DesdeOUltimo = 0.2f;
    CONFERIR(TocarArmadilha(*Braseiro, Andando).Nada);
    // No chão, levantando ou no agarrão, o braseiro não pega (caído no chão ninguém apanha; o agarrão não se desfaz).
    Andando.DesdeOUltimo = 5.f;
    FContato NoChao = Andando;
    NoChao.Como = EComoChegou::Caido;
    CONFERIR(TocarArmadilha(*Braseiro, NoChao).Nada);
    FContato SaindoDoChao = Andando;
    SaindoDoChao.Levantando = true;
    CONFERIR(TocarArmadilha(*Braseiro, SaindoDoChao).Nada);
    FContato Segurando = Andando;
    Segurando.NoAgarrao = true;
    CONFERIR(TocarArmadilha(*Braseiro, Segurando).Nada);
    // A queimadura de andar não segura o voo: quem acabou de queimar e é jogado no fogo leva o golpe do voo.
    FContato JogadoNoFogo = Voo;
    JogadoNoFogo.DesdeOUltimo = 0.2f;
    E = TocarArmadilha(*Braseiro, JogadoNoFogo);
    CONFERIR(!E.Nada && E.DoVoo && E.Acerto.Dano == Braseiro->DanoNoVoo);
    // Mas quem quica depois do voo não leva outro.
    JogadoNoFogo.DesdeOUltimoVoo = 0.2f;
    CONFERIR(TocarArmadilha(*Braseiro, JogadoNoFogo).Nada);
    // Andando nas estacas: nada (só no voo).
    CONFERIR(TocarArmadilha(*Estacas, Andando).Nada);
    // Raízes prendem quem pisa, sem dano.
    E = TocarArmadilha(*Raizes, Andando);
    CONFERIR(!E.Nada && E.Preso > 1.f && E.Acerto.Dano == 0.f);

    // O sino badala quando alguém bate nele voando.
    E = TocarArmadilha(*Sino, Voo);
    CONFERIR(E.Badalou && !E.Mata && Sino->RaioDoTonto > 0.f && Sino->TontoPor > 0.f);
    CONFERIR(TocarArmadilha(*Sino, Andando).Nada);

    // Estilo: pontos com o multiplicador do combo e chi até o teto.
    FCombo Combo;
    Combo.Contagem = 10;    // x2
    Combo.Chi = 95;
    const int Pontos = EstiloDaArmadilha(Combo, *Estacas);
    CONFERIR(Pontos == Estacas->PontosDeEstilo * 2);
    CONFERIR(Combo.Pontos == Pontos);
    CONFERIR(Combo.Chi == ChiMaximo);

    // Morto pelo cenário: os pontos são de quem o empurrou há pouco; o empurrão velho (ou o que nunca houve) não conta.
    CONFERIR(EmpurraoAindaConta(0.f) && EmpurraoAindaConta(JanelaDoEmpurrao));
    CONFERIR(!EmpurraoAindaConta(JanelaDoEmpurrao + 0.1f) && !EmpurraoAindaConta(1.0e9f) && !EmpurraoAindaConta(-1.f));

    // O raio: a marca acende antes, depois cai, e o ciclo recomeça.
    FRelogioDoRaio Relogio = ComecarRaio(*Raio, 0.f);
    CONFERIR(!Relogio.MarcaAcesa);
    int Marcas = 0, Quedas = 0;
    float PrimeiraMarca = -1.f, PrimeiraQueda = -1.f;
    for (int i = 1; i <= 1500; ++i)  // 15 s a 100 quadros por segundo
    {
        const EEventoDoRaio Ev = AvancarRaio(*Raio, Relogio, 0.01f);
        if (Ev == EEventoDoRaio::AcenderMarca) { ++Marcas; if (PrimeiraMarca < 0.f) PrimeiraMarca = i * 0.01f; }
        if (Ev == EEventoDoRaio::Cair) { ++Quedas; if (PrimeiraQueda < 0.f) PrimeiraQueda = i * 0.01f; }
    }
    CONFERIR(Marcas == 2 && Quedas == 2);
    CONFERIR(std::fabs(PrimeiraMarca - (Raio->Ciclo - Raio->Aviso)) < 0.02f);
    CONFERIR(std::fabs(PrimeiraQueda - Raio->Ciclo) < 0.02f);
    // Começar no fim do ciclo não pula o aviso: a marca acende no primeiro quadro e o raio vem o aviso inteiro depois.
    FRelogioDoRaio Meio = ComecarRaio(*Raio, 0.95f);
    CONFERIR(!Meio.MarcaAcesa);
    CONFERIR(AvancarRaio(*Raio, Meio, 0.01f) == EEventoDoRaio::AcenderMarca);
    CONFERIR(AvancarRaio(*Raio, Meio, Raio->Aviso - 0.05f) == EEventoDoRaio::Nada);
    CONFERIR(AvancarRaio(*Raio, Meio, 0.05f) == EEventoDoRaio::Cair);
    FRelogioDoRaio Fim = ComecarRaio(*Raio, 1.f);
    CONFERIR(AvancarRaio(*Raio, Fim, 0.01f) == EEventoDoRaio::AcenderMarca);
    const FAcertoEntrada Acerto = AcertoDoRaio(*Raio);
    CONFERIR(Acerto.Dano == Raio->DanoDoRaio && Acerto.Lanca > 0.f && Acerto.IgnoraDefesa);
    // Armadilha sem ciclo não tem raio.
    FRelogioDoRaio Nenhum = ComecarRaio(*Braseiro, 0.5f);
    CONFERIR(AvancarRaio(*Braseiro, Nenhum, 100.f) == EEventoDoRaio::Nada);

    // Linhas ruins.
    Erros.clear();
    const std::vector<FArmadilha> Ruins = LerArmadilhas("Name,Natureza,DanoNoVoo,MataNoVoo,Recarga,RaioDoTonto,TontoPor,Ciclo,Aviso,DanoDoRaio\n"
                                                         "ok,corte,10,True,1,0,0,0,0,0\n"
                                                         "a,gelo,10,False,1,0,0,0,0,0\n"       // natureza desconhecida
                                                         "b,corte,0,True,1,0,0,0,0,0\n"        // mata sem dano
                                                         "c,corte,10,False,0,0,0,0,0,0\n"      // recarga zero
                                                         "d,fogo,0,False,1,0,0,5,6,10\n"       // aviso maior que o ciclo
                                                         "e,pancada,5,False,1,300,0,0,0,0\n"   // sino sem tempo de tonto
                                                         ",corte,10,False,1,0,0,0,0,0\n", Erros); // sem id
    CONFERIR(Ruins.size() == 1);
    CONFERIR(Erros.size() == 6);
}

void ArmadilhasQueFaltavam()
{
    CasoAtual = "armadilhas que faltavam (escadaria, troncos, correntes, vitral, ritual)";
    std::vector<std::string> Erros;
    const std::vector<FArmadilha> Todas = LerArmadilhas(LerArquivo("Data/Armadilhas.csv"), Erros);
    CONFERIR(Erros.empty());
    const FArmadilha* Escadaria = AcharArmadilha(Todas, "escadaria");
    const FArmadilha* Troncos = AcharArmadilha(Todas, "troncos");
    const FArmadilha* Correntes = AcharArmadilha(Todas, "correntes");
    const FArmadilha* Vitral = AcharArmadilha(Todas, "vitral");
    const FArmadilha* Ritual = AcharArmadilha(Todas, "ritual");
    const FArmadilha* Estacas = AcharArmadilha(Todas, "estacas");
    CONFERIR(Escadaria && Troncos && Correntes && Vitral && Ritual && Estacas);
    if (!Escadaria || !Troncos || !Correntes || !Vitral || !Ritual || !Estacas) return;

    FContato Voo;
    Voo.Como = EComoChegou::Lancado;
    FContato Andando;

    // Escadaria: quem rola desce, com um pouco de dano; quem anda sobe e desce à vontade.
    FEfeitoDaArmadilha E = TocarArmadilha(*Escadaria, Voo);
    CONFERIR(!E.Nada && E.Desce > 0.f && E.Acerto.Dano > 0.f && E.Acerto.Dano < 10.f && !E.Mata && E.DaEstilo);
    CONFERIR(TocarArmadilha(*Escadaria, Andando).Nada);
    // Degrau a degrau: a recarga é curta, para rolar a escada inteira.
    CONFERIR(Escadaria->Recarga < 1.f);
    FContato Degrau = Voo;
    Degrau.DesdeOUltimo = Escadaria->Recarga + 0.01f;
    CONFERIR(!TocarArmadilha(*Escadaria, Degrau).Nada);
    // Caído no degrau segue rolando; nas outras armadilhas, caído no chão não apanha.
    FContato NoDegrau;
    NoDegrau.Como = EComoChegou::Caido;
    NoDegrau.Degraus = 3;
    E = TocarArmadilha(*Escadaria, NoDegrau);
    CONFERIR(!E.Nada && E.Desce > 0.f);
    NoDegrau.Degraus = MaximoDeDegrausPorQueda;
    CONFERIR(TocarArmadilha(*Escadaria, NoDegrau).Nada);
    FContato CaidoNasEstacas;
    CaidoNasEstacas.Como = EComoChegou::Caido;
    CONFERIR(TocarArmadilha(*Estacas, CaidoNasEstacas).Nada);
    // As raízes prendem de pé, nunca enroscam; quem passa voando por cima não fica preso nem marcado (a recarga não
    // começa: ele é preso quando se levantar ali).
    const FArmadilha* Raizes = AcharArmadilha(Todas, "raizes");
    CONFERIR(Raizes && TocarArmadilha(*Raizes, Voo).Nada && TocarArmadilha(*Raizes, Andando).Preso > 0.f);
    CONFERIR(!TocarArmadilha(*Raizes, Andando).Enroscou);
    // O monge também rola (sem estilo).
    FContato Monge = Voo;
    Monge.Lado = ELado::Jogador;
    E = TocarArmadilha(*Escadaria, Monge);
    CONFERIR(!E.Nada && E.Desce > 0.f && !E.DaEstilo);

    // Correntes: quem é jogado fica enroscado, sem cair nem recuar; andando, nada.
    E = TocarArmadilha(*Correntes, Voo);
    CONFERIR(!E.Nada && E.Preso >= 1.f && E.Enroscou && !E.Acerto.Derruba && E.DaEstilo && !E.Mata);
    CONFERIR(TocarArmadilha(*Correntes, Andando).Nada);
    FContato ChefeNaCorrente = Voo;
    ChefeNaCorrente.Chefe = true;
    CONFERIR(std::fabs(TocarArmadilha(*Correntes, ChefeNaCorrente).Preso - E.Preso * 0.5f) < 0.001f);

    // Vitral: corta e quebra (a ponte desliga a armadilha); as estacas não quebram.
    E = TocarArmadilha(*Vitral, Voo);
    CONFERIR(!E.Nada && E.Quebrou && E.Acerto.Natureza == ENatureza::Corte && !E.Mata && E.DaEstilo);
    CONFERIR(!TocarArmadilha(*Estacas, Voo).Quebrou);
    CONFERIR(TocarArmadilha(*Vitral, Andando).Nada);

    // Ritual: pulsa no relógio do raio e queima (fogo); ninguém se machuca só de pisar.
    CONFERIR(TocarArmadilha(*Ritual, Andando).Nada && TocarArmadilha(*Ritual, Voo).Nada);
    CONFERIR(Ritual->Ciclo > 0.f && Ritual->Rola == 0.f);
    CONFERIR(AcertoDoRaio(*Ritual).Natureza == ENatureza::Fogo);

    // Troncos: o aviso (ronco) vem antes; no "Cair" o tronco solta e rola de ponta a ponta, antes do próximo aviso.
    CONFERIR(Troncos->Rola > 0.f && Troncos->Rola <= Troncos->Ciclo - Troncos->Aviso);
    const FAcertoEntrada Pancada = AcertoDoRaio(*Troncos);
    CONFERIR(Pancada.Natureza == ENatureza::Pancada && Pancada.Dano == Troncos->DanoDoRaio && Pancada.Lanca > 0.f);
    auto Perto = [](float A, float B) { return std::fabs(A - B) < 0.001f; };
    CONFERIR(Perto(FracaoDoTronco(*Troncos, 0.f), 0.f));
    CONFERIR(Perto(FracaoDoTronco(*Troncos, Troncos->Rola * 0.5f), 0.5f));
    CONFERIR(FracaoDoTronco(*Troncos, Troncos->Rola + 1.f) > 1.f);
    CONFERIR(Perto(FracaoDoTronco(*Troncos, -1.f), 0.f));
    CONFERIR(TroncoRolando(*Troncos, 0.f) && TroncoRolando(*Troncos, Troncos->Rola - 0.01f));
    CONFERIR(!TroncoRolando(*Troncos, Troncos->Rola) && !TroncoRolando(*Troncos, -0.1f));
    // O raio não rola: cai no lugar.
    const FArmadilha* Raio = AcharArmadilha(Todas, "raio");
    CONFERIR(Raio && !TroncoRolando(*Raio, 0.f) && Perto(FracaoDoTronco(*Raio, 0.f), 1.f));
    // Ninguém andando é atropelado pela regra de toque: o tronco acerta pela ponte, no caminho dele.
    CONFERIR(TocarArmadilha(*Troncos, Andando).Nada);

    // Linhas ruins.
    Erros.clear();
    const std::vector<FArmadilha> Ruins = LerArmadilhas("Name,DanoNoVoo,Recarga,Ciclo,Aviso,DanoDoRaio,Quebra,Rola,Desce,PrendeNoVoo\n"
                                                         "ok,10,1,8,1,10,True,3,0,0\n"
                                                         "a,0,1,0,0,0,True,0,0,0\n"        // quebra sem dano
                                                         "b,0,1,0,0,0,False,2,0,0\n"       // rola sem ciclo
                                                         "c,0,1,5,2,10,False,4,0,0\n"      // chega depois do próximo aviso
                                                         "d,0,1,0,0,0,False,-1,0,0\n"      // rola negativo
                                                         "e,0,1,0,0,0,False,0,-5,0\n"      // desce negativo
                                                         "f,0,1,0,0,0,False,0,0,-1\n", Erros); // prende negativo
    CONFERIR(Ruins.size() == 1);
    CONFERIR(Erros.size() == 6);
}

void CaminhoDoMonge()
{
    CasoAtual = "Data/Melhorias.csv";
    std::vector<std::string> Erros;
    const std::vector<FMelhoria> Melhorias = LerMelhorias(LerArquivo("Data/Melhorias.csv"), Erros);
    for (const std::string& E : Erros) std::printf("  erro de leitura: %s\n", E.c_str());
    CONFERIR(Erros.empty());
    CONFERIR(Melhorias.size() == 4);
    const FMelhoria* Vida = AcharMelhoria(Melhorias, "vida");
    CONFERIR(Vida && Vida->Efeito == EEfeitoDaMelhoria::Vida && Vida->Niveis == 3);
    if (!Vida) return;

    // O destino de cada inimigo: só quem ficou tonto conta.
    CONFERIR(DestinoDoInimigo(false, false) == EDestino::NaoConta);
    CONFERIR(DestinoDoInimigo(true, false) == EDestino::Poupado);
    CONFERIR(DestinoDoInimigo(true, true) == EDestino::Finalizado);
    CONFERIR(DestinoDoInimigo(false, true) == EDestino::Finalizado);   // finalização de chi não precisa de tonto
    FCaminho C;
    CONFERIR(FinalDaHistoria(C) == EFinal::Disciplina);                // ninguém finalizado
    RegistrarDestino(C, EDestino::Finalizado);
    CONFERIR(FinalDaHistoria(C) == EFinal::Raiva);
    RegistrarDestino(C, EDestino::Poupado);
    RegistrarDestino(C, EDestino::NaoConta);
    CONFERIR(C.Finalizados == 1 && C.Poupados == 1);
    CONFERIR(FinalDaHistoria(C) == EFinal::Disciplina);                // empate: a disciplina

    // Experiência: pontos da fase / 10, nunca negativa.
    CONFERIR(GanharExperiencia(C, 2345) == 234);
    CONFERIR(GanharExperiencia(C, -50) == 0);
    CONFERIR(C.Experiencia == 234);

    // Comprar: custo n × Custo, até o máximo, por monge.
    C.Experiencia = Vida->Custo * 6;                                   // 1 + 2 + 3
    CONFERIR(CustoDoProximoNivel(*Vida, 0) == Vida->Custo);
    // O que cada nível dá, para a tela do santuário, com o número da tabela.
    FMelhoria Dada;
    Dada.PorNivel = 15.f;
    CONFERIR(TextoDaMelhoria(Dada) == "+15 de vida");
    Dada.Efeito = EEfeitoDaMelhoria::Chi;
    Dada.PorNivel = 1.f;
    CONFERIR(TextoDaMelhoria(Dada) == "+1 de chi por acerto");
    Dada.Efeito = EEfeitoDaMelhoria::Furia;
    Dada.PorNivel = 2.f;
    CONFERIR(TextoDaMelhoria(Dada) == "+2 s de Fúria");
    Dada.Efeito = EEfeitoDaMelhoria::Forca;
    Dada.PorNivel = 0.08f;
    CONFERIR(TextoDaMelhoria(Dada) == "+8% de força nos golpes");
    CONFERIR(ComprarMelhoria(C, Melhorias, "long", "vida"));
    CONFERIR(ComprarMelhoria(C, Melhorias, "long", "vida"));
    CONFERIR(ComprarMelhoria(C, Melhorias, "long", "vida"));
    CONFERIR(C.Experiencia == 0);
    CONFERIR(NivelDaMelhoria(C, "long", "vida") == 3);
    CONFERIR(NivelDaMelhoria(C, "shen", "vida") == 0);
    CONFERIR(CustoDoProximoNivel(*Vida, 3) == -1);
    C.Experiencia = 100000;
    CONFERIR(!ComprarMelhoria(C, Melhorias, "long", "vida"));          // no máximo
    CONFERIR(!ComprarMelhoria(C, Melhorias, "long", "nada"));
    CONFERIR(!ComprarMelhoria(C, Melhorias, "lo.ng", "chi"));
    CONFERIR(C.Experiencia == 100000);
    FCaminho Pobre;
    CONFERIR(!ComprarMelhoria(Pobre, Melhorias, "shen", "vida"));
    CONFERIR(ComprarMelhoria(C, Melhorias, "long", "forca"));
    CONFERIR(ComprarMelhoria(C, Melhorias, "long", "chi"));
    CONFERIR(ComprarMelhoria(C, Melhorias, "long", "furia"));

    // O bônus do monge.
    const FBonusDoMonge B = BonusDoMonge(C, Melhorias, "long");
    CONFERIR(std::fabs(B.VidaExtra - Vida->PorNivel * 3) < 1e-3);
    CONFERIR(B.ChiExtraPorAcerto == 1);
    CONFERIR(B.FuriaExtra > 0.f && B.MultiplicadorDeDano > 1.f);
    const FBonusDoMonge Nada = BonusDoMonge(C, Melhorias, "shen");
    CONFERIR(Nada.VidaExtra == 0.f && Nada.ChiExtraPorAcerto == 0 && Nada.MultiplicadorDeDano == 1.f);

    // Vai e volta pelo progresso; Novo jogo zera o caminho e guarda o resto.
    FProgresso P;
    P.Caminho = C;
    P.Recorde = 777;
    const FProgresso Volta = LerProgresso(EscreverProgresso(P));
    CONFERIR(Volta.Caminho.Finalizados == 1 && Volta.Caminho.Poupados == 1);
    CONFERIR(Volta.Caminho.Experiencia == C.Experiencia);
    CONFERIR(NivelDaMelhoria(Volta.Caminho, "long", "vida") == 3);
    CONFERIR(NivelDaMelhoria(Volta.Caminho, "long", "forca") == 1);
    const FProgresso Torto = LerProgresso("melhoria.long=3\nmelhoria..vida=2\nmelhoria.shen.vida=-1\nmelhoria.shen.chi=abc\npoupados=-4\n");
    CONFERIR(Torto.Caminho.Niveis.empty() && Torto.Caminho.Poupados == 0);
    FProgresso Novo = Volta;
    ComecarHistoria(Novo);
    CONFERIR(Novo.Caminho.Niveis.empty() && Novo.Caminho.Experiencia == 0 && Novo.Caminho.Finalizados == 0);
    CONFERIR(Novo.Recorde == 777);

    // Linhas ruins.
    Erros.clear();
    const std::vector<FMelhoria> Ruins = LerMelhorias("Name,Efeito,PorNivel,Niveis,Custo\n"
                                                      "ok,vida,10,2,100\n"
                                                      "a,voar,1,1,100\n"         // efeito desconhecido
                                                      "b.c,vida,1,1,100\n"       // ponto no id
                                                      "d,vida,0,1,100\n"         // sem efeito
                                                      "ok,chi,1,1,100\n", Erros); // repetido
    CONFERIR(Ruins.size() == 1);
    CONFERIR(Erros.size() == 4);
}

void RastroDeBrasa()
{
    CasoAtual = "Data/NumerosDasHabilidades.csv";
    std::vector<std::string> Erros;
    const std::vector<FNumeroDaHabilidade> Todos = LerNumerosDasHabilidades(LerArquivo("Data/NumerosDasHabilidades.csv"), Erros);
    CONFERIR(Erros.empty());
    const std::vector<FHabilidade> Habilidades = LerHabilidades(LerArquivo("Data/Habilidades.csv"), Erros);
    for (const FNumeroDaHabilidade& N : Todos) CONFERIR(AcharHabilidade(Habilidades, N.Habilidade) != nullptr);
    PERTO(NumeroDaHabilidade(Todos, "RastroDeBrasa", "Duracao", 9.f), 3.f);     // a maiúscula que a Unreal troca
    PERTO(NumeroDaHabilidade(Todos, "rastroDeBrasa", "nada", 9.f), 9.f);        // sem linha, vale o do código
    LerNumerosDasHabilidades("Habilidade,Numero,Valor\na,b,1\na,b,2\na,c,x\n,d,1\ne,,1\n", Erros);
    CONFERIR(Erros.size() == 4);        // repetido, ilegível, sem habilidade e sem nome

    CasoAtual = "o corredor de brasa";
    const FNumerosDaBrasa N = NumerosDaBrasa(Todos);
    CONFERIR(N.Duracao > 0 && N.Entre > 0 && N.MeiaLargura > 0 && N.Alcance > N.Entre && N.Cada > 0);
    CONFERIR(NumerosDaBrasa(LerNumerosDasHabilidades("Habilidade,Numero,Valor\nrastroDeBrasa,entre,0\nrastroDeBrasa,cada,-1\n", Erros)).Entre >= 10.f);
    FRastroDeBrasa R;
    CONFERIR(!NaBrasa(R, N, 0, 0, 0));
    CONFERIR(!RastroAceso(R));
    // O fogo passa de uma vez por 300 cm (um quadro lento): a brasa cai em todo o caminho, não só na ponta.
    CONFERIR(PassarOFogo(R, N, 0, 0, 0, true) == 1);
    CONFERIR(PassarOFogo(R, N, 300, 0, 0, true) == 5);
    CONFERIR(R.Pontos.size() == 6);
    CONFERIR(PassarOFogo(R, N, 330, 0, 0, true) == 0);      // menos que a distância entre elas: ainda não
    CONFERIR(NaBrasa(R, N, 150, 0, 0));
    CONFERIR(NaBrasa(R, N, 150, N.MeiaLargura - 1, 0));
    CONFERIR(!NaBrasa(R, N, 150, N.MeiaLargura + 1, 0));
    CONFERIR(!NaBrasa(R, N, -N.MeiaLargura - 1, 0, 0));
    CONFERIR(!NaBrasa(R, N, 150, 0, 120));                  // no ar por cima do fogo
    CONFERIR(NaBrasa(R, N, 150, 0, -20));                   // chão torto
    // Um vão no meio: do lado de lá recomeça, e no vão não há fogo.
    CONFERIR(PassarOFogo(R, N, 400, 0, 0, false) == 0);
    CONFERIR(PassarOFogo(R, N, 700, 0, 0, false) == 0);
    CONFERIR(PassarOFogo(R, N, 760, 0, 0, true) == 1);
    CONFERIR(!NaBrasa(R, N, 530, 0, 0));
    CONFERIR(NaBrasa(R, N, 760, 0, 0));
    // O alcance: depois dele o Sopro segue sem deixar nada.
    PassarOFogo(R, N, 2000, 0, 0, true);
    CONFERIR(!NaBrasa(R, N, N.Alcance + N.MeiaLargura + 1, 0, 0));
    CONFERIR(NaBrasa(R, N, N.Alcance - 30, 0, 0));
    CONFERIR(PassarOFogo(R, N, 2200, 0, 0, true) == 0);

    CasoAtual = "a brasa esfria na ordem em que caiu";
    FRastroDeBrasa E;
    PassarOFogo(E, N, 0, 0, 0, true);
    AvancarBrasa(E, 1.f);
    PassarOFogo(E, N, 240, 0, 0, true);
    AvancarBrasa(E, N.Duracao - 1.f);
    CONFERIR(!NaBrasa(E, N, 0, 0, 0) || N.MeiaLargura >= 60);     // a primeira apagou; a segunda ainda alcança
    CONFERIR(!NaBrasa(E, N, -60, 0, 0));
    CONFERIR(NaBrasa(E, N, 240, 0, 0));
    CONFERIR(RastroAceso(E));
    AvancarBrasa(E, 1.1f);
    CONFERIR(!NaBrasa(E, N, 240, 0, 0));
    CONFERIR(!RastroAceso(E));

    CasoAtual = "quem pisa na brasa";
    FPeNaBrasa P;
    CONFERIR(PisarNaBrasa(P, N, false, 0.1f) == EToqueDaBrasa::Nada);
    CONFERIR(PisarNaBrasa(P, N, true, 0.1f) == EToqueDaBrasa::Interrompe);        // o primeiro passo dói
    int Vezes = 0;
    for (int i = 0; i < 20; ++i)        // 2 s dentro: queima a cada meio segundo, sem prender
    {
        const EToqueDaBrasa T = PisarNaBrasa(P, N, true, 0.1f);
        CONFERIR(T != EToqueDaBrasa::Interrompe);
        if (T == EToqueDaBrasa::Queima) ++Vezes;
    }
    CONFERIR(Vezes == 4 || Vezes == 3);
    // Entrar e sair na beira não rende um susto por passo.
    PisarNaBrasa(P, N, false, 0.6f);
    CONFERIR(PisarNaBrasa(P, N, true, 0.1f) == EToqueDaBrasa::Queima);
    PisarNaBrasa(P, N, false, N.Descanso);
    CONFERIR(PisarNaBrasa(P, N, true, 0.1f) == EToqueDaBrasa::Interrompe);

    CasoAtual = "o golpe da brasa";
    const FAcertoEntrada Primeiro = AcertoDaBrasa(N, true), Depois = AcertoDaBrasa(N, false);
    CONFERIR(Primeiro.Natureza == ENatureza::Fogo && Primeiro.IgnoraDefesa && Primeiro.LadoDaOrigem == ELado::Jogador);
    FAlvo Alvo;
    Alvo.Lado = ELado::Inimigo;
    Alvo.Vida = Alvo.VidaMax = 40;
    Alvo.Atacando = true;
    CONFERIR(ResolverAcerto(Primeiro, Alvo, FDificuldade{}).Reacao == EReacao::Atingido);
    const FAcertoResultado Segue = ResolverAcerto(Depois, Alvo, FDificuldade{});
    CONFERIR(Segue.Reacao == EReacao::Aguentou);
    PERTO(Segue.DanoAplicado, N.Dano);
    PERTO(Segue.VelocidadeHorizontal, 0.f);
    Alvo.Vida = 1;
    CONFERIR(ResolverAcerto(Depois, Alvo, FDificuldade{}).Reacao == EReacao::Morto);
}

void ArvoreDeHabilidades()
{
    CasoAtual = "Data/Habilidades.csv";
    std::vector<std::string> Erros;
    const std::vector<FHabilidade> Todas = LerHabilidades(LerArquivo("Data/Habilidades.csv"), Erros);
    for (const std::string& E : Erros) std::printf("  erro de leitura: %s\n", E.c_str());
    CONFERIR(Erros.empty());
    CONFERIR(Todas.size() == 12);
    for (const char* Monge : {"long", "shen"})
    {
        for (int Santuario = 1; Santuario <= NumeroDeSantuarios; ++Santuario)
        {
            const std::vector<const FHabilidade*> Lados = HabilidadesDoSantuario(Todas, Monge, Santuario);
            CONFERIR(Lados.size() == 2);
            if (Lados.size() == 2) CONFERIR(Lados[0]->Lado != Lados[1]->Lado);
        }
    }
    CONFERIR(HabilidadesDoSantuario(Todas, "long", 4).empty());
    CONFERIR(HabilidadesDoSantuario(Todas, "garra", 1).empty());

    CasoAtual = "escolher habilidade";
    FCaminho C;
    CONFERIR(!HabilidadeEscolhida(C, Todas, 1, "long", 1));
    CONFERIR(EscolherHabilidade(C, Todas, 1, "rastroDeBrasa", 1));
    CONFERIR(TemHabilidade(C, Todas, 1, "long", "rastroDeBrasa", 2));
    CONFERIR(TemHabilidade(C, Todas, 1, "Long", "RastroDeBrasa", 4));      // a maiúscula que a Unreal troca
    CONFERIR(!TemHabilidade(C, Todas, 1, "long", "rastroDeBrasa", 1));     // a fase 1 vem antes do primeiro santuário
    CONFERIR(!TemHabilidade(C, Todas, 1, "shen", "rastroDeBrasa", 2));
    CONFERIR(!TemHabilidade(C, Todas, 1, "long", "rastroDeBrasa", 10));    // a Sobrevivência é a "fase" 10 de Data/Fases.csv
    CONFERIR(TemHabilidade(C, Todas, 1, "long", "rastroDeBrasa", 0));      // a sala de treino, como nos poderes
    CONFERIR(C.Experiencia == 0);                                          // é de graça
    // Santuário fechado, jogador de fora e id que não existe.
    CONFERIR(!EscolherHabilidade(C, Todas, 1, "redemoinho", 1));
    CONFERIR(!EscolherHabilidade(C, Todas, 0, "passoDeCinza", 3));
    CONFERIR(!EscolherHabilidade(C, Todas, 5, "passoDeCinza", 3));
    CONFERIR(!EscolherHabilidade(C, Todas, 1, "nada", 3));
    // Dois Longs lutam diferente.
    CONFERIR(EscolherHabilidade(C, Todas, 2, "passoDeCinza", 1));
    CONFERIR(TemHabilidade(C, Todas, 1, "long", "rastroDeBrasa", 2) && !TemHabilidade(C, Todas, 1, "long", "passoDeCinza", 2));
    CONFERIR(TemHabilidade(C, Todas, 2, "long", "passoDeCinza", 2) && !TemHabilidade(C, Todas, 2, "long", "rastroDeBrasa", 2));
    // No santuário seguinte dá para trocar a antiga e misturar os lados; trocar tira a de antes.
    CONFERIR(EscolherHabilidade(C, Todas, 1, "passoDeCinza", 2));
    CONFERIR(EscolherHabilidade(C, Todas, 1, "redemoinho", 2));
    CONFERIR(!TemHabilidade(C, Todas, 1, "long", "rastroDeBrasa", 3) && TemHabilidade(C, Todas, 1, "long", "passoDeCinza", 3));
    CONFERIR(TemHabilidade(C, Todas, 1, "long", "redemoinho", 3) && !TemHabilidade(C, Todas, 1, "long", "redemoinho", 2));
    // Trocar de monge não apaga as do outro.
    CONFERIR(EscolherHabilidade(C, Todas, 1, "raizDePedra", 2));
    CONFERIR(TemHabilidade(C, Todas, 1, "shen", "raizDePedra", 2) && TemHabilidade(C, Todas, 1, "long", "passoDeCinza", 2));
    CONFERIR(C.Habilidades.size() == 4);

    CasoAtual = "habilidade no progresso";
    FProgresso P;
    P.Caminho = C;
    const FProgresso Volta = LerProgresso(EscreverProgresso(P));
    CONFERIR(Volta.Caminho.Habilidades.size() == 4);
    CONFERIR(TemHabilidade(Volta.Caminho, Todas, 2, "long", "passoDeCinza", 2));
    const FProgresso Torto = LerProgresso("habilidade.1.long=x\nhabilidade.9.long.1=x\nhabilidade.1.long.7=x\n"
                                          "habilidade.1..1=x\nhabilidade.a.long.1=x\nhabilidade.1.long.1=\n");
    CONFERIR(Torto.Caminho.Habilidades.empty());
    // Habilidade que saiu da tabela, ou que é de outro santuário: não vale, e dá para escolher de novo por cima.
    FProgresso Velho = LerProgresso("habilidade.1.long.1=aposentada\nhabilidade.2.long.1=redemoinho\n");
    CONFERIR(!HabilidadeEscolhida(Velho.Caminho, Todas, 1, "long", 1));
    CONFERIR(!HabilidadeEscolhida(Velho.Caminho, Todas, 2, "long", 1));
    CONFERIR(EscolherHabilidade(Velho.Caminho, Todas, 1, "rastroDeBrasa", 1) && Velho.Caminho.Habilidades.size() == 2);
    ComecarHistoria(P);
    CONFERIR(P.Caminho.Habilidades.empty());

    CasoAtual = "Habilidades.csv com linhas ruins";
    const std::vector<FHabilidade> Ruins = LerHabilidades("Name,Lutador,Santuario,Lado,Nome,Descricao\n"
                                                          "ok,long,1,brasa,Ok,Texto\n"
                                                          "a,long,4,brasa,A,Texto\n"       // santuário que não existe
                                                          "b,long,x,brasa,B,Texto\n"       // número ilegível
                                                          "c,,1,brasa,C,Texto\n"           // sem monge
                                                          "ok,long,2,brasa,Ok,Texto\n"     // id repetido
                                                          "d,long,1,brasa,D,Texto\n", Erros); // o lado já tem dono
    CONFERIR(Ruins.size() == 1);
    CONFERIR(Erros.size() == 5);
}

void EsquivaEDirecional()
{
    CasoAtual = "esquiva e golpe direcional";
    FEsquiva E;
    FCombo Combo;
    CONFERIR(PodeEsquivar(E) && !EstaEsquivando(E));
    CONFERIR(ComecarEsquiva(E));
    CONFERIR(!ComecarEsquiva(E));                       // já esquivando
    CONFERIR(!EstaInvulneravel(E));                     // o primeiro instante ainda pega
    bool Perfeita = false;
    CONFERIR(!EsquivouGolpe(E, Combo, Perfeita) && !Perfeita);
    AvancarEsquiva(E, 0.1f);
    CONFERIR(EstaInvulneravel(E));
    CONFERIR(EsquivouGolpe(E, Combo, Perfeita) && Perfeita);
    CONFERIR(Combo.Chi == ChiDaEsquivaPerfeita && EmContra(E));
    CONFERIR(EsquivouGolpe(E, Combo, Perfeita) && !Perfeita);  // segundo golpe na mesma esquiva: escapa, sem prêmio
    CONFERIR(Combo.Chi == ChiDaEsquivaPerfeita);
    AvancarEsquiva(E, 0.25f);                           // 0,35 s: fim da invulnerabilidade
    CONFERIR(EstaEsquivando(E) && !EstaInvulneravel(E));
    CONFERIR(AvancarEsquiva(E, 0.1f));                  // acabou
    CONFERIR(!EstaEsquivando(E) && !PodeEsquivar(E));   // recarga
    AvancarEsquiva(E, RecargaDaEsquiva + 0.01f);
    CONFERIR(PodeEsquivar(E));
    CONFERIR(VelocidadeDaEsquiva() * InvulneravelAte >= DistanciaDaEsquiva - 1.f);

    // O contra-ataque: o próximo golpe tira mais, uma vez, dentro da janela.
    FAcertoEntrada Soco;
    Soco.Dano = 10.f;
    CONFERIR(EmContra(E));
    CONFERIR(std::fabs(GolpeNoContra(Soco, E).Dano - 10.f * DanoNoContra) < 1e-3);
    CONFERIR(!EmContra(E) && GolpeNoContra(Soco, E).Dano == 10.f);
    FEsquiva Outra;
    ComecarEsquiva(Outra);
    AvancarEsquiva(Outra, 0.1f);
    EsquivouGolpe(Outra, Combo, Perfeita);
    CONFERIR(FracaoDoContra(Outra) == 1.f);             // o brilho do monge começa cheio...
    AvancarEsquiva(Outra, JanelaDoContra * 0.5f);
    CONFERIR(std::fabs(FracaoDoContra(Outra) - 0.5f) < 1e-3);       // ...e cai com o tempo que resta
    AvancarEsquiva(Outra, JanelaDoContra + 0.1f);
    CONFERIR(!EmContra(Outra) && FracaoDoContra(Outra) == 0.f);     // a janela fecha sozinha

    // O peteleco no analógico.
    CONFERIR(PetelecoNoAnalogico(FPlano{ 0.f, 0.f }, FPlano{ 0.9f, 0.f }));
    CONFERIR(!PetelecoNoAnalogico(FPlano{ 0.8f, 0.f }, FPlano{ 0.9f, 0.1f }));  // já estava fora: não repete
    CONFERIR(!PetelecoNoAnalogico(FPlano{ 0.f, 0.f }, FPlano{ 0.3f, 0.3f }));   // fraco

    // O alvo na direção: o mais perto no cone; fora do cone ou longe, ninguém.
    const std::vector<FPlano> Alvos = { FPlano{ 300.f, 0.f }, FPlano{ 150.f, 40.f }, FPlano{ -100.f, 0.f }, FPlano{ 0.f, 200.f } };
    CONFERIR(EscolherAlvoNaDirecao(Alvos, FPlano{ 1.f, 0.f }) == 1);
    CONFERIR(EscolherAlvoNaDirecao(Alvos, FPlano{ -1.f, 0.f }) == 2);
    CONFERIR(EscolherAlvoNaDirecao(Alvos, FPlano{ 0.f, 1.f }) == 3);
    CONFERIR(EscolherAlvoNaDirecao(Alvos, FPlano{ 0.f, -1.f }) == -1);
    CONFERIR(EscolherAlvoNaDirecao(Alvos, FPlano{ 0.f, 0.f }) == -1);
    CONFERIR(EscolherAlvoNaDirecao({ FPlano{ 600.f, 0.f } }, FPlano{ 1.f, 0.f }) == -1);
    // Desempate pelo alinhamento: à mesma distância, o de frente.
    CONFERIR(EscolherAlvoNaDirecao({ FPlano{ 141.f, 141.f }, FPlano{ 200.f, 0.f } }, FPlano{ 1.f, 0.f }) == 1);
}

void TrilhaESom()
{
    CasoAtual = "trilha e som do golpe";
    FSituacaoDaLuta Calma;
    CONFERIR(AlvoDaCamada(Calma, ECamada::Base) == 1.f);
    CONFERIR(AlvoDaCamada(Calma, ECamada::Percussao) == 0.f && AlvoDaCamada(Calma, ECamada::Tensao) == 0.f);
    FSituacaoDaLuta Luta;
    Luta.InimigosVivos = 2;
    Luta.DesdeOUltimoGolpe = 1.f;
    CONFERIR(AlvoDaCamada(Luta, ECamada::Percussao) == 1.f && AlvoDaCamada(Luta, ECamada::Tensao) == 0.f);
    Luta.DesdeOUltimoGolpe = LutaQuente + 1.f;
    CONFERIR(AlvoDaCamada(Luta, ECamada::Percussao) == 0.5f);        // esfriou
    Luta.InimigosVivos = InimigosNaPressao;
    CONFERIR(AlvoDaCamada(Luta, ECamada::Tensao) == 0.6f);
    Luta.InimigosVivos = InimigosNoCerco;
    CONFERIR(AlvoDaCamada(Luta, ECamada::Tensao) == 1.f);
    FSituacaoDaLuta Perigo;
    Perigo.InimigosVivos = 1;
    Perigo.MenorVida = 0.2f;
    CONFERIR(AlvoDaCamada(Perigo, ECamada::Tensao) == 1.f);
    FSituacaoDaLuta Chefe;
    Chefe.ChefeNaLuta = true;
    CONFERIR(AlvoDaCamada(Chefe, ECamada::Chefe) == 1.f && AlvoDaCamada(Chefe, ECamada::Percussao) == 1.f);
    CONFERIR(AlvoDaCamada(Chefe, ECamada::Furia) == 0.f);
    Chefe.ChefeNaFuria = true;
    CONFERIR(AlvoDaCamada(Chefe, ECamada::Furia) == 1.f);
    FSituacaoDaLuta Monge;
    Monge.AlguemNaFuria = true;
    CONFERIR(AlvoDaCamada(Monge, ECamada::Furia) == 1.f);
    Chefe.Vitoria = true;
    CONFERIR(AlvoDaCamada(Chefe, ECamada::Chefe) == 0.f && AlvoDaCamada(Chefe, ECamada::Base) == 1.f);

    // Sobe rápido, desce devagar.
    FTrilha T;
    Luta.DesdeOUltimoGolpe = 0.f;
    AvancarTrilha(T, Luta, 0.25f);
    CONFERIR(std::fabs(VolumeDaCamada(T, ECamada::Percussao) - 0.5f) < 1e-3);
    AvancarTrilha(T, Luta, 0.5f);
    CONFERIR(VolumeDaCamada(T, ECamada::Percussao) == 1.f);
    CONFERIR(VolumeDaCamada(T, ECamada::Base) == 1.f);
    AvancarTrilha(T, Calma, 1.5f);
    CONFERIR(std::fabs(VolumeDaCamada(T, ECamada::Percussao) - 0.5f) < 1e-3);
    AvancarTrilha(T, Calma, 10.f);
    CONFERIR(VolumeDaCamada(T, ECamada::Percussao) == 0.f && VolumeDaCamada(T, ECamada::Tensao) == 0.f);

    // O som do golpe.
    const FSomDoGolpe Leve = SomDoAcerto(ENatureza::Pancada, 6.f, EReacao::Atingido, false);
    CONFERIR(!Leve.Nada && Leve.Impacto && Leve.Pano && !Leve.Osso && Leve.VozDeDor && !Leve.VozDeMorte);
    const FSomDoGolpe Pesado = SomDoAcerto(ENatureza::Pancada, 25.f, EReacao::Derrubado, true);
    CONFERIR(Pesado.Osso && Pesado.Volume > Leve.Volume && Pesado.Tom < Leve.Tom);
    CONFERIR(Pesado.Volume <= 1.f && Pesado.Tom >= 0.85f);
    const FSomDoGolpe Morte = SomDoAcerto(ENatureza::Corte, 30.f, EReacao::Morto, true);
    CONFERIR(Morte.VozDeMorte && !Morte.VozDeDor && !Morte.Osso && Morte.Natureza == ENatureza::Corte);
    const FSomDoGolpe Fogo = SomDoAcerto(ENatureza::Fogo, 20.f, EReacao::Atingido, true);
    CONFERIR(!Fogo.Pano && !Fogo.Osso && Fogo.Impacto);
    const FSomDoGolpe Guarda = SomDoAcerto(ENatureza::Pancada, 2.f, EReacao::Bloqueou, false);
    CONFERIR(Guarda.Bloqueio && !Guarda.Impacto && !Guarda.VozDeDor);
    const FSomDoGolpe Armadura = SomDoAcerto(ENatureza::Pancada, 8.f, EReacao::Aguentou, false);
    CONFERIR(Armadura.Impacto && !Armadura.VozDeDor);
    CONFERIR(SomDoAcerto(ENatureza::Pancada, 0.f, EReacao::Aguentou, false).Nada);    // protegido: nada

    // O kiai: especial sempre, comum um a cada GolpesPorGrito.
    int Contador = 0;
    int Gritos = 0;
    for (int i = 0; i < GolpesPorGrito * 4; ++i) Gritos += GritaNoGolpe(false, Contador) ? 1 : 0;
    CONFERIR(Gritos == 4);
    CONFERIR(GritaNoGolpe(true, Contador));

    // Sorteio sem repetir.
    FAleatorio Aleatorio(7u);
    FSorteioSemRepetir Sorteio;
    int Anterior = -1;
    bool Repetiu = false;
    bool ForaDaFaixa = false;
    int Vistas[4] = { 0, 0, 0, 0 };
    for (int i = 0; i < 400; ++i)
    {
        const int V = Sortear(Sorteio, 4, Aleatorio);
        Repetiu = Repetiu || V == Anterior;
        ForaDaFaixa = ForaDaFaixa || V < 0 || V > 3;
        if (V >= 0 && V <= 3) ++Vistas[V];
        Anterior = V;
    }
    CONFERIR(!Repetiu && !ForaDaFaixa);
    CONFERIR(Vistas[0] > 50 && Vistas[1] > 50 && Vistas[2] > 50 && Vistas[3] > 50);
    CONFERIR(Sortear(Sorteio, 1, Aleatorio) == 0 && Sortear(Sorteio, 0, Aleatorio) == -1);

    // O bando ronda: um rosnado por vez, a cada 3 a 6 s, passando de um lobo a outro; sozinho, o mesmo rosna sempre.
    for (const int Lobos : { 1, 2, 5 })
    {
        FRondaDoBando Ronda;
        float UltimaHora = -1.f;
        int Quem = -1, Rosnados = 0, Seguidos = 0;
        bool NoPrazo = true;
        for (int Quadro = 0; Quadro < 60 * 60; ++Quadro)
        {
            const float Agora = 10.f + static_cast<float>(Quadro) / 60.f;
            for (int Lobo = 0; Lobo < Lobos; ++Lobo)
            {
                if (!PodeRosnar(Ronda, Agora, Lobo == Quem, Aleatorio)) continue;
                const float Passou = Agora - UltimaHora;
                const float Teto = RondaMaxima + (Lobos == 1 ? CedeAVez : 0.f) + 0.05f;
                if (UltimaHora >= 0.f && (Passou < RondaMinima - 0.05f || Passou > Teto)) NoPrazo = false;
                if (UltimaHora < 0.f && Quadro == 0) NoPrazo = false;     // ninguém rosna no instante em que o bando aparece
                Seguidos += Lobo == Quem ? 1 : 0;
                UltimaHora = Agora;
                Quem = Lobo;
                ++Rosnados;
            }
        }
        CONFERIR(NoPrazo && Rosnados >= 7 && Rosnados <= 20);
        CONFERIR(Lobos == 1 || Seguidos == 0);
    }

    // As patas: com muitos lobos, cada uma mais baixa, e nunca uma metralha.
    CONFERIR(VolumeDaPata(0) == 1.f && VolumeDaPata(1) == 1.f);
    CONFERIR(VolumeDaPata(4) == 0.5f && VolumeDaPata(8) < VolumeDaPata(4) && VolumeDaPata(8) > 0.3f);
    float UltimaPata = -1.f;
    CONFERIR(PataSoa(UltimaPata, 5.f) && !PataSoa(UltimaPata, 5.f) && !PataSoa(UltimaPata, 5.02f) && PataSoa(UltimaPata, 5.04f));
}

void NotaDeEstilo()
{
    CasoAtual = "nota de estilo";
    FMedidorDeEstilo M;
    CONFERIR(NotaDoMedidor(M) == ENotaDeEstilo::Novico);
    CONFERIR(std::string(NomeDaNota(ENotaDeEstilo::Dragao)) == "Dragão");
    // Repetir rende cada vez menos: 3, 3, 1,5, 0,75.
    CONFERIR(RegistrarAcao(M, EAcaoDeEstilo::Soco) == 3.f);
    CONFERIR(RegistrarAcao(M, EAcaoDeEstilo::Soco) == 3.f);
    CONFERIR(RegistrarAcao(M, EAcaoDeEstilo::Soco) == 1.5f);
    CONFERIR(RegistrarAcao(M, EAcaoDeEstilo::Soco) == 0.75f);
    // Variar volta a valer inteiro.
    CONFERIR(RegistrarAcao(M, EAcaoDeEstilo::Chute) == 4.f);
    CONFERIR(RegistrarAcao(M, EAcaoDeEstilo::Soco) == 3.f);
    // Só socando, nunca sai de Noviço; variando com o cenário e finalizando, chega a Dragão.
    FMedidorDeEstilo SoSoco;
    for (int i = 0; i < 200; ++i)
    {
        RegistrarAcao(SoSoco, EAcaoDeEstilo::Soco);
        AvancarEstilo(SoSoco, 0.3f);
    }
    CONFERIR(NotaDoMedidor(SoSoco) == ENotaDeEstilo::Novico);
    FMedidorDeEstilo Bonito;
    const EAcaoDeEstilo Roda[] = { EAcaoDeEstilo::Soco, EAcaoDeEstilo::Chute, EAcaoDeEstilo::Malabarismo, EAcaoDeEstilo::Arremesso,
                                   EAcaoDeEstilo::Armadilha, EAcaoDeEstilo::Especial, EAcaoDeEstilo::Finalizacao };
    for (int i = 0; i < 14; ++i)
    {
        RegistrarAcao(Bonito, Roda[i % 7]);
        AvancarEstilo(Bonito, 0.3f);
    }
    CONFERIR(NotaDoMedidor(Bonito) == ENotaDeEstilo::Dragao);
    CONFERIR(Bonito.Valor <= MaximoDeEstilo);
    // Apanhar derruba a largura de uma nota e zera a sequência: de qualquer valor, no máximo uma nota abaixo.
    const float Antes = Bonito.Valor;
    PerderEstilo(Bonito);
    CONFERIR(std::fabs(Bonito.Valor - (Antes - EstiloPerdidoAoApanhar)) < 1e-3 && Bonito.Seguidas == 0);
    for (float V = 0.f; V <= MaximoDeEstilo; V += 0.5f)
    {
        FMedidorDeEstilo Golpeado;
        Golpeado.Valor = V;
        const int NotaAntes = static_cast<int>(NotaDoMedidor(Golpeado));
        PerderEstilo(Golpeado);
        CONFERIR(NotaAntes - static_cast<int>(NotaDoMedidor(Golpeado)) <= 1);
    }
    // A dupla não apaga a repetição do golpe: soco, dupla, soco, dupla... o soco segue rendendo menos, e a dupla
    // também, até vir uma ação nova.
    FMedidorDeEstilo EmDupla;
    float UltimoSoco = 0.f, UltimaDupla = 0.f;
    for (int i = 0; i < 5; ++i)
    {
        UltimoSoco = RegistrarAcao(EmDupla, EAcaoDeEstilo::Soco);
        UltimaDupla = RegistrarAcao(EmDupla, EAcaoDeEstilo::Dupla);
        EmDupla.Valor = 0.f;
    }
    CONFERIR(EmDupla.Seguidas == 5 && EmDupla.DuplasSeguidas == 5);
    PERTO(UltimoSoco, ValorDaAcao(EAcaoDeEstilo::Soco) / 8.f);
    PERTO(UltimaDupla, ValorDaAcao(EAcaoDeEstilo::Dupla) / 8.f);
    PERTO(RegistrarAcao(EmDupla, EAcaoDeEstilo::Chute), ValorDaAcao(EAcaoDeEstilo::Chute));
    PERTO(RegistrarAcao(EmDupla, EAcaoDeEstilo::Dupla), ValorDaAcao(EAcaoDeEstilo::Dupla));
    // Parado: não cai antes de 2 s, depois cai 8 por s.
    FMedidorDeEstilo Parado;
    Parado.Valor = 50.f;
    AvancarEstilo(Parado, 1.9f);
    CONFERIR(Parado.Valor == 50.f);
    AvancarEstilo(Parado, 1.f);
    CONFERIR(std::fabs(Parado.Valor - 42.f) < 1e-3);
    CONFERIR(NotaDoMedidor(Parado) == ENotaDeEstilo::Monge);
    CONFERIR(std::fabs(FracaoDentroDaNota(Parado) - 0.1f) < 1e-3);
    FMedidorDeEstilo Caindo;
    Caindo.Valor = 41.f;
    Caindo.Parado = 3.f;
    CONFERIR(!AvancarEstilo(Caindo, 0.1f));             // 40,2: ainda Monge
    CONFERIR(AvancarEstilo(Caindo, 0.1f));              // 39,4: caiu para Discípulo
    Caindo.Bonus = 0.f;
    // O bônus: 10 por s em Monge (2,9 s parado em Monge = 29), pago inteiro e zerado.
    CONFERIR(ColherBonusDeEstilo(Parado) == 29);
    CONFERIR(ColherBonusDeEstilo(Parado) == 0);
    FMedidorDeEstilo Novico;
    AvancarEstilo(Novico, 10.f);
    CONFERIR(ColherBonusDeEstilo(Novico) == 0);

    // Que ação foi o acerto.
    FGolpe Soco;
    Soco.Id = "soco2";
    FGolpe ChuteAereo;
    ChuteAereo.Id = "chuteAereo";
    FGolpe Poder;
    Poder.Id = "especial";
    Poder.Chi = 30;
    CONFERIR(AcaoDoAcerto(Soco, EReacao::Atingido) == EAcaoDeEstilo::Soco);
    CONFERIR(AcaoDoAcerto(ChuteAereo, EReacao::Derrubado) == EAcaoDeEstilo::Chute);
    CONFERIR(AcaoDoAcerto(Poder, EReacao::Lancado) == EAcaoDeEstilo::Especial);
    CONFERIR(AcaoDoAcerto(Soco, EReacao::Malabarismo) == EAcaoDeEstilo::Malabarismo);
}

void JuntosEMelhor()
{
    CasoAtual = "juntos é melhor";
    // Um ajudando: 2,5 s.
    FLevantar L;
    CONFERIR(!AvancarLevantar(L, 1, 1.f));
    CONFERIR(std::fabs(FracaoDoLevantar(L) - 0.4f) < 1e-3);
    CONFERIR(!AvancarLevantar(L, 1, 1.f));
    CONFERIR(AvancarLevantar(L, 1, 0.6f));
    CONFERIR(L.Progresso == 0.f);
    // Soltar faz voltar devagar, sem passar de zero.
    AvancarLevantar(L, 1, 2.f);
    AvancarLevantar(L, 0, 1.f);
    CONFERIR(std::fabs(L.Progresso - 1.f) < 1e-3);
    AvancarLevantar(L, 0, 10.f);
    CONFERIR(L.Progresso == 0.f);
    // Dois ajudando: 1,5× mais rápido (2,5 / 1,5 ≈ 1,67 s); três: 2×.
    FLevantar Dois;
    CONFERIR(!AvancarLevantar(Dois, 2, 1.6f));
    CONFERIR(AvancarLevantar(Dois, 2, 0.1f));
    FLevantar Tres;
    CONFERIR(AvancarLevantar(Tres, 3, 1.25f));
    FLevantar Demais;
    CONFERIR(AvancarLevantar(Demais, 9, 1.25f));           // nunca mais que os 3 companheiros possíveis
    CONFERIR(VidaAoLevantar > 0.f && VidaAoLevantar < 1.f);

    // O chefe cresce com o grupo.
    CONFERIR(MultiplicadorDoChefe(1) == 1.f && MultiplicadorDoChefe(2) == 1.5f);
    CONFERIR(MultiplicadorDoChefe(4) == 2.5f && MultiplicadorDoChefe(9) == 2.5f && MultiplicadorDoChefe(0) == 1.f);
}

void GolpeFinalDosChefes()
{
    CasoAtual = "golpe final dos chefes";
    std::vector<std::string> Erros;
    const std::vector<FGolpeFinal> Todos = LerGolpesFinais(LerArquivo("Data/GolpesFinais.csv"), Erros);
    CONFERIR(Erros.empty());
    CONFERIR(Todos.size() == 4);
    // Todo chefe da tabela de chefes tem a sua cena.
    const std::vector<FChefe> Chefes = LerChefes(LerArquivo("Data/Chefes.csv"), Erros);
    for (const FChefe& C : Chefes) CONFERIR(AcharGolpeFinal(Todos, C.Lutador) != nullptr);
    const FGolpeFinal* Gigante = AcharGolpeFinal(Todos, "gigante");
    CONFERIR(Gigante && Gigante->Passos.size() == 3);
    for (const FPassoDoFim& P : Gigante->Passos) CONFERIR(P.Botao == EBotaoDoFim::Defesa);   // o guardião é acalmado
    const FGolpeFinal* Feiticeiro = AcharGolpeFinal(Todos, "feiticeiro");
    CONFERIR(Feiticeiro && Feiticeiro->Alterna && Feiticeiro->Passos.back().Botao == EBotaoDoFim::Poder);

    // Linhas ruins não entram: janelas encostadas, passo fora da cena, botão desconhecido.
    std::vector<std::string> ErrosRuins;
    const std::vector<FGolpeFinal> Ruins = LerGolpesFinais(
        "Chefe,Id,Nome,Duracao,Passos,Janela,PontosPorPasso,PontosPerfeito,Alterna\n"
        "a,x,X,2,0.5:soco 0.8:chute,0.3,100,100,False\n"
        "b,x,X,2,0.5:soco 1.9:chute,0.3,100,100,False\n"
        "c,x,X,2,0.5:cabecada,0.3,100,100,False\n"
        "d,x,X,2,0.5:soco 1.2:chute,0.3,100,100,False\n", ErrosRuins);
    CONFERIR(Ruins.size() == 1 && Ruins[0].Chefe == "d");
    CONFERIR(ErrosRuins.size() == 3);

    // Uma cena de 2 passos para conferir o tempo.
    FGolpeFinal G;
    G.Chefe = "teste";
    G.Duracao = 2.f;
    G.Passos = {{0.6f, EBotaoDoFim::Soco}, {1.4f, EBotaoDoFim::Chute}};
    G.Janela = 0.25f;
    G.PontosPorPasso = 100;
    G.PontosPerfeito = 300;

    // Solo, perfeito.
    FCenaFinal Cena = ComecarCenaFinal(G, 1);
    CONFERIR(ApertarNaCena(Cena, 0, EBotaoDoFim::Soco).empty());        // antes do aviso, o aperto não conta
    std::vector<FEventoDaCena> E = AvancarCenaFinal(Cena, 0.2f);
    CONFERIR(E.size() == 1 && E[0].Tipo == EEventoDaCena::Mostrar && E[0].Passo == 0 && E[0].Monge == -1);
    AvancarCenaFinal(Cena, 0.25f);                                      // 0,45: dentro da janela (0,35 a 0,85)
    E = ApertarNaCena(Cena, 0, EBotaoDoFim::Soco);
    CONFERIR(E.size() == 1 && E[0].Tipo == EEventoDaCena::Acertou && E[0].Passo == 0 && E[0].Monge == 0);
    CONFERIR(ApertarNaCena(Cena, 0, EBotaoDoFim::Soco).empty());        // o próximo ainda não acendeu
    AvancarCenaFinal(Cena, 0.95f);                                      // 1,4
    E = ApertarNaCena(Cena, 0, EBotaoDoFim::Chute);
    CONFERIR(E.size() == 1 && E[0].Tipo == EEventoDaCena::Acertou && E[0].Passo == 1);
    E = AvancarCenaFinal(Cena, 1.f);
    CONFERIR(E.size() == 1 && E[0].Tipo == EEventoDaCena::Fim && Cena.Acabou);
    CONFERIR(CenaPerfeita(Cena) && PontosDaCena(Cena) == 500);
    CONFERIR(AvancarCenaFinal(Cena, 1.f).empty() && ApertarNaCena(Cena, 0, EBotaoDoFim::Soco).empty());

    // Solo: cedo demais com o botão aceso vacila e, sozinho, perde o passo; a cena segue.
    FCenaFinal Cedo = ComecarCenaFinal(G, 1);
    AvancarCenaFinal(Cedo, 0.2f);                                       // aceso, mas a janela abre em 0,35
    E = ApertarNaCena(Cedo, 0, EBotaoDoFim::Soco);
    CONFERIR(E.size() == 2 && E[0].Tipo == EEventoDaCena::Vacilou && E[1].Tipo == EEventoDaCena::Errou);
    CONFERIR(PassoAtual(Cedo) == 1);
    // Deixar a janela passar também erra, com Monge -1.
    E = AvancarCenaFinal(Cedo, 1.5f);                                   // 1,7: passou de 1,65
    bool ErrouSozinho = false;
    for (const FEventoDaCena& Ev : E) if (Ev.Tipo == EEventoDaCena::Errou && Ev.Passo == 1 && Ev.Monge == -1) ErrouSozinho = true;
    CONFERIR(ErrouSozinho);
    E = AvancarCenaFinal(Cedo, 0.5f);
    CONFERIR(!E.empty() && E.back().Tipo == EEventoDaCena::Fim);
    CONFERIR(Cedo.Acertos == 0 && PontosDaCena(Cedo) == 0 && !CenaPerfeita(Cedo));

    // Cooperativo: quem vacila perde a vez, outro monge ainda acerta.
    FCenaFinal Dupla = ComecarCenaFinal(G, 2);
    AvancarCenaFinal(Dupla, 0.5f);
    E = ApertarNaCena(Dupla, 0, EBotaoDoFim::Chute);
    CONFERIR(E.size() == 1 && E[0].Tipo == EEventoDaCena::Vacilou && E[0].Monge == 0);
    CONFERIR(ApertarNaCena(Dupla, 0, EBotaoDoFim::Soco).empty());       // já vacilou neste passo
    E = ApertarNaCena(Dupla, 1, EBotaoDoFim::Soco);
    CONFERIR(E.size() == 1 && E[0].Tipo == EEventoDaCena::Acertou && E[0].Monge == 1);
    CONFERIR(Dupla.PerdeuOPasso == 0);                                  // o passo seguinte vale para os dois
    CONFERIR(ApertarNaCena(Dupla, 5, EBotaoDoFim::Soco).empty());       // monge que não está na cena

    // Alternando: o passo 0 é do monge 0, o 1 do monge 1; o outro apertando não conta.
    FGolpeFinal Alterna = G;
    Alterna.Alterna = true;
    FCenaFinal Vez = ComecarCenaFinal(Alterna, 2);
    CONFERIR(MongeDoPasso(Vez, 0) == 0 && MongeDoPasso(Vez, 1) == 1 && MongeDoPasso(Vez, 2) == 0);
    E = AvancarCenaFinal(Vez, 0.5f);
    CONFERIR(E.size() == 1 && E[0].Monge == 0);
    CONFERIR(ApertarNaCena(Vez, 1, EBotaoDoFim::Soco).empty());
    E = ApertarNaCena(Vez, 0, EBotaoDoFim::Chute);                      // o dono vacilou: ninguém mais pode
    CONFERIR(E.size() == 2 && E[1].Tipo == EEventoDaCena::Errou);
    // No solo, quem alterna vira qualquer um.
    FCenaFinal VezSolo = ComecarCenaFinal(Alterna, 1);
    CONFERIR(MongeDoPasso(VezSolo, 1) == -1);
    CONFERIR(ComecarCenaFinal(G, 0).Monges == 1 && ComecarCenaFinal(G, 9).Monges == MaximoDeMongesNoFim);

    // Um quadro enorme não pula nada: avisos, erros e o fim saem em ordem.
    FCenaFinal Pulo = ComecarCenaFinal(G, 1);
    E = AvancarCenaFinal(Pulo, 5.f);
    CONFERIR(E.size() == 5);
    CONFERIR(E[0].Tipo == EEventoDaCena::Mostrar && E[1].Tipo == EEventoDaCena::Errou && E[2].Tipo == EEventoDaCena::Mostrar);
    CONFERIR(E[3].Tipo == EEventoDaCena::Errou && E[4].Tipo == EEventoDaCena::Fim);
}

void Conquistas()
{
    CasoAtual = "conquistas";
    std::vector<std::string> Erros;
    const std::vector<FConquista> Todas = LerConquistas(LerArquivo("Data/Conquistas.csv"), Erros);
    CONFERIR(Erros.empty());
    CONFERIR(Todas.size() == 35);
    // Prontas para os consoles: 1000 de gamerscore, múltiplos de 5, todas com troféu; e as que fecham a história valem ouro.
    for (const std::string& P : ConferirConquistasParaConsoles(Todas)) std::printf("  console: %s\n", P.c_str());
    CONFERIR(ConferirConquistasParaConsoles(Todas).empty());
    CONFERIR(PontosDeTrofeuDoPlayStation(Todas) == 18 * 15 + 10 * 30 + 7 * 90);  // 1200, a conferir com a Sony
    // O nome de API é o mesmo que o exportador da Steam escreve.
    CONFERIR(NomeDeApiDaConquista("primeiroPasso") == "PRIMEIRO_PASSO");
    CONFERIR(NomeDeApiDaConquista("oTemploResiste") == "O_TEMPLO_RESISTE");
    CONFERIR(NomeDeApiDaConquista("inabalavel") == "INABALAVEL");
    {
        std::vector<std::string> NomesDeApi;
        for (const FConquista& Q : Todas) NomesDeApi.push_back(NomeDeApiDaConquista(Q.Id));
        std::sort(NomesDeApi.begin(), NomesDeApi.end());
        CONFERIR(std::adjacent_find(NomesDeApi.begin(), NomesDeApi.end()) == NomesDeApi.end());
        const std::string Csv = LerArquivo("docs/steam/conquistas.csv");
        for (const FConquista& Q : Todas) CONFERIR(Csv.find("\n" + NomeDeApiDaConquista(Q.Id) + ",") != std::string::npos);
    }
    for (const char* Id : {"trezentosAnos", "maoAberta", "punhoFechado", "caminhoIngreme", "mestreDoTemplo"})
    {
        const FConquista* Q = AcharConquista(Todas, Id);
        CONFERIR(Q && Q->Trofeu == ETrofeu::Ouro);
    }
    {
        std::vector<FConquista> Ruins = Todas;
        Ruins[0].Pontos += 3;                   // 1003 e não é múltiplo de 5
        Ruins[1].Trofeu = ETrofeu::Nenhum;
        CONFERIR(ConferirConquistasParaConsoles(Ruins).size() == 3);
        std::vector<std::string> ErrosDoTrofeu;
        CONFERIR(LerConquistas("Id,Nome,Medida,Meta,Trofeu\na,A,m,1,platina\nb,B,m,1,ouro\n", ErrosDoTrofeu).size() == 1
                 && ErrosDoTrofeu.size() == 1);
        CONFERIR(std::string(NomeDoTrofeu(ETrofeu::Prata)) == "prata" && std::string(NomeDoTrofeu(ETrofeu::Nenhum)).empty());
    }
    // Todo chefe tem a sua (a medida é chefe.<lutador>).
    const std::vector<FChefe> Chefes = LerChefes(LerArquivo("Data/Chefes.csv"), Erros);
    for (const FChefe& C : Chefes)
    {
        bool Tem = false;
        for (const FConquista& Q : Todas) Tem = Tem || Q.Medida == "chefe." + C.Lutador;
        CONFERIR(Tem);
    }
    // Os finais são ocultos.
    CONFERIR(AcharConquista(Todas, "maoAberta") && AcharConquista(Todas, "maoAberta")->Oculta);

    // Linhas ruins: meta zero, id repetido, medida com espaço, sem nome.
    std::vector<std::string> ErrosRuins;
    const std::vector<FConquista> Ruins = LerConquistas(
        "Id,Nome,Descricao,Medida,Meta,Oculta\n"
        "a,A,,inimigos,0,False\n"
        "b,B,,inimigos,5,False\n"
        "b,B2,,inimigos,5,False\n"
        "c,C,,dois nomes,5,False\n"
        "d,,,inimigos,5,False\n", ErrosRuins);
    CONFERIR(Ruins.size() == 1 && Ruins[0].Id == "b" && ErrosRuins.size() == 4);

    // Medidas: contadores somam, máximos só sobem, as do progresso vêm do progresso.
    FProgresso P;
    SomarMedida(P.Conquistas, "chefe.mestreSombra", 1);
    SomarMedida(P.Conquistas, "chefe.mestreSombra", 0);                 // zero e negativo não contam
    SomarMedida(P.Conquistas, "chefe.mestreSombra", -5);
    CONFERIR(ValorDoContador(P.Conquistas, "chefe.mestreSombra") == 1);
    AnotarMaximo(P.Conquistas, "notaMaxima", 3);
    AnotarMaximo(P.Conquistas, "notaMaxima", 1);
    CONFERIR(ValorDoContador(P.Conquistas, "notaMaxima") == 3);
    SomarMedida(P.Conquistas, "nome torto", 1);
    CONFERIR(P.Conquistas.Contadores.size() == 2);
    P.Estatisticas.Inimigos = 150;
    P.Estatisticas.FasesConcluidas = 1;
    std::vector<std::string> Novas = ConferirConquistasDoProgresso(Todas, P);
    CONFERIR(Novas.size() == 3);
    CONFERIR(Novas[0] == "primeiroPasso" && Novas[1] == "oTemploResiste" && Novas[2] == "cemSombras");
    CONFERIR(ConferirConquistasDoProgresso(Todas, P).empty());          // ganha uma vez só
    const FConquista* Mil = AcharConquista(Todas, "milSombras");
    CONFERIR(Mil && std::fabs(FracaoDaConquista(*Mil, P.Conquistas, MedidasDoProgresso(P)) - 0.15f) < 1e-4);
    CONFERIR(FracaoDaConquista(*AcharConquista(Todas, "cemSombras"), P.Conquistas, MedidasDoProgresso(P)) == 1.f);
    AnotarMaximo(P.Conquistas, "notaMaxima", 4);
    Novas = ConferirConquistasDoProgresso(Todas, P);
    CONFERIR(Novas.size() == 1 && Novas[0] == "notaDeDragao");

    // Ficam no arquivo do progresso; o novo jogo não as tira; apagar tira.
    const FProgresso Lido = LerProgresso(EscreverProgresso(P));
    CONFERIR(ConquistaGanha(Lido.Conquistas, "cemSombras") && ConquistaGanha(Lido.Conquistas, "notaDeDragao"));
    CONFERIR(ValorDoContador(Lido.Conquistas, "chefe.mestreSombra") == 1 && ValorDoContador(Lido.Conquistas, "notaMaxima") == 4);
    CONFERIR(Lido.Conquistas.Ganhas.size() == P.Conquistas.Ganhas.size());
    FProgresso Novo = Lido;
    ComecarHistoria(Novo);
    CONFERIR(ConquistaGanha(Novo.Conquistas, "cemSombras"));
    ApagarProgresso(Novo);
    CONFERIR(Novo.Conquistas.Ganhas.empty() && Novo.Conquistas.Contadores.empty());
    // Linhas tortas no arquivo não derrubam nada nem viram conquista.
    const FProgresso Torto = LerProgresso("medida.x=abc\nmedida.=3\nconquista.y=talvez\nconquista.z=sim\nconquista.z=sim\nmedida.w=-2\n");
    CONFERIR(Torto.Conquistas.Contadores.empty());
    CONFERIR(Torto.Conquistas.Ganhas.size() == 1 && Torto.Conquistas.Ganhas[0] == "z");
}

void Dicas()
{
    CasoAtual = "dicas";
    std::vector<std::string> Erros;
    const std::vector<FDica> Todas = LerDicas(LerArquivo("Data/Dicas.csv"), Erros);
    CONFERIR(Erros.empty());
    CONFERIR(Todas.size() == 21);
    for (const FDica& D : Todas) CONFERIR(D.Texto.size() < 140);          // cabe numa faixa da tela

    std::vector<std::string> ErrosRuins;
    const std::vector<FDica> Ruins = LerDicas(
        "Id,Gatilho,Texto,Vezes,Prioridade,Duracao\n"
        "a,g,Oi,0,1,4\n"
        "b,g,,1,1,4\n"
        "c,dois gatilhos,Oi,1,1,4\n"
        "d,g,Oi,1,1,4\n"
        "d,g,Oi,1,1,4\n", ErrosRuins);
    CONFERIR(Ruins.size() == 1 && ErrosRuins.size() == 4);

    // Uma tabela pequena para o tempo.
    std::vector<FDica> T(3);
    T[0].Id = "fraca"; T[0].Gatilho = "g"; T[0].Texto = "1"; T[0].Prioridade = 1; T[0].Duracao = 2.f; T[0].Vezes = 2;
    T[1].Id = "forte"; T[1].Gatilho = "g"; T[1].Texto = "2"; T[1].Prioridade = 5; T[1].Duracao = 2.f;
    T[2].Id = "outra"; T[2].Gatilho = "h"; T[2].Texto = "3"; T[2].Duracao = 2.f;
    FDicasVistas Vistas;
    FMostradorDeDicas M;
    AvisarGatilho(T, Vistas, M, "g");
    AvisarGatilho(T, Vistas, M, "g");                                   // não duplica na fila
    CONFERIR(M.Fila.size() == 2);
    std::vector<FEventoDaDica> E = AvancarDicas(T, Vistas, M, 0.1f);
    CONFERIR(E.size() == 1 && E[0].Tipo == EEventoDaDica::Mostrar && E[0].Id == "forte");   // a de maior prioridade
    CONFERIR(VezesVista(Vistas, "forte") == 1);
    AvisarGatilho(T, Vistas, M, "g");                                   // a forte está na tela, a fraca na fila
    CONFERIR(M.Fila.size() == 1);
    E = AvancarDicas(T, Vistas, M, 2.f);
    CONFERIR(E.size() == 1 && E[0].Tipo == EEventoDaDica::Esconder && E[0].Id == "forte");
    CONFERIR(AvancarDicas(T, Vistas, M, 3.f).empty());                  // respiro de 4 s
    E = AvancarDicas(T, Vistas, M, 1.1f);
    CONFERIR(E.size() == 1 && E[0].Id == "fraca");
    // A forte (1 vez) já se esgotou; a fraca pode mais uma.
    AvancarDicas(T, Vistas, M, 2.f);
    AvisarGatilho(T, Vistas, M, "g");
    CONFERIR(M.Fila.size() == 1 && M.Fila[0].Id == "fraca");
    // Esperou demais na fila (uma dica longa na tela): perdeu a hora e não conta como vista.
    FMostradorDeDicas Ocupado;
    Ocupado.Atual = "forte";
    Ocupado.Resta = 30.f;
    AvisarGatilho(T, Vistas, Ocupado, "h");
    CONFERIR(Ocupado.Fila.size() == 1);
    AvancarDicas(T, Vistas, Ocupado, 11.f);
    CONFERIR(Ocupado.Fila.size() == 1);
    AvancarDicas(T, Vistas, Ocupado, 1.5f);
    CONFERIR(Ocupado.Fila.empty());
    CONFERIR(VezesVista(Vistas, "outra") == 0);
    // A dica sabe de quem é (os botões do texto são os do aparelho dele) e a urgente não espera: tira a da tela e
    // aparece sem o respiro, mesmo com prioridade menor.
    FDicasVistas Novas;
    FMostradorDeDicas Ja;
    AvisarGatilho(T, Novas, Ja, "g", 2);
    E = AvancarDicas(T, Novas, Ja, 0.1f);
    CONFERIR(E.size() == 1 && E[0].Id == "forte" && E[0].Jogador == 2 && Ja.JogadorAtual == 2);
    AvisarGatilho(T, Novas, Ja, "h", -1, true);
    E = AvancarDicas(T, Novas, Ja, 0.1f);
    CONFERIR(E.size() == 2 && E[0].Tipo == EEventoDaDica::Esconder && E[0].Id == "forte" && E[0].Jogador == 2);
    CONFERIR(E[1].Tipo == EEventoDaDica::Mostrar && E[1].Id == "outra" && E[1].Jogador == -1);
    CONFERIR(Ja.Fila.size() == 1 && Ja.Fila[0].Id == "fraca");         // a fraca segue na fila, sem passar na frente
    E = AvancarDicas(T, Novas, Ja, 2.f);
    CONFERIR(E.size() == 1 && E[0].Tipo == EEventoDaDica::Esconder);   // depois da urgente, o respiro volta

    // Fica no progresso; o novo jogo não zera, apagar zera; a opção de desligar também é guardada.
    FProgresso P;
    P.DicasVistas = Vistas;
    P.Opcoes.Dicas = false;
    const FProgresso Lido = LerProgresso(EscreverProgresso(P));
    CONFERIR(VezesVista(Lido.DicasVistas, "forte") == 1 && VezesVista(Lido.DicasVistas, "fraca") == 1);
    CONFERIR(!Lido.Opcoes.Dicas);
    FProgresso Novo = Lido;
    ComecarHistoria(Novo);
    CONFERIR(VezesVista(Novo.DicasVistas, "forte") == 1);
    ApagarProgresso(Novo);
    CONFERIR(Novo.DicasVistas.Vezes.empty() && !Novo.Opcoes.Dicas);
    CONFERIR(LerProgresso("dica.x=abc\ndica.=2\ndica.y=3\n").DicasVistas.Vezes.size() == 1);
    LimparMostrador(M);
    CONFERIR(M.Atual.empty() && M.Fila.empty());
}

void Pausa()
{
    CasoAtual = "pausa";
    FPausa P;
    // O jogador 2 pausa e vira o dono; o 1 não mexe no menu nem despausa.
    CONFERIR(ApertarPausa(P, 1) == EAcaoDaPausa::Nada && P.Pausado && P.Dono == 1);
    CONFERIR(ApertarPausa(P, 0) == EAcaoDaPausa::Nada && P.Pausado);
    MoverNaPausa(P, 0, 1);
    CONFERIR(P.Selecionado == 0);
    CONFERIR(ConfirmarNaPausa(P, 0) == EAcaoDaPausa::Nada && VoltarNaPausa(P, 0) == EAcaoDaPausa::Nada);
    // O dono anda pelo menu dando a volta.
    MoverNaPausa(P, 1, -1);
    CONFERIR(ItemSelecionado(P) == EItemDaPausa::VoltarAoMenu);
    MoverNaPausa(P, 1, 1);
    CONFERIR(ItemSelecionado(P) == EItemDaPausa::Continuar);
    MoverNaPausa(P, 1, 1);
    CONFERIR(ConfirmarNaPausa(P, 1) == EAcaoDaPausa::AbrirOpcoes);
    MoverNaPausa(P, 1, 1);
    CONFERIR(ItemSelecionado(P) == EItemDaPausa::ModoAprendiz);
    CONFERIR(ConfirmarNaPausa(P, 1) == EAcaoDaPausa::AlternarAprendiz && P.Pausado && !P.Confirmando);
    MoverNaPausa(P, 1, 1);
    CONFERIR(ItemSelecionado(P) == EItemDaPausa::ModoFoto);
    CONFERIR(ConfirmarNaPausa(P, 1) == EAcaoDaPausa::AbrirModoFoto && P.Pausado);
    // Recomeçar pergunta com o Não marcado; confirmar no Não volta à lista.
    MoverNaPausa(P, 1, 1);
    CONFERIR(ItemSelecionado(P) == EItemDaPausa::RecomecarFase);
    CONFERIR(ConfirmarNaPausa(P, 1) == EAcaoDaPausa::Nada && P.Confirmando && !P.SimMarcado);
    CONFERIR(ConfirmarNaPausa(P, 1) == EAcaoDaPausa::Nada && !P.Confirmando);
    // De novo, agora no Sim.
    ConfirmarNaPausa(P, 1);
    MoverNaPausa(P, 1, -1);
    CONFERIR(P.SimMarcado);
    CONFERIR(ConfirmarNaPausa(P, 1) == EAcaoDaPausa::RecomecarFase);
    // Voltar fecha a pergunta; voltar de novo continua.
    MoverNaPausa(P, 1, 1);
    CONFERIR(ItemSelecionado(P) == EItemDaPausa::VoltarAoMenu);
    ConfirmarNaPausa(P, 1);
    CONFERIR(VoltarNaPausa(P, 1) == EAcaoDaPausa::Nada && !P.Confirmando && P.Pausado);
    ConfirmarNaPausa(P, 1);
    MoverNaPausa(P, 1, 1);
    CONFERIR(ConfirmarNaPausa(P, 1) == EAcaoDaPausa::VoltarAoMenu);
    CONFERIR(VoltarNaPausa(P, 1) == EAcaoDaPausa::Continuar);
    CONFERIR(ApertarPausa(P, 1) == EAcaoDaPausa::Continuar);         // o Start do dono também continua
    Despausar(P);
    CONFERIR(!P.Pausado && P.Dono == -1);
    // Controle caiu: pausa com ele de dono, mesmo se outro já tinha pausado.
    PausarPorControle(P, 2);
    CONFERIR(P.Pausado && P.Dono == 2);
    ApertarPausa(P, 0);
    PausarPorControle(P, 3);
    CONFERIR(P.Dono == 3);
    CONFERIR(ApertarPausa(P, -1) == EAcaoDaPausa::Nada);
    CONFERIR(ItensDaPausa().size() == 6);
    // O Aprendiz na luta: só de quem entrou, mesmo confirmado; liga e desliga.
    FEscolha E;
    CONFERIR(!AlternarAprendizNaLuta(E, 2) && !EhAprendiz(E, 2));
    E.Entrou[1] = true;
    E.Confirmou[1] = true;
    CONFERIR(AlternarAprendizNaLuta(E, 2) && EhAprendiz(E, 2));
    CONFERIR(!AlternarAprendizNaLuta(E, 2) && !EhAprendiz(E, 2));
    CONFERIR(!AlternarAprendizNaLuta(E, 0) && !AlternarAprendizNaLuta(E, 5));
    // A oferta: na terceira queda, uma vez; nunca a quem já é aprendiz.
    FOfertaDoAprendiz O;
    CONFERIR(!ContarQuedaParaAjuda(O, 0, false) && !ContarQuedaParaAjuda(O, 0, false));
    CONFERIR(ContarQuedaParaAjuda(O, 0, false));
    CONFERIR(!ContarQuedaParaAjuda(O, 0, false));
    for (int I = 0; I < 5; ++I) CONFERIR(!ContarQuedaParaAjuda(O, 1, true));
    // As quedas com o Aprendiz ligado não contam: depois de desligar, precisa cair 3 vezes de novo.
    CONFERIR(!ContarQuedaParaAjuda(O, 1, false) && !ContarQuedaParaAjuda(O, 1, false) && ContarQuedaParaAjuda(O, 1, false));
    CONFERIR(!ContarQuedaParaAjuda(O, -1, false) && !ContarQuedaParaAjuda(O, 4, false));
    // A janela perdeu o foco: pausa com o jogador 1; já pausado (por outro), o dono fica.
    FPausa Foco;
    PausarPorFoco(Foco);
    CONFERIR(Foco.Pausado && Foco.Dono == 0);
    Despausar(Foco);
    ApertarPausa(Foco, 2);
    PausarPorFoco(Foco);
    CONFERIR(Foco.Dono == 2);
    // Suspenso com o jogador 1 fora da luta: o dono é quem a ponte indicar.
    FPausa Fundo;
    PausarPorFoco(Fundo, 3);
    CONFERIR(Fundo.Pausado && Fundo.Dono == 3);
    FPausa SemNinguem;
    PausarPorFoco(SemNinguem, -1);
    CONFERIR(SemNinguem.Dono == 0);
}

void CenasDaHistoria()
{
    CasoAtual = "cenas da história";
    std::vector<std::string> Erros;
    const std::vector<FCenaDaHistoria> Cenas = LerCenas(LerArquivo("Data/Cenas.csv"), Erros);
    const std::vector<FFala> Falas = LerFalas(LerArquivo("Data/Falas.csv"), Cenas, Erros);
    CONFERIR(Erros.empty());
    CONFERIR(Cenas.size() == 26);
    // Toda cena tem fala, e toda fala cabe numa legenda de duas linhas.
    for (const FCenaDaHistoria& C : Cenas) CONFERIR(!ComecarCenaDaHistoria(Falas, C.Id).Falas.empty());
    for (const FFala& F : Falas) CONFERIR(F.Texto.size() < 110);

    // Qual cena toca em cada momento.
    CONFERIR(CenasDoMomento(Cenas, 1, EMomentoDaCena::Chefe, EFinalDaCena::Qualquer) == std::vector<std::string>{"1.2"});
    // O Bambuzal conta a história andando: nada para a luta até a boca da caverna, e cada conversa tem o seu lugar.
    CONFERIR(CenasDoMomento(Cenas, 2, EMomentoDaCena::Comeco, EFinalDaCena::Qualquer).empty());
    CONFERIR(ConversaDaqui(Cenas, 2, 10.f, {}).empty());
    CONFERIR(ConversaDaqui(Cenas, 2, 400.f, {}) == "2.1" && ConversaDaqui(Cenas, 1, 9000.f, {}) == "1.1e" && ConversaDaqui(Cenas, 3, 7400.f, {}) == "3.2"
             && ConversaDaqui(Cenas, 4, 9000.f, {}).empty());
    CONFERIR(ConversaDaqui(Cenas, 2, 400.f, {"2.1"}).empty());
    // Quem passou correndo por duas ouve só a de mais adiante: a de trás já não é daqui.
    CONFERIR(ConversaDaqui(Cenas, 2, 9000.f, {}) == "2.3" && ConversaDaqui(Cenas, 2, 9000.f, {"2.3"}).empty());
    CONFERIR((CenasDoMomento(Cenas, 4, EMomentoDaCena::Chefe, EFinalDaCena::Disciplina) == std::vector<std::string>{"4.2", "4.3"}));
    CONFERIR(CenasDoMomento(Cenas, 4, EMomentoDaCena::Fim, EFinalDaCena::Disciplina) == std::vector<std::string>{"4.5d"});
    CONFERIR(CenasDoMomento(Cenas, 4, EMomentoDaCena::Fim, EFinalDaCena::Raiva) == std::vector<std::string>{"4.5r"});
    CONFERIR(CenasDoMomento(Cenas, 4, EMomentoDaCena::Fim, EFinalDaCena::Qualquer).empty());
    CONFERIR(CenasDoMomento(Cenas, 9, EMomentoDaCena::Comeco, EFinalDaCena::Qualquer).empty());
    // O prólogo abre o Novo jogo, antes da 1.1; a Sala de Treino (fase 0) não toca cena.
    CONFERIR((CenasParaTocar(Cenas, 1, EMomentoDaCena::Comeco, EFinalDaCena::Disciplina, true)
              == std::vector<std::string>{"0.1", "0.2", "1.1"}));
    CONFERIR((CenasParaTocar(Cenas, 1, EMomentoDaCena::Comeco, EFinalDaCena::Disciplina, false)
              == std::vector<std::string>{"1.1"}));
    CONFERIR((CenasParaTocar(Cenas, 1, EMomentoDaCena::Chefe, EFinalDaCena::Disciplina, true)
              == std::vector<std::string>{"1.2"}));
    CONFERIR((CenasParaTocar(Cenas, 3, EMomentoDaCena::Comeco, EFinalDaCena::Disciplina, true)
              == std::vector<std::string>{"3.1"}));
    CONFERIR(CenasParaTocar(Cenas, 0, EMomentoDaCena::Comeco, EFinalDaCena::Disciplina, true).empty());
    CONFERIR(CenasParaTocar(Cenas, 0, EMomentoDaCena::Fim, EFinalDaCena::Disciplina, false).empty());

    // Linhas ruins.
    std::vector<std::string> ErrosRuins;
    const std::vector<FCenaDaHistoria> Poucas = LerCenas(
        "Id,Fase,Momento,Final,Titulo\n"
        "a,1,comeco,,A\n"
        "a,1,fim,,Repetida\n"
        "b,1,depois,,Momento ruim\n"
        "c,1,fim,alegria,Final ruim\n"
        ",1,fim,,Sem id\n"
        "d,x,fim,,Fase ilegível\n", ErrosRuins);
    CONFERIR(Poucas.size() == 1 && ErrosRuins.size() == 5);
    ErrosRuins.clear();
    const std::vector<FFala> PoucasFalas = LerFalas(
        "Cena,Ordem,Quem,Texto,Duracao\n"
        "a,2,long,Segunda,\n"
        "a,1,shen,\"Primeira, com vírgula\",3\n"
        "z,1,long,Cena que não existe,\n"
        "a,3,,Sem quem,\n"
        "a,4,long,Negativa,-1\n", Poucas, ErrosRuins);
    CONFERIR(PoucasFalas.size() == 2 && ErrosRuins.size() == 3);
    CONFERIR(PoucasFalas[0].Texto == "Primeira, com vírgula" && PoucasFalas[1].Ordem == 2);

    // Tempo de ler: conta letras, não bytes; nunca menos que o mínimo.
    CONFERIR(TempoDeLeitura("Oi") == LeituraMinima);
    CONFERIR(std::fabs(TempoDeLeitura(std::string(40, 'a')) - (LeituraBase + 40 * LeituraPorLetra)) < 1e-4f);
    CONFERIR(TempoDeLeitura("ãããããããããããããããããããããããããããããããããããããããã") == TempoDeLeitura(std::string(40, 'a')));
    CONFERIR(DuracaoDaFala(PoucasFalas[0]) == 3.f);

    // Tocando: a primeira fala sai no primeiro quadro; cada uma dura a dela; o fim vem depois da última.
    FTocadorDeCena T = ComecarCenaDaHistoria(PoucasFalas, "a");
    CONFERIR(T.Falas.size() == 2 && T.Falas[0].Ordem == 1);
    std::vector<FEventoDaHistoria> Ev = AvancarCenaDaHistoria(T, 0.016f, false);
    CONFERIR(Ev.size() == 1 && Ev[0].Tipo == EEventoDaHistoria::Fala && Ev[0].Fala == 0);
    CONFERIR(!AdiantarFala(T));                                      // acabou de aparecer: não pula sem querer
    CONFERIR(AvancarCenaDaHistoria(T, 2.9f, false).empty());
    Ev = AvancarCenaDaHistoria(T, 0.2f, false);
    CONFERIR(Ev.size() == 1 && Ev[0].Fala == 1 && T.Atual == 1);
    // Um botão adianta (depois do mínimo); o fim sai no quadro seguinte.
    AvancarCenaDaHistoria(T, MinimoAntesDeAdiantar, false);
    CONFERIR(AdiantarFala(T));
    Ev = AvancarCenaDaHistoria(T, 0.016f, false);
    CONFERIR(Ev.size() == 1 && Ev[0].Tipo == EEventoDaHistoria::Fim && T.Acabou && !T.Pulou);
    CONFERIR(AvancarCenaDaHistoria(T, 1.f, false).empty());
    CONFERIR(!AdiantarFala(T));

    // Segurar o pular: soltar zera; segurar SegurarParaPular s acaba a cena.
    FTocadorDeCena P = ComecarCenaDaHistoria(Falas, "1.3");
    AvancarCenaDaHistoria(P, 0.016f, false);
    AvancarCenaDaHistoria(P, 0.6f, true);
    CONFERIR(std::fabs(FracaoDoPular(P) - 0.6f) < 1e-4f);
    AvancarCenaDaHistoria(P, 0.016f, false);
    CONFERIR(FracaoDoPular(P) == 0.f && !P.Acabou);
    AvancarCenaDaHistoria(P, 0.5f, true);
    Ev = AvancarCenaDaHistoria(P, 0.5f, true);
    CONFERIR(Ev.size() == 1 && Ev[0].Tipo == EEventoDaHistoria::Fim && P.Acabou && P.Pulou);
    // Um quadro enorme passa várias falas de uma vez, em ordem.
    FTocadorDeCena G = ComecarCenaDaHistoria(Falas, "1.3");
    AvancarCenaDaHistoria(G, 0.016f, false);
    Ev = AvancarCenaDaHistoria(G, 1000.f, false);
    CONFERIR(Ev.size() == G.Falas.size() && Ev.back().Tipo == EEventoDaHistoria::Fim && Ev[0].Fala == 1);
    // Cena sem falas acaba no primeiro quadro.
    FTocadorDeCena V = ComecarCenaDaHistoria(Falas, "nenhuma");
    Ev = AvancarCenaDaHistoria(V, 0.016f, false);
    CONFERIR(Ev.size() == 1 && Ev[0].Tipo == EEventoDaHistoria::Fim && V.Acabou);
}

void ResultadoDaFase()
{
    CasoAtual = "resultado da fase";
    std::vector<std::string> Erros;
    const std::vector<FDestaque> Destaques = LerDestaques(LerArquivo("Data/Destaques.csv"), Erros);
    CONFERIR(Erros.empty());
    CONFERIR(Destaques.size() == 11);

    std::vector<std::string> ErrosRuins;
    const std::vector<FDestaque> Ruins = LerDestaques(
        "Id,Nome,Descricao,Medida,Sentido,Limite\n"
        "a,A,,inimigos,maior,1\n"
        "a,Repetido,,inimigos,maior,1\n"
        "b,B,,voo,maior,1\n"
        "c,C,,quedas,igual,1\n"
        "d,,,quedas,maior,1\n"
        "e,E,,quedas,maior,x\n", ErrosRuins);
    CONFERIR(Ruins.size() == 1 && ErrosRuins.size() == 5);

    double Valor = 0;
    FFichaDaFase F;
    F.DanoLevado = 42.5f;
    CONFERIR(ValorDaFicha(F, "danoLevado", Valor) && Valor == 42.5);
    CONFERIR(!ValorDaFicha(F, "nada", Valor));

    // Sozinho: sem destaque.
    CONFERIR(DistribuirDestaques(Destaques, {F}).empty());

    // Dois monges: Long derruba mais; Shen apanha menos e esquiva mais.
    FFichaDaFase Long, Shen;
    Long.Jogador = 0; Long.Inimigos = 12; Long.Finalizacoes = 3; Long.MaiorCombo = 22; Long.DanoLevado = 300; Long.Pontos = 9000;
    Shen.Jogador = 1; Shen.Inimigos = 7; Shen.Finalizacoes = 3; Shen.MaiorCombo = 9; Shen.DanoLevado = 80; Shen.EsquivasPerfeitas = 4; Shen.Pontos = 5000;
    std::vector<FDestaqueGanho> G = DistribuirDestaques(Destaques, {Long, Shen});
    // Punho de Ferro para Long; Sem Piedade empata (não sai); Correnteza seria de Long (já tem um); Intocável para Shen.
    CONFERIR(G.size() == 2);
    CONFERIR(G[0].Jogador == 0 && G[0].Destaque == "punhoDeFerro" && G[0].Valor == 12);
    CONFERIR(G[1].Jogador == 1 && G[1].Destaque == "intocavel" && G[1].Valor == 80);

    // O limite: ninguém passou de 2 derrubados, e o "menor" precisa ficar abaixo do limite.
    FFichaDaFase A, B;
    A.Jogador = 2; A.Inimigos = 2; A.DanoLevado = 400;
    B.Jogador = 3; B.Inimigos = 1; B.DanoLevado = 500;
    G = DistribuirDestaques(Destaques, {A, B});
    CONFERIR(G.empty());
    // Três monges: o terceiro também tem a sua chance (o Cabeça-Dura).
    FFichaDaFase C;
    C.Jogador = 2; C.Quedas = 3; C.DanoLevado = 600;
    G = DistribuirDestaques(Destaques, {Long, Shen, C});
    CONFERIR(G.size() == 3 && G[2].Jogador == 2 && G[2].Destaque == "cabecaDura");
    // Cada monge, um destaque só.
    std::vector<int> Quantos(4, 0);
    for (const FDestaqueGanho& Ganho : G) ++Quantos[static_cast<size_t>(Ganho.Jogador)];
    for (int Q : Quantos) CONFERIR(Q <= 1);

    // A tela: confirmar só depois do mínimo; fecha com todos os presentes prontos ou no tempo máximo.
    FTelaDeResultado T = ComecarResultado(0b0101);     // monges 0 e 2
    CONFERIR(!AvancarResultado(T, 0.5f));
    CONFERIR(!ConfirmarNoResultado(T, 0));
    CONFERIR(!AvancarResultado(T, MinimoNoResultado));
    CONFERIR(ConfirmarNoResultado(T, 0) && EstaPronto(T, 0));
    CONFERIR(!ConfirmarNoResultado(T, 0));               // duas vezes não conta
    CONFERIR(!ConfirmarNoResultado(T, 1));               // quem não está na tela
    CONFERIR(!ConfirmarNoResultado(T, -1) && !ConfirmarNoResultado(T, 40));
    CONFERIR(!AvancarResultado(T, 0.016f));
    CONFERIR(ConfirmarNoResultado(T, 2));
    CONFERIR(AvancarResultado(T, 0.016f));
    FTelaDeResultado Sozinha = ComecarResultado(0b0001);
    CONFERIR(!AvancarResultado(Sozinha, MaximoNoResultado - 0.1f));
    CONFERIR(AvancarResultado(Sozinha, 0.2f));
}

void Sobrevivencia()
{
    CasoAtual = "sobrevivência";
    std::vector<std::string> Erros;
    const std::vector<FTipoDaSobrevivencia> Tipos = LerSobrevivencia(LerArquivo("Data/Sobrevivencia.csv"), Erros);
    CONFERIR(Erros.empty());
    CONFERIR(Tipos.size() == 10);
    // Todo tipo da tabela existe na tabela de lutadores.
    const std::vector<FLutador> Lutadores = LerLutadores(LerArquivo("Data/Lutadores.csv"), Erros);
    for (const FTipoDaSobrevivencia& T : Tipos)
    {
        bool Existe = false;
        for (const FLutador& L : Lutadores) Existe = Existe || L.Id == T.Tipo;
        CONFERIR(Existe);
    }

    std::vector<std::string> ErrosRuins;
    const std::vector<FTipoDaSobrevivencia> Ruins = LerSobrevivencia(
        "Tipo,Custo,DesdeAOnda,Chefe\n"
        "a,1,1,False\n"
        ",1,1,False\n"
        "b,0,1,False\n"
        "c,1,0,False\n"
        "d,x,1,False\n"
        "e,0,5,True\n", ErrosRuins);
    CONFERIR(Ruins.size() == 2 && ErrosRuins.size() == 4);

    // Orçamento cresce com a onda e com o grupo.
    CONFERIR(OrcamentoDaOnda(1, 1) == 3);
    CONFERIR(OrcamentoDaOnda(3, 1) == 6);
    CONFERIR(OrcamentoDaOnda(1, 2) == 4);
    CONFERIR(OrcamentoDaOnda(1, 9) == OrcamentoDaOnda(1, 4));
    CONFERIR(VidaDosComuns(1) == 1.f && VidaDosComuns(500) == VidaMaximaDosComuns);

    // A onda 1: só Sombras (é o único tipo liberado), o orçamento inteiro.
    FAleatorio Sorteio(7);
    FOndaDaSobrevivencia O1 = GerarOnda(Tipos, 1, 1, Sorteio);
    CONFERIR(O1.Fila.size() == 3 && O1.Chefe.empty() && !O1.ChaNoComeco);
    for (const std::string& T : O1.Fila) CONFERIR(T == "sombra");
    // Tipos só a partir da onda deles; o custo da onda nunca passa do orçamento.
    for (int Onda = 1; Onda <= 40; ++Onda)
    {
        FOndaDaSobrevivencia O = GerarOnda(Tipos, Onda, 3, Sorteio);
        int Gasto = 0;
        for (const std::string& T : O.Fila)
            for (const FTipoDaSobrevivencia& Linha : Tipos)
                if (Linha.Tipo == T) { Gasto += Linha.Custo; CONFERIR(Linha.DesdeAOnda <= Onda && !Linha.Chefe); }
        const int Orcamento = O.Chefe.empty() ? OrcamentoDaOnda(Onda, 3) : OrcamentoDaOnda(Onda, 3) / 2;
        CONFERIR(Gasto <= Orcamento && Gasto > Orcamento - 3);      // sobra menos que o tipo mais caro
        CONFERIR(O.Chefe.empty() == (Onda % OndasPorChefe != 0));
        CONFERIR(O.ChaNoComeco == (Onda > OndasPorChefe && Onda % OndasPorChefe == 1));
    }
    // Rodízio dos chefes e a volta mais forte.
    CONFERIR(GerarOnda(Tipos, 5, 1, Sorteio).Chefe == "mestreSombra");
    CONFERIR(GerarOnda(Tipos, 10, 1, Sorteio).Chefe == "graoPresa");
    CONFERIR(GerarOnda(Tipos, 15, 1, Sorteio).Chefe == "gigante");
    const FOndaDaSobrevivencia O20 = GerarOnda(Tipos, 20, 1, Sorteio);
    CONFERIR(O20.Chefe == "mestreSombra" && O20.VidaDoChefe > 1.f);
    CONFERIR(GerarOnda(Tipos, 5, 1, Sorteio).VidaDoChefe == 1.f);
    // A mesma semente dá a mesma onda.
    FAleatorio A(99), B(99);
    CONFERIR(GerarOnda(Tipos, 12, 2, A).Fila == GerarOnda(Tipos, 12, 2, B).Fila);

    // Nunca mais de MaximoNaTela vivos: o resto espera.
    FOndaDaSobrevivencia Grande;
    for (int i = 0; i < 12; ++i) Grande.Fila.push_back("sombra");
    CONFERIR(QuemEntraAgora(Grande, 0).size() == 8 && Grande.Fila.size() == 4);
    CONFERIR(QuemEntraAgora(Grande, 8).empty());
    CONFERIR(QuemEntraAgora(Grande, 5).size() == 3 && Grande.Fila.size() == 1);
    CONFERIR(QuemEntraAgora(Grande, 0).size() == 1 && Grande.Fila.empty());

    // Andamento: descanso, onda, vencida.
    FSobrevivencia S;
    CONFERIR(AvancarSobrevivencia(S, 1.f, 0, true) == EEventoDaSobrevivencia::Nada);
    CONFERIR(AvancarSobrevivencia(S, DescansoEntreOndas, 0, true) == EEventoDaSobrevivencia::OndaComecou && S.Onda == 1);
    CONFERIR(AvancarSobrevivencia(S, 0.016f, 0, true) == EEventoDaSobrevivencia::Nada);      // o quadro de folga
    CONFERIR(AvancarSobrevivencia(S, 0.016f, 3, true) == EEventoDaSobrevivencia::Nada);
    CONFERIR(AvancarSobrevivencia(S, 0.016f, 0, false) == EEventoDaSobrevivencia::Nada);     // ainda há fila
    CONFERIR(AvancarSobrevivencia(S, 0.016f, 0, true) == EEventoDaSobrevivencia::OndaVencida && S.Vencidas == 1);
    CONFERIR(S.Etapa == EEtapaDaSobrevivencia::Descanso);

    // Recorde e progresso.
    FRecordeDaSobrevivencia R;
    CONFERIR(AnotarSobrevivencia(R, 7, 12000));
    CONFERIR(!AnotarSobrevivencia(R, 5, 9000));
    CONFERIR(AnotarSobrevivencia(R, 6, 15000) && R.Onda == 7 && R.Pontos == 15000);
    FProgresso P;
    P.Sobrevivencia = R;
    const FProgresso Lido = LerProgresso(EscreverProgresso(P));
    CONFERIR(Lido.Sobrevivencia.Onda == 7 && Lido.Sobrevivencia.Pontos == 15000);
    CONFERIR(LerProgresso("sobrevivencia.onda=-3\nsobrevivencia.pontos=abc\n").Sobrevivencia.Onda == 0);
    // A conquista lê a onda do recorde.
    const std::vector<FConquista> Conquistas = LerConquistas(LerArquivo("Data/Conquistas.csv"), Erros);
    FProgresso Dez;
    Dez.Sobrevivencia.Onda = 10;
    const std::vector<std::string> Novas = ConferirConquistasDoProgresso(Conquistas, Dez);
    CONFERIR(std::find(Novas.begin(), Novas.end(), "inabalavel") != Novas.end());
    CONFERIR(Erros.empty());
}

void Acessibilidade()
{
    CasoAtual = "acessibilidade";
    // A paleta de daltonismo separa as quatro cores nos três tipos comuns; a padrão não (verde e vermelho).
    for (EVisaoDeCor Visao : {EVisaoDeCor::Normal, EVisaoDeCor::Protanopia, EVisaoDeCor::Deuteranopia, EVisaoDeCor::Tritanopia})
    {
        CONFERIR(MenorDiferencaDaPaleta(EPaletaDosJogadores::Daltonismo, Visao) >= DiferencaQueSeVe);
    }
    CONFERIR(MenorDiferencaDaPaleta(EPaletaDosJogadores::Padrao, EVisaoDeCor::Normal) >= DiferencaQueSeVe);
    CONFERIR(MenorDiferencaDaPaleta(EPaletaDosJogadores::Padrao, EVisaoDeCor::Deuteranopia) < DiferencaQueSeVe);
    CONFERIR(DiferencaDeCor(SimularVisao(CorDoJogador(EPaletaDosJogadores::Padrao, 2), EVisaoDeCor::Deuteranopia),
                            SimularVisao(CorDoJogador(EPaletaDosJogadores::Padrao, 3), EVisaoDeCor::Deuteranopia)) < DiferencaQueSeVe);
    // A simulação: cinza fica cinza; a visão normal não muda nada.
    const FCor Cinza{0.5f, 0.5f, 0.5f};
    for (EVisaoDeCor Visao : {EVisaoDeCor::Protanopia, EVisaoDeCor::Deuteranopia, EVisaoDeCor::Tritanopia})
    {
        CONFERIR(DiferencaDeCor(SimularVisao(Cinza, Visao), Cinza) < 1.5f);
    }
    CONFERIR(DiferencaDeCor(Cinza, Cinza) == 0.f);
    CONFERIR(std::fabs(DiferencaDeCor({0, 0, 0}, {1, 1, 1}) - 100.f) < 0.5f);
    // Fora de 0 a 3: cinza. Formas distintas para os quatro.
    CONFERIR(CorDoJogador(EPaletaDosJogadores::Padrao, 7).R == 0.5f);
    CONFERIR(FormaDoJogador(0) != FormaDoJogador(1) && FormaDoJogador(1) != FormaDoJogador(2) && FormaDoJogador(2) != FormaDoJogador(3));
    CONFERIR(FormaDoJogador(-1) == FormaDoJogador(3));

    // Tamanho do texto: limitado; NaN volta ao normal.
    CONFERIR(LimitarTamanhoDoTexto(3.f) == MaiorTexto && LimitarTamanhoDoTexto(0.1f) == MenorTexto);
    CONFERIR(LimitarTamanhoDoTexto(1.25f) == 1.25f);
    CONFERIR(LimitarTamanhoDoTexto(std::nanf("")) == 1.f);

    // No progresso: padrão, ida e volta, e texto torto.
    FProgresso P;
    CONFERIR(P.Opcoes.TamanhoDoTexto == 1.f && P.Opcoes.Paleta == EPaletaDosJogadores::Padrao && P.Opcoes.Claroes
             && P.Opcoes.CameraLenta && P.Opcoes.Vibracao == 1.f);
    P.Opcoes.TamanhoDoTexto = 1.25f;
    P.Opcoes.Paleta = EPaletaDosJogadores::Daltonismo;
    P.Opcoes.Claroes = false;
    P.Opcoes.CameraLenta = false;
    P.Opcoes.Vibracao = 0.4f;
    const FOpcoes Lidas = LerProgresso(EscreverProgresso(P)).Opcoes;
    CONFERIR(std::fabs(Lidas.TamanhoDoTexto - 1.25f) < 0.01f && Lidas.Paleta == EPaletaDosJogadores::Daltonismo);
    CONFERIR(!Lidas.Claroes && !Lidas.CameraLenta && std::fabs(Lidas.Vibracao - 0.4f) < 0.01f);
    const FOpcoes Tortas = LerProgresso("tamanhoDoTexto=9\npaleta=arcoiris\nclaroes=talvez\nvibracao=-2\n").Opcoes;
    CONFERIR(Tortas.TamanhoDoTexto == MaiorTexto && Tortas.Paleta == EPaletaDosJogadores::Padrao && Tortas.Claroes && Tortas.Vibracao == 0.f);
    // Apagar o progresso não apaga as opções.
    FProgresso Q;
    Q.Opcoes.Paleta = EPaletaDosJogadores::Daltonismo;
    ApagarProgresso(Q);
    CONFERIR(Q.Opcoes.Paleta == EPaletaDosJogadores::Daltonismo);
}

void DesafiosDeCombo()
{
    CasoAtual = "desafios de combo";
    std::vector<std::string> Erros;
    const std::vector<FDesafio> Todos = LerDesafios(LerArquivo("Data/Desafios.csv"), Erros);
    CONFERIR(Erros.empty());
    CONFERIR(Todos.size() == 16);
    // Todo passo é um evento conhecido ou um golpe do lutador (Golpes.csv ou GolpesDosPoderes.csv).
    std::vector<FGolpe> Golpes = LerGolpes(LerArquivo("Data/Golpes.csv"), Erros);
    const std::vector<FGolpe> DosPoderes = LerGolpes(LerArquivo("Data/GolpesDosPoderes.csv"), Erros);
    Golpes.insert(Golpes.end(), DosPoderes.begin(), DosPoderes.end());
    for (const FDesafio& D : Todos)
    {
        for (const std::string& Passo : D.Passos)
        {
            bool Existe = EhEventoDeDesafio(Passo);
            for (const FGolpe& G : Golpes) Existe = Existe || (G.Lutador == D.Lutador && G.Id == Passo);
            CONFERIR(Existe);
        }
        CONFERIR(D.Dica.size() < 110);
        // O boneco derrubado ou lançado não apanha a tempo: depois de um golpe que derruba ou lança, só vem o especial
        // ou o poder (contam quando saem) ou a finalização (que tem a janela maior).
        for (size_t i = 0; i + 1 < D.Passos.size(); ++i)
        {
            const FGolpe* Este = nullptr;
            const FGolpe* Seguinte = nullptr;
            for (const FGolpe& G : Golpes)
            {
                if (G.Lutador != D.Lutador) continue;
                if (G.Id == D.Passos[i]) Este = &G;
                if (G.Id == D.Passos[i + 1]) Seguinte = &G;
            }
            if (Este && (Este->Derruba || Este->Lanca > 0.f))
            {
                CONFERIR((Seguinte && Seguinte->Chi > 0) || D.Passos[i + 1] == "finalizar");
            }
        }
    }
    const std::vector<FDesafio> DoLong = DesafiosDoLutador(Todos, "long");
    CONFERIR(DoLong.size() == 8 && DoLong[0].Id == "long1" && DoLong[7].Id == "long8");
    CONFERIR((DoLong[2].Passos == std::vector<std::string>{"agarrar", "joelhada", "joelhada", "arremessar"}));

    std::vector<std::string> ErrosRuins;
    const std::vector<FDesafio> Ruins = LerDesafios(
        "Id,Lutador,Ordem,Nome,Passos,Dica\n"
        "a,long,1,A,soco1  soco2 ,\n"
        "a,long,2,Repetido,soco1,\n"
        "b,long,3,Sem passos,,\n"
        "c,,4,Sem lutador,soco1,\n"
        "d,long,x,Ordem ruim,soco1,\n", ErrosRuins);
    CONFERIR(Ruins.size() == 1 && ErrosRuins.size() == 4);
    CONFERIR((Ruins[0].Passos == std::vector<std::string>{"soco1", "soco2"}));

    // Fazendo o desafio: passo a passo, com eco ignorado.
    const FDesafio& Combo = DoLong[1];      // soco1 soco2 chute
    FTreinoDeDesafio T;
    CONFERIR(AvisarAcaoDoDesafio(T, Combo, "soco1") == EResultadoDoDesafio::Avancou && T.Passo == 1);
    CONFERIR(AvisarAcaoDoDesafio(T, Combo, "soco1") == EResultadoDoDesafio::Ignorado && T.Passo == 1);   // eco
    AvancarDesafio(T, 0.2f);
    CONFERIR(AvisarAcaoDoDesafio(T, Combo, "soco2") == EResultadoDoDesafio::Avancou && T.Passo == 2);
    AvancarDesafio(T, 0.4f);
    CONFERIR(AvisarAcaoDoDesafio(T, Combo, "chute") == EResultadoDoDesafio::Completou && T.Passo == 0);
    // Fora da ordem recomeça; se for o primeiro passo, já conta.
    AvisarAcaoDoDesafio(T, Combo, "soco1");
    AvancarDesafio(T, 0.5f);
    CONFERIR(AvisarAcaoDoDesafio(T, Combo, "chute") == EResultadoDoDesafio::Errou && T.Passo == 0);
    AvisarAcaoDoDesafio(T, Combo, "soco1");
    AvancarDesafio(T, 0.5f);
    AvisarAcaoDoDesafio(T, Combo, "soco2");
    AvancarDesafio(T, 0.5f);
    CONFERIR(AvisarAcaoDoDesafio(T, Combo, "soco1") == EResultadoDoDesafio::Errou && T.Passo == 1);
    // Ação solta sem desafio começado: ignorada.
    FTreinoDeDesafio U;
    CONFERIR(AvisarAcaoDoDesafio(U, Combo, "agarrar") == EResultadoDoDesafio::Ignorado);
    // Demorou: recomeça.
    FTreinoDeDesafio V;
    AvisarAcaoDoDesafio(V, Combo, "soco1");
    CONFERIR(!AvancarDesafio(V, JanelaEntrePassos - 0.1f));
    CONFERIR(AvancarDesafio(V, 0.2f) && V.Passo == 0);
    CONFERIR(!AvancarDesafio(V, 5.f));                   // parado, não "recomeça" de novo
    // Desafio de um passo só.
    FDesafio Um;
    Um.Passos = {"chuteAereo"};
    FTreinoDeDesafio W;
    CONFERIR(AvisarAcaoDoDesafio(W, Um, "soco1") == EResultadoDoDesafio::Ignorado);
    CONFERIR(AvisarAcaoDoDesafio(W, Um, "chuteAereo") == EResultadoDoDesafio::Completou);
    // No jogo empacotado a ação vem de um FName com a caixa do primeiro registro ("Chute", "Especial").
    FTreinoDeDesafio X;
    CONFERIR(AvisarAcaoDoDesafio(X, Combo, "Soco1") == EResultadoDoDesafio::Avancou);
    AvancarDesafio(X, 0.1f);
    CONFERIR(AvisarAcaoDoDesafio(X, Combo, "SOCO1") == EResultadoDoDesafio::Ignorado);     // eco, mesmo sem caixa
    AvancarDesafio(X, 0.3f);
    CONFERIR(AvisarAcaoDoDesafio(X, Combo, "soco2") == EResultadoDoDesafio::Avancou);
    AvancarDesafio(X, 0.4f);
    CONFERIR(AvisarAcaoDoDesafio(X, Combo, "Chute") == EResultadoDoDesafio::Completou);
    CONFERIR(EhEventoDeDesafio("Finalizar") && !EhEventoDeDesafio("chute"));
    // Antes de "finalizar" a janela é maior: o boneco ainda cai, levanta e fica tonto.
    const FDesafio& Completo = DoLong[7];   // soco1 soco2 soco3 especial finalizar
    CONFERIR(Completo.Passos.back() == "finalizar");
    CONFERIR(JanelaDoPasso(Completo, 0) == JanelaEntrePassos && JanelaDoPasso(Completo, 4) == JanelaAteFinalizar);
    FTreinoDeDesafio Y;
    for (size_t i = 0; i + 1 < Completo.Passos.size(); ++i)
    {
        CONFERIR(AvisarAcaoDoDesafio(Y, Completo, Completo.Passos[i]) == EResultadoDoDesafio::Avancou);
        CONFERIR(!AvancarDesafio(Y, 0.4f));
    }
    CONFERIR(Y.Passo == 4 && Y.Janela == JanelaAteFinalizar);
    CONFERIR(!AvancarDesafio(Y, JanelaEntrePassos + 1.f));
    CONFERIR(AvisarAcaoDoDesafio(Y, Completo, "Finalizar") == EResultadoDoDesafio::Completou && Y.Janela == JanelaEntrePassos);
    FTreinoDeDesafio Z;
    for (size_t i = 0; i + 1 < Completo.Passos.size(); ++i) AvisarAcaoDoDesafio(Z, Completo, Completo.Passos[i]);
    CONFERIR(AvancarDesafio(Z, JanelaAteFinalizar + 0.1f) && Z.Passo == 0 && Z.Janela == JanelaEntrePassos);

    // Progresso: próximo desafio, marcar, ida e volta, conquista.
    FDesafiosFeitos Feitos;
    CONFERIR(ProximoDesafio(DoLong, Feitos) == 0);
    CONFERIR(MarcarDesafio(Feitos, "long1") && !MarcarDesafio(Feitos, "long1") && !MarcarDesafio(Feitos, ""));
    CONFERIR(ProximoDesafio(DoLong, Feitos) == 1);
    FProgresso P;
    P.Desafios = Feitos;
    CONFERIR(LerProgresso(EscreverProgresso(P)).Desafios.Ids == Feitos.Ids);
    CONFERIR(LerProgresso("desafio.long3=nao\n").Desafios.Ids.empty());
    FProgresso Todo;
    for (const FDesafio& D : Todos) MarcarDesafio(Todo.Desafios, D.Id);
    CONFERIR(ProximoDesafio(DoLong, Todo.Desafios) == -1);
    const std::vector<FConquista> Conquistas = LerConquistas(LerArquivo("Data/Conquistas.csv"), Erros);
    const std::vector<std::string> Novas = ConferirConquistasDoProgresso(Conquistas, Todo);
    CONFERIR(std::find(Novas.begin(), Novas.end(), "mestreDoTreino") != Novas.end());
    CONFERIR(Erros.empty());
}

void ModoAprendiz()
{
    CasoAtual = "modo aprendiz";
    // Só quem entrou e não confirmou alterna; quem não entrou não é aprendiz.
    FEscolha E;
    AlternarAprendiz(E, 1);
    CONFERIR(EhAprendiz(E, 1));
    AlternarAprendiz(E, 2);
    CONFERIR(!EhAprendiz(E, 2));
    EntrarJogador(E, 2);
    AlternarAprendiz(E, 2);
    ConfirmarMonge(E, 2);
    AlternarAprendiz(E, 2);                              // confirmado: não muda
    CONFERIR(EhAprendiz(E, 2));
    AlternarAprendiz(E, 1);
    CONFERIR(!EhAprendiz(E, 1));
    AlternarAprendiz(E, 0);
    AlternarAprendiz(E, 9);
    CONFERIR(!EhAprendiz(E, 0) && !EhAprendiz(E, 9));
    VoltarNaEscolha(E, 2);
    VoltarNaEscolha(E, 2);                               // saiu
    CONFERIR(!EhAprendiz(E, 2));
    EntrarJogador(E, 2);                                 // quem entra de novo (ou no meio da fase) entra sem o modo
    CONFERIR(!EhAprendiz(E, 2) && !E.Aprendiz[1]);

    // A ajuda: o aprendiz apanha menos; a dificuldade do jogo continua valendo para ele.
    const FAjudaDoAprendiz Normal = AjudaDoAprendiz(false), Ajuda = AjudaDoAprendiz(true);
    CONFERIR(Normal.DanoRecebido == 1.f && Normal.ChiExtraPorAcerto == 0 && Normal.FolgaDaEsquiva == 0.f);
    CONFERIR(Ajuda.DanoRecebido < 1.f && Ajuda.ChiExtraPorAcerto > 0 && Ajuda.FolgaDaEsquiva > 0.f);
    const FDificuldade Dificil = FDificuldade::Dificil();
    CONFERIR(DificuldadeDoMonge(Dificil, false).Dano == Dificil.Dano);
    CONFERIR(std::fabs(DificuldadeDoMonge(Dificil, true).Dano - Dificil.Dano * Ajuda.DanoRecebido) < 1e-5f);
    CONFERIR(DificuldadeDoMonge(Dificil, true).Vida == Dificil.Vida);
    // No acerto: o inimigo tira menos do aprendiz; o golpe do aprendiz no inimigo não muda.
    FAcertoEntrada Golpe;
    Golpe.Dano = 20.f;
    Golpe.LadoDaOrigem = ELado::Inimigo;
    FAlvo Monge;
    Monge.Vida = 100.f;
    Monge.Lado = ELado::Jogador;
    const float SemAjuda = ResolverAcerto(Golpe, Monge, FDificuldade::Normal()).DanoAplicado;
    const float ComAjuda = ResolverAcerto(Golpe, Monge, DificuldadeDoMonge(FDificuldade::Normal(), true)).DanoAplicado;
    CONFERIR(ComAjuda < SemAjuda && ComAjuda > 0.f);

    // A esquiva: um golpe logo depois da invulnerabilidade normal ainda é a perfeita do aprendiz.
    FEsquiva Esq;
    ComecarEsquiva(Esq);
    AvancarEsquiva(Esq, InvulneravelAte + 0.05f);
    FCombo Combo;
    bool Perfeita = false;
    CONFERIR(!EsquivouGolpe(Esq, Combo, Perfeita));
    CONFERIR(EsquivouGolpe(Esq, Combo, Perfeita, Ajuda.FolgaDaEsquiva) && Perfeita);
    CONFERIR(!EstaInvulneravel(Esq, -1.f));              // folga negativa não encurta
}

void TempoEMedalhas()
{
    CasoAtual = "tempo e medalhas por fase";
    std::vector<std::string> Erros;
    const std::vector<FMetaDaFase> Metas = LerMedalhas(LerArquivo("Data/Medalhas.csv"), Erros);
    CONFERIR(Erros.empty());
    CONFERIR(Metas.size() == 4);
    // Toda fase da história tem meta (Fases.csv tem as fases 1 a 4).
    for (int F = 1; F <= 4; ++F) CONFERIR(AcharMeta(Metas, F) != nullptr);
    CONFERIR(AcharMeta(Metas, 10) == nullptr);

    const FMetaDaFase& Um = *AcharMeta(Metas, 1);
    CONFERIR(MedalhaDoTempo(Um, 0.f) == EMedalha::Nenhuma);
    CONFERIR(MedalhaDoTempo(Um, 200.f) == EMedalha::Ouro);
    CONFERIR(MedalhaDoTempo(Um, 240.f) == EMedalha::Ouro);
    CONFERIR(MedalhaDoTempo(Um, 240.5f) == EMedalha::Prata);
    CONFERIR(MedalhaDoTempo(Um, 400.f) == EMedalha::Bronze);
    CONFERIR(MedalhaDoTempo(Um, 481.f) == EMedalha::Nenhuma);

    std::vector<std::string> ErrosRuins;
    const std::vector<FMetaDaFase> Ruins = LerMedalhas(
        "Fase,Ouro,Prata,Bronze\n"
        "1,100,200,300\n"
        "1,100,200,300\n"
        "2,300,200,100\n"
        "3,0,10,20\n"
        "4,x,10,20\n", ErrosRuins);
    CONFERIR(Ruins.size() == 1 && ErrosRuins.size() == 4);

    // Anotando: primeira vez é recorde; mais lento não troca o tempo, mas guarda os pontos maiores.
    FRecordesDasFases R;
    FFaseAnotada A = AnotarFase(R, Metas, 1, 400.f, 5000);
    CONFERIR(A.Medalha == EMedalha::Bronze && A.TempoNovo && A.MedalhaNova);
    A = AnotarFase(R, Metas, 1, 450.f, 9000);
    CONFERIR(A.Medalha == EMedalha::Bronze && !A.TempoNovo && !A.MedalhaNova);
    CONFERIR(RecordeDaFase(R, 1)->MelhorTempo == 400.f && RecordeDaFase(R, 1)->MelhorPontos == 9000);
    A = AnotarFase(R, Metas, 1, 230.f, 100);
    CONFERIR(A.Medalha == EMedalha::Ouro && A.TempoNovo && A.MedalhaNova);
    A = AnotarFase(R, Metas, 1, 300.f, 100);      // prata depois de ouro: a medalha guardada fica ouro
    CONFERIR(A.Medalha == EMedalha::Prata && !A.MedalhaNova && RecordeDaFase(R, 1)->Medalha == EMedalha::Ouro);
    CONFERIR(AnotarFase(R, Metas, 2, 0.f, 10).Medalha == EMedalha::Nenhuma && RecordeDaFase(R, 2) == nullptr);
    A = AnotarFase(R, Metas, 10, 99.f, 10);       // sem meta: anota o tempo, sem medalha
    CONFERIR(A.Medalha == EMedalha::Nenhuma && A.TempoNovo && RecordeDaFase(R, 10)->MelhorTempo == 99.f);
    CONFERIR(MedalhasDe(R, EMedalha::Ouro) == 1);
    // A tabela mudou: o melhor tempo guardado sobe de medalha se a meta afrouxou; meta apertada não tira nada.
    FRecordesDasFases Antigos;
    AnotarFase(Antigos, Metas, 2, Metas[1].Ouro + 5.f, 10);      // prata pelas metas de agora
    CONFERIR(RecordeDaFase(Antigos, 2)->Medalha == EMedalha::Prata);
    CONFERIR(!SubirMedalhasPelasMetas(Antigos, Metas));
    std::vector<FMetaDaFase> Afrouxadas = Metas;
    Afrouxadas[1].Ouro += 10.f;
    CONFERIR(SubirMedalhasPelasMetas(Antigos, Afrouxadas) && RecordeDaFase(Antigos, 2)->Medalha == EMedalha::Ouro);
    std::vector<FMetaDaFase> Apertadas = Metas;
    Apertadas[1].Ouro = 1.f;
    CONFERIR(!SubirMedalhasPelasMetas(Antigos, Apertadas) && RecordeDaFase(Antigos, 2)->Medalha == EMedalha::Ouro);

    // No progresso: escreve e lê de volta; linhas tortas não estragam.
    FProgresso P;
    P.RecordesDasFases = R;
    const FProgresso Lido = LerProgresso(EscreverProgresso(P));
    const FRecordeDaFase* L1 = RecordeDaFase(Lido.RecordesDasFases, 1);
    CONFERIR(L1 && L1->MelhorTempo > 229.9f && L1->MelhorTempo < 230.1f && L1->MelhorPontos == 9000 && L1->Medalha == EMedalha::Ouro);
    CONFERIR(RecordeDaFase(Lido.RecordesDasFases, 10) != nullptr);
    const FProgresso Torto = LerProgresso("recordeDaFase.x.tempo=3\nrecordeDaFase.2.tempo=-4\nrecordeDaFase.3.medalha=diamante\nrecordeDaFase.4\n");
    CONFERIR(MedalhasDe(Torto.RecordesDasFases, EMedalha::Ouro) == 0);
    for (const FRecordeDaFase& F : Torto.RecordesDasFases.Fases) CONFERIR(F.MelhorTempo == 0.f);

    // Ouro nas quatro dá a conquista.
    FProgresso Todo;
    for (int F = 1; F <= 4; ++F) AnotarFase(Todo.RecordesDasFases, Metas, F, 10.f, 1);
    const std::vector<FConquista> Conquistas = LerConquistas(LerArquivo("Data/Conquistas.csv"), Erros);
    const std::vector<std::string> Novas = ConferirConquistasDoProgresso(Conquistas, Todo);
    bool Ganhou = false;
    for (const std::string& N : Novas) Ganhou = Ganhou || N == "ouroEmTudo";
    CONFERIR(Ganhou);
}

void InimigosDeElite()
{
    CasoAtual = "inimigos de elite";
    std::vector<std::string> Erros;
    const std::vector<FElite> Elites = LerElites(LerArquivo("Data/Elites.csv"), Erros);
    CONFERIR(Erros.empty());
    CONFERIR(Elites.size() == 4);
    const FElite* Veterano = AcharElite(Elites, "veterano");
    CONFERIR(Veterano && Veterano->Cor.R > 0.78f && Veterano->Cor.R < 0.79f && Veterano->FaseMinima == 1);
    CONFERIR(AcharElite(Elites, "couracado") && AcharElite(Elites, "couracado")->Armadura);

    FCor Cor;
    CONFERIR(LerCorHex("#FF0080", Cor) && Cor.R == 1.f && Cor.G == 0.f && Cor.B > 0.5f && Cor.B < 0.51f);
    CONFERIR(!LerCorHex("FF00", Cor) && !LerCorHex("GG0000", Cor));

    std::vector<std::string> ErrosRuins;
    const std::vector<FElite> Ruins = LerElites(
        "Id,Nome,Vida,Dano,Velocidade,Pontos,Armadura,Cor,FaseMinima,Peso\n"
        "a,A,1,1,1,1,False,FFFFFF,1,1\n"
        "a,Repetida,1,1,1,1,False,FFFFFF,1,1\n"
        "b,B,9,1,1,1,False,FFFFFF,1,1\n"
        "c,C,1,1,1,1,False,azul,1,1\n"
        "d,D,1,1,1,1,False,FFFFFF,1,0\n"
        "e,,1,1,1,1,False,FFFFFF,1,1\n"
        "f,F,1,1,1,1,False,FFFFFF,0,1\n", ErrosRuins);
    CONFERIR(Ruins.size() == 1 && ErrosRuins.size() == 6);

    // A chance: nunca no treino, nem nas duas primeiras ondas da fase 1; cresce; tem teto.
    CONFERIR(ChanceDeElite(0, 5, 2) == 0.f);
    CONFERIR(ChanceDeElite(1, 0, 1) == 0.f && ChanceDeElite(1, 1, 2) == 0.f);
    CONFERIR(ChanceDeElite(1, 2, 1) > 0.f);
    CONFERIR(ChanceDeElite(3, 2, 1) > ChanceDeElite(2, 2, 1));
    CONFERIR(ChanceDeElite(2, 3, 2) > ChanceDeElite(2, 3, 1) && ChanceDeElite(2, 3, 1) > ChanceDeElite(2, 3, 0));
    CONFERIR(ChanceDeElite(4, 30, 2) == ChanceMaximaDeElite);
    CONFERIR(ChanceDeEliteNaSobrevivencia(2, 2) == 0.f && ChanceDeEliteNaSobrevivencia(5, 1) > 0.f);
    CONFERIR(ChanceDeEliteNaSobrevivencia(100, 1) == ChanceMaximaDeElite);

    // O sorteio: com chance 1, no máximo duas por onda; respeita a fase mínima.
    FAleatorio Aleatorio(7u);
    const std::vector<std::string> Certas = SortearElites(Elites, 6, 1, 1.f, Aleatorio);
    CONFERIR(Certas.size() == 6);
    int Marcadas = 0;
    for (const std::string& E : Certas)
    {
        Marcadas += E.empty() ? 0 : 1;
        CONFERIR(E.empty() || E == "veterano" || E == "veloz");     // na fase 1 só as de fase mínima 1
    }
    CONFERIR(Marcadas == MaximoDeElitesPorOnda);
    const std::vector<std::string> Nenhuma = SortearElites(Elites, 6, 4, 0.f, Aleatorio);
    for (const std::string& E : Nenhuma) CONFERIR(E.empty());
    CONFERIR(SortearElites({}, 3, 4, 1.f, Aleatorio) == std::vector<std::string>(3));
    // Em muitas ondas da fase 4, todas as elites aparecem e a de peso maior aparece mais.
    int Contas[4] = { 0, 0, 0, 0 };
    for (int i = 0; i < 2000; ++i)
    {
        for (const std::string& E : SortearElites(Elites, 1, 4, 1.f, Aleatorio))
        {
            for (size_t k = 0; k < Elites.size(); ++k) Contas[k] += E == Elites[k].Id ? 1 : 0;
        }
    }
    CONFERIR(Contas[0] > Contas[1] && Contas[1] > Contas[3] && Contas[2] > Contas[3] && Contas[3] > 0);

    // Aplicando: vida, velocidade, pontos, armadura.
    const std::vector<FLutador> Lutadores = LerLutadores(LerArquivo("Data/Lutadores.csv"), Erros);
    const FLutador* Sombra = AcharLutador(Lutadores, "sombra");
    CONFERIR(Sombra != nullptr);
    if (Sombra)
    {
        const FLutador Veterana = AplicarElite(*Sombra, *Veterano);
        CONFERIR(Veterana.Vida == 51.f && Veterana.Pontos == 200 && !Veterana.Armadura && Veterana.Velocidade == Sombra->Velocidade);
        const FLutador Couracada = AplicarElite(*Sombra, *AcharElite(Elites, "couracado"));
        CONFERIR(Couracada.Armadura && Couracada.Velocidade < Sombra->Velocidade);
    }

    // A conquista.
    const std::vector<FConquista> Conquistas = LerConquistas(LerArquivo("Data/Conquistas.csv"), Erros);
    bool Tem = false;
    for (const FConquista& C : Conquistas) Tem = Tem || (C.Id == "cacadorDeElites" && C.Medida == "elites" && C.Meta == 25);
    CONFERIR(Tem);
}

void TrocarBotoes()
{
    CasoAtual = "trocar os botões";
    // O padrão, como a ponte leria dos mapas do jogo.
    FTeclas Padroes;
    const char* DoControle[NumeroDeBotoes] = { "Gamepad_FaceButton_Left", "Gamepad_FaceButton_Top", "Gamepad_FaceButton_Right",
        "Gamepad_RightTrigger", "Gamepad_FaceButton_Bottom", "Gamepad_RightShoulder", "Gamepad_LeftTrigger" };
    const char* DasSetas[NumeroDeBotoes] = { "Z", "X", "C", "V", "SpaceBar", "B", "N" };
    const char* DoWasd[NumeroDeBotoes] = { "F", "G", "H", "R", "T", "Y", "U" };
    for (int b = 0; b < NumeroDeBotoes; ++b)
    {
        Padroes.Perfis[static_cast<int>(EPerfilDeTeclas::Controle)].Tecla[b] = DoControle[b];
        Padroes.Perfis[static_cast<int>(EPerfilDeTeclas::Teclado)].Tecla[b] = DasSetas[b];
        Padroes.Perfis[static_cast<int>(EPerfilDeTeclas::Setas)].Tecla[b] = DasSetas[b];
        Padroes.Perfis[static_cast<int>(EPerfilDeTeclas::Wasd)].Tecla[b] = DoWasd[b];
    }

    EBotaoDoJogo Botao;
    EPerfilDeTeclas Perfil;
    CONFERIR(LerBotao("furia", Botao) && Botao == EBotaoDoJogo::Furia && !LerBotao("voar", Botao));
    CONFERIR(LerPerfil("wasd", Perfil) && Perfil == EPerfilDeTeclas::Wasd && std::string(NomeDoPerfil(Perfil)) == "wasd");
    CONFERIR(std::string(NomeDoBotao(EBotaoDoJogo::Agarrar)) == "agarrar");

    // O que serve onde.
    CONFERIR(TeclaServeNoPerfil(EPerfilDeTeclas::Controle, "Gamepad_LeftShoulder"));
    CONFERIR(!TeclaServeNoPerfil(EPerfilDeTeclas::Controle, "Z"));
    CONFERIR(!TeclaServeNoPerfil(EPerfilDeTeclas::Teclado, "Gamepad_LeftShoulder"));
    CONFERIR(!TeclaServeNoPerfil(EPerfilDeTeclas::Controle, "Gamepad_DPad_Up"));      // direcional
    CONFERIR(!TeclaServeNoPerfil(EPerfilDeTeclas::Controle, "Gamepad_Special_Right")); // pausa
    CONFERIR(!TeclaServeNoPerfil(EPerfilDeTeclas::Teclado, "Escape") && !TeclaServeNoPerfil(EPerfilDeTeclas::Setas, "Up"));
    CONFERIR(!TeclaServeNoPerfil(EPerfilDeTeclas::Wasd, "W") && !TeclaServeNoPerfil(EPerfilDeTeclas::Teclado, "LeftMouseButton"));
    CONFERIR(!TeclaServeNoPerfil(EPerfilDeTeclas::Teclado, ""));
    CONFERIR(TeclaServeNoPerfil(EPerfilDeTeclas::Teclado, "LeftShift"));
    CONFERIR(!TeclaServeNoPerfil(EPerfilDeTeclas::Teclado, "M") && !TeclaServeNoPerfil(EPerfilDeTeclas::Setas, "M"));   // mudo

    FTeclas T;
    CONFERIR(TeclaEfetiva(T, Padroes, EPerfilDeTeclas::Controle, EBotaoDoJogo::Soco) == "Gamepad_FaceButton_Left");
    // Trocar para uma tecla livre.
    CONFERIR(TrocarTecla(T, Padroes, EPerfilDeTeclas::Controle, EBotaoDoJogo::Furia, "Gamepad_LeftShoulder") == EResultadoDaTroca::Trocou);
    CONFERIR(TeclaEfetiva(T, Padroes, EPerfilDeTeclas::Controle, EBotaoDoJogo::Furia) == "Gamepad_LeftShoulder");
    CONFERIR(TeclaEfetiva(T, Padroes, EPerfilDeTeclas::Controle, EBotaoDoJogo::Soco) == "Gamepad_FaceButton_Left");
    // Para uma tecla de outro botão: os dois permutam.
    CONFERIR(TrocarTecla(T, Padroes, EPerfilDeTeclas::Controle, EBotaoDoJogo::Soco, "Gamepad_FaceButton_Bottom") == EResultadoDaTroca::Permutou);
    CONFERIR(TeclaEfetiva(T, Padroes, EPerfilDeTeclas::Controle, EBotaoDoJogo::Soco) == "Gamepad_FaceButton_Bottom");
    CONFERIR(TeclaEfetiva(T, Padroes, EPerfilDeTeclas::Controle, EBotaoDoJogo::Pular) == "Gamepad_FaceButton_Left");
    CONFERIR(TrocarTecla(T, Padroes, EPerfilDeTeclas::Controle, EBotaoDoJogo::Soco, "Gamepad_FaceButton_Bottom") == EResultadoDaTroca::Igual);
    CONFERIR(TrocarTecla(T, Padroes, EPerfilDeTeclas::Controle, EBotaoDoJogo::Soco, "Z") == EResultadoDaTroca::NaoServe);
    // Os outros perfis não mudaram.
    CONFERIR(!T.Perfis[static_cast<int>(EPerfilDeTeclas::Teclado)].Mudado);
    // Teclado dividido: as setas não pegam tecla do WASD, nem o contrário.
    CONFERIR(TrocarTecla(T, Padroes, EPerfilDeTeclas::Setas, EBotaoDoJogo::Soco, "F") == EResultadoDaTroca::DoOutroLado);
    CONFERIR(TrocarTecla(T, Padroes, EPerfilDeTeclas::Wasd, EBotaoDoJogo::Soco, "Z") == EResultadoDaTroca::DoOutroLado);
    CONFERIR(TrocarTecla(T, Padroes, EPerfilDeTeclas::Wasd, EBotaoDoJogo::Soco, "J") == EResultadoDaTroca::Trocou);
    CONFERIR(TrocarTecla(T, Padroes, EPerfilDeTeclas::Setas, EBotaoDoJogo::Soco, "F") == EResultadoDaTroca::Trocou);   // o F ficou livre
    // A mesma tecla num perfil ainda no padrão: nada muda (o "voltar ao padrão" não acende à toa).
    FTeclas Intacto;
    CONFERIR(TrocarTecla(Intacto, Padroes, EPerfilDeTeclas::Controle, EBotaoDoJogo::Soco, "Gamepad_FaceButton_Left") == EResultadoDaTroca::Igual);
    CONFERIR(!Intacto.Perfis[static_cast<int>(EPerfilDeTeclas::Controle)].Mudado);
    // O gatilho analógico do mapa vira o botão do gatilho (para a troca achar a permuta).
    CONFERIR(TeclaComoBotao("Gamepad_RightTriggerAxis") == "Gamepad_RightTrigger");
    CONFERIR(TeclaComoBotao("Gamepad_LeftTriggerAxis") == "Gamepad_LeftTrigger" && TeclaComoBotao("Z") == "Z");
    // As fixas (andar, provocar, mudo...) não entram na troca; no teclado dividido, nem as do outro lado.
    FTeclasFixas Fixas;
    Fixas.Perfis[static_cast<int>(EPerfilDeTeclas::Teclado)].Ocupadas = {"M"};
    Fixas.Perfis[static_cast<int>(EPerfilDeTeclas::Teclado)].Provocar = {"T"};
    Fixas.Perfis[static_cast<int>(EPerfilDeTeclas::Setas)].Provocar = {"T"};
    Fixas.Perfis[static_cast<int>(EPerfilDeTeclas::Wasd)].Provocar = {"G"};
    CONFERIR(ConferirTeclaFixa(Fixas, EPerfilDeTeclas::Teclado, "M") == EResultadoDaTroca::NaoServe);
    CONFERIR(ConferirTeclaFixa(Fixas, EPerfilDeTeclas::Teclado, "T") == EResultadoDaTroca::NaoServe);
    CONFERIR(ConferirTeclaFixa(Fixas, EPerfilDeTeclas::Teclado, "K") == EResultadoDaTroca::Trocou);
    CONFERIR(ConferirTeclaFixa(Fixas, EPerfilDeTeclas::Setas, "T") == EResultadoDaTroca::NaoServe);
    CONFERIR(ConferirTeclaFixa(Fixas, EPerfilDeTeclas::Setas, "G") == EResultadoDaTroca::DoOutroLado);
    CONFERIR(ConferirTeclaFixa(Fixas, EPerfilDeTeclas::Wasd, "T") == EResultadoDaTroca::DoOutroLado);
    CONFERIR(ConferirTeclaFixa(Fixas, EPerfilDeTeclas::Controle, "G") == EResultadoDaTroca::Trocou);
    // Nenhum botão fica sem tecla e nenhuma tecla em dois botões.
    for (int p = 0; p < NumeroDePerfis; ++p)
    {
        for (int b = 0; b < NumeroDeBotoes; ++b)
        {
            const std::string& Esta = TeclaEfetiva(T, Padroes, static_cast<EPerfilDeTeclas>(p), static_cast<EBotaoDoJogo>(b));
            CONFERIR(!Esta.empty());
            for (int c = b + 1; c < NumeroDeBotoes; ++c)
                CONFERIR(Esta != TeclaEfetiva(T, Padroes, static_cast<EPerfilDeTeclas>(p), static_cast<EBotaoDoJogo>(c)));
        }
    }

    // No progresso: só os perfis mudados; tortos não entram; perfil com botão faltando usa o padrão nele.
    FProgresso P;
    P.Teclas = T;
    const std::string Texto = EscreverProgresso(P);
    CONFERIR(Texto.find("tecla.controle.soco=Gamepad_FaceButton_Bottom") != std::string::npos);
    CONFERIR(Texto.find("tecla.teclado.") == std::string::npos);
    const FProgresso Lido = LerProgresso(Texto);
    for (int p = 0; p < NumeroDePerfis; ++p)
        for (int b = 0; b < NumeroDeBotoes; ++b)
            CONFERIR(TeclaEfetiva(Lido.Teclas, Padroes, static_cast<EPerfilDeTeclas>(p), static_cast<EBotaoDoJogo>(b))
                == TeclaEfetiva(T, Padroes, static_cast<EPerfilDeTeclas>(p), static_cast<EBotaoDoJogo>(b)));
    const FProgresso Torto = LerProgresso("tecla.controle.soco=Z\ntecla.voar.soco=K\ntecla.teclado.voar=K\ntecla.teclado.chute=K\n");
    CONFERIR(!Torto.Teclas.Perfis[static_cast<int>(EPerfilDeTeclas::Controle)].Mudado);
    CONFERIR(TeclaEfetiva(Torto.Teclas, Padroes, EPerfilDeTeclas::Teclado, EBotaoDoJogo::Chute) == "K");
    CONFERIR(TeclaEfetiva(Torto.Teclas, Padroes, EPerfilDeTeclas::Teclado, EBotaoDoJogo::Soco) == "Z");

    VoltarAoPadrao(T, EPerfilDeTeclas::Controle);
    CONFERIR(TeclaEfetiva(T, Padroes, EPerfilDeTeclas::Controle, EBotaoDoJogo::Soco) == "Gamepad_FaceButton_Left");
}

void TrajesDosMonges()
{
    CasoAtual = "trajes dos monges";
    std::vector<std::string> Erros;
    const std::vector<FTraje> Trajes = LerTrajes(LerArquivo("Data/Trajes.csv"), Erros);
    CONFERIR(Erros.empty());
    CONFERIR(Trajes.size() == 14);
    // Toda conquista pedida existe.
    const std::vector<FConquista> Conquistas = LerConquistas(LerArquivo("Data/Conquistas.csv"), Erros);
    for (const FTraje& T : Trajes)
    {
        bool Existe = T.Conquista.empty();
        for (const FConquista& C : Conquistas) Existe = Existe || C.Id == T.Conquista;
        CONFERIR(Existe);
        CONFERIR(T.Monge == "long" || T.Monge == "shen");
        CONFERIR(T.Descricao.size() < 80);
    }
    const std::vector<FTraje> DoLong = TrajesDoMonge(Trajes, "long");
    CONFERIR(DoLong.size() == 7 && DoLong[0].Id == "longTemplo" && DoLong[6].Id == "longOuro");

    std::vector<std::string> ErrosRuins;
    const std::vector<FTraje> Ruins = LerTrajes(
        "Id,Monge,Ordem,Nome,Descricao,Conquista\n"
        "a,long,1,A,,\n"
        "a,long,2,Repetido,,x\n"
        "b,long,1,Ordem repetida,,\n"
        "c,long,0,Ordem zero,,\n"
        "d,long,x,Ordem ruim,,\n"
        "e,shen,1,Padrao com conquista,,x\n"
        "f,,2,Sem monge,,\n"
        "g,shen,2,Sem padrao,,x\n", ErrosRuins);
    CONFERIR(Ruins.size() == 2 && ErrosRuins.size() == 7);     // a e g entram; o shen fica sem padrão (mais um erro)

    // Na escolha: só passa pelos liberados; trocar de monge volta ao padrão.
    std::vector<std::string> Ganhas = { "oTemploResiste", "maoAberta" };
    CONFERIR(TrajesLiberados(Trajes, "long", Ganhas) == 3 && TrajesLiberados(Trajes, "shen", Ganhas) == 2);
    FEscolha E;
    CONFERIR(TrajeDoJogador(E, 1, Trajes)->Id == "longTemplo");
    MudarTraje(E, 1, 1, Trajes, Ganhas);
    CONFERIR(TrajeDoJogador(E, 1, Trajes)->Id == "longDragao");
    MudarTraje(E, 1, 1, Trajes, Ganhas);
    CONFERIR(TrajeDoJogador(E, 1, Trajes)->Id == "longBranco");
    MudarTraje(E, 1, 1, Trajes, Ganhas);
    CONFERIR(TrajeDoJogador(E, 1, Trajes)->Id == "longTemplo");     // deu a volta
    MudarTraje(E, 1, -1, Trajes, Ganhas);
    CONFERIR(TrajeDoJogador(E, 1, Trajes)->Id == "longBranco");
    MudarMonge(E, 1, 1);
    CONFERIR(TrajeDoJogador(E, 1, Trajes)->Id == "shenMontanha");
    // Sem nada ganho: fica no padrão.
    MudarTraje(E, 1, 1, Trajes, {});
    CONFERIR(TrajeDoJogador(E, 1, Trajes)->Id == "shenMontanha");
    // Quem não entrou não tem traje; quem confirmou não muda.
    CONFERIR(TrajeDoJogador(E, 2, Trajes) == nullptr);
    EntrarJogador(E, 2);
    CONFERIR(TrajeDoJogador(E, 2, Trajes) != nullptr);
    ConfirmarMonge(E, 1);
    MudarTraje(E, 1, 1, Trajes, Ganhas);
    CONFERIR(TrajeDoJogador(E, 1, Trajes)->Id == "shenMontanha");
    // Índice torto cai no padrão.
    E.Traje[1] = 99;
    CONFERIR(TrajeDoJogador(E, 2, Trajes) && TrajeDoJogador(E, 2, Trajes)->Ordem == 1);
}

void PlacarLocal()
{
    CasoAtual = "placar local";
    FPlacar P;
    auto Linha = [](const char* Ini, long long Pontos) {
        FLinhaDoPlacar L;
        L.Iniciais = Ini;
        L.Pontos = Pontos;
        L.Alcance = 2;
        L.Jogadores = 2;
        L.Monges = "long+shen";
        return L;
    };
    CONFERIR(PosicaoNoPlacar(P, EModoDoPlacar::Historia, 0) == -1);
    CONFERIR(InserirNoPlacar(P, EModoDoPlacar::Historia, Linha("AAA", 500)) == 0);
    CONFERIR(InserirNoPlacar(P, EModoDoPlacar::Historia, Linha("BBB", 900)) == 0);
    CONFERIR(InserirNoPlacar(P, EModoDoPlacar::Historia, Linha("CCC", 500)) == 2);     // empate: quem chegou antes fica na frente
    CONFERIR(P.Linhas[0][1].Iniciais == "AAA" && P.Linhas[0][2].Iniciais == "CCC");
    CONFERIR(P.Linhas[1].empty());     // a Sobrevivência é outro placar
    for (int i = 0; i < 20; ++i) InserirNoPlacar(P, EModoDoPlacar::Historia, Linha("DDD", 1000 + i));
    CONFERIR(static_cast<int>(P.Linhas[0].size()) == TamanhoDoPlacar);
    CONFERIR(P.Linhas[0][0].Pontos == 1019 && P.Linhas[0][9].Pontos == 1010);
    CONFERIR(PosicaoNoPlacar(P, EModoDoPlacar::Historia, 1010) == -1);    // empatar com o décimo não entra
    CONFERIR(PosicaoNoPlacar(P, EModoDoPlacar::Historia, 1011) == 9);
    CONFERIR(InserirNoPlacar(P, EModoDoPlacar::Historia, Linha("EEE", 5)) == -1);

    // As iniciais.
    CONFERIR(IniciaisValidas("AB9") && !IniciaisValidas("ab9") && !IniciaisValidas("AB") && !IniciaisValidas("A B"));
    FEditorDeIniciais E = ComecarIniciais("XYZ");
    CONFERIR(E.Letras == "XYZ" && E.Cursor == 0);
    CONFERIR(ComecarIniciais("??").Letras == "AAA");
    MudarLetra(E, 1);
    CONFERIR(E.Letras == "YYZ");
    MudarLetra(E, 1); MudarLetra(E, 1);
    CONFERIR(E.Letras == "0YZ");       // depois do Z, os números
    MudarLetra(E, -1);
    CONFERIR(E.Letras == "ZYZ");
    VoltarLetra(E);
    CONFERIR(E.Cursor == 0);
    ConfirmarLetra(E);
    MudarLetra(E, -1);
    CONFERIR(E.Letras == "ZXZ" && E.Cursor == 1);
    E.Letras[2] = 'A';
    E.Cursor = 2;
    MudarLetra(E, -1);
    CONFERIR(E.Letras == "ZX9");       // antes do A, o 9
    ConfirmarLetra(E);
    CONFERIR(E.Pronto);
    MudarLetra(E, 1);
    CONFERIR(E.Letras == "ZX9");       // pronto não muda mais

    // No progresso: volta igual; tortos não entram; nunca mais de dez.
    P.UltimasIniciais = "ZX9";
    InserirNoPlacar(P, EModoDoPlacar::Sobrevivencia, Linha("SOB", 777));
    FProgresso Prog;
    Prog.Placar = P;
    const FProgresso Lido = LerProgresso(EscreverProgresso(Prog));
    CONFERIR(Lido.Placar.UltimasIniciais == "ZX9");
    CONFERIR(Lido.Placar.Linhas[0].size() == P.Linhas[0].size() && Lido.Placar.Linhas[1].size() == 1);
    for (size_t i = 0; i < P.Linhas[0].size(); ++i)
        CONFERIR(Lido.Placar.Linhas[0][i].Pontos == P.Linhas[0][i].Pontos && Lido.Placar.Linhas[0][i].Iniciais == P.Linhas[0][i].Iniciais);
    CONFERIR(Lido.Placar.Linhas[1][0].Monges == "long+shen" && Lido.Placar.Linhas[1][0].Alcance == 2 && Lido.Placar.Linhas[1][0].Jogadores == 2);
    std::string Torto = "placar.iniciais=a\nplacar.historia.1=ABC|x|1|1|long\nplacar.historia.2=ABC|10|1|9|long\n"
        "placar.voar.1=ABC|10|1|1|long\nplacar.historia.3=ABC|10|1|1\nplacar.historia.4=ABC|-5|1|1|long\nplacar.historia.5=OK1|10|1|1|long\n";
    for (int i = 0; i < 15; ++i) Torto += "placar.sobrevivencia." + std::to_string(i) + "=SSS|" + std::to_string(100 + i) + "|3|1|shen\n";
    const FProgresso Ruim = LerProgresso(Torto);
    CONFERIR(Ruim.Placar.UltimasIniciais == "AAA");
    CONFERIR(Ruim.Placar.Linhas[0].size() == 1 && Ruim.Placar.Linhas[0][0].Iniciais == "OK1");
    CONFERIR(static_cast<int>(Ruim.Placar.Linhas[1].size()) == TamanhoDoPlacar && Ruim.Placar.Linhas[1][0].Pontos == 114);
}

void DesafioDoDia()
{
    CasoAtual = "desafio do dia";
    std::vector<std::string> Erros;
    const std::vector<FModificador> Todos = LerModificadores(LerArquivo("Data/Modificadores.csv"), Erros);
    CONFERIR(Erros.empty());
    CONFERIR(Todos.size() == 8);
    for (const FModificador& M : Todos) CONFERIR(M.Descricao.size() < 70);

    std::vector<std::string> ErrosRuins;
    const std::vector<FModificador> Ruins = LerModificadores(
        "Id,Nome,Descricao,Grupo,VidaDosInimigos,DanoDosInimigos,VelocidadeDosInimigos,ChanceDeElite,Pontos,SemCha\n"
        "a,A,,g,1,1,1,0,1,False\n"
        "a,Repetido,,g,1,1,1,0,1,False\n"
        "b,B,,,1,1,1,0,1,False\n"
        "c,C,,g,9,1,1,0,1,False\n"
        "d,D,,g,1,1,1,2,1,False\n"
        "e,E,,g,1,x,1,0,1,False\n", ErrosRuins);
    CONFERIR(Ruins.size() == 1 && ErrosRuins.size() == 5);

    // Datas.
    FData D;
    CONFERIR(LerData("2026-12-08", D) && D.Ano == 2026 && D.Mes == 12 && D.Dia == 8 && TextoDaData(D) == "2026-12-08");
    CONFERIR(!LerData("2026-02-30", D) && !LerData("2026-13-01", D) && !LerData("26-12-08", D) && !LerData("2026/12/08", D));
    CONFERIR(LerData("2028-02-29", D) && !LerData("2027-02-29", D));

    // O sorteio: o mesmo para a mesma data, dois por dia, nunca do mesmo grupo; muda ao longo dos dias.
    FData Hoje;
    Hoje.Ano = 2026; Hoje.Mes = 12; Hoje.Dia = 8;
    const std::vector<FModificador> A = ModificadoresDoDia(Todos, Hoje);
    const std::vector<FModificador> B = ModificadoresDoDia(Todos, Hoje);
    CONFERIR(A.size() == 2 && A[0].Id == B[0].Id && A[1].Id == B[1].Id && A[0].Grupo != A[1].Grupo);
    std::vector<std::string> Vistos;
    int DiasIguaisAoAnterior = 0;
    std::string Anterior;
    for (int Dia = 1; Dia <= 31; ++Dia)
    {
        FData Qual;
        Qual.Ano = 2027; Qual.Mes = 1; Qual.Dia = Dia;
        const std::vector<FModificador> DoDia = ModificadoresDoDia(Todos, Qual);
        CONFERIR(DoDia.size() == 2 && DoDia[0].Grupo != DoDia[1].Grupo);
        const std::string Par = DoDia[0].Id + "+" + DoDia[1].Id;
        DiasIguaisAoAnterior += Par == Anterior ? 1 : 0;
        Anterior = Par;
        for (const FModificador& M : DoDia)
            if (std::find(Vistos.begin(), Vistos.end(), M.Id) == Vistos.end()) Vistos.push_back(M.Id);
    }
    CONFERIR(Vistos.size() == Todos.size());       // num mês, todos aparecem
    CONFERIR(DiasIguaisAoAnterior <= 3);
    CONFERIR(ModificadoresDoDia({}, Hoje).empty());

    // Somando: multiplica, soma a chance (com teto), junta o "sem chá".
    std::vector<FModificador> Par(2);
    Par[0].VidaDosInimigos = 1.5f; Par[0].Pontos = 1.3f; Par[0].ChanceDeElite = 0.8f;
    Par[1].VidaDosInimigos = 0.5f; Par[1].DanoDosInimigos = 2.f; Par[1].Pontos = 1.2f; Par[1].ChanceDeElite = 0.5f; Par[1].SemCha = true;
    const FEfeitoDoDia Efeito = SomarModificadores(Par);
    CONFERIR(Efeito.VidaDosInimigos == 0.75f && Efeito.DanoDosInimigos == 2.f && Efeito.ChanceDeElite == 1.f && Efeito.SemCha);
    CONFERIR(Efeito.Pontos > 1.559f && Efeito.Pontos < 1.561f);

    // O recorde do dia.
    FRecordeDoDia R;
    CONFERIR(AnotarDesafioDoDia(R, Hoje, 5, 3000) && R.DiasJogados == 1);
    CONFERIR(!AnotarDesafioDoDia(R, Hoje, 4, 2000) && R.Ondas == 5 && R.DiasJogados == 1);
    CONFERIR(AnotarDesafioDoDia(R, Hoje, 4, 4000) && R.Pontos == 4000);
    FData Amanha = Hoje;
    Amanha.Dia = 9;
    CONFERIR(RecordeDeHoje(R, Amanha).Ondas == 0 && RecordeDeHoje(R, Hoje).Ondas == 5);
    CONFERIR(AnotarDesafioDoDia(R, Amanha, 1, 10) && R.DiasJogados == 2 && R.Ondas == 1);
    FProgresso P;
    P.DesafioDoDia = R;
    const FProgresso Lido = LerProgresso(EscreverProgresso(P));
    CONFERIR(Lido.DesafioDoDia.Data == "2026-12-09" && Lido.DesafioDoDia.Ondas == 1 && Lido.DesafioDoDia.Pontos == 10 && Lido.DesafioDoDia.DiasJogados == 2);
    CONFERIR(LerProgresso("desafioDoDia.data=ontem\ndesafioDoDia.ondas=-3\n").DesafioDoDia.Data.empty());
    CONFERIR(EscreverProgresso(FProgresso()).find("desafioDoDia") == std::string::npos);
    // Os desafios de combo continuam lendo os deles (o prefixo é parecido).
    CONFERIR(LerProgresso("desafioDoDia.dias=3\n").Desafios.Ids.empty());

    // Sete dias dão a conquista.
    FProgresso Semana;
    Semana.DesafioDoDia.DiasJogados = 7;
    const std::vector<FConquista> Conquistas = LerConquistas(LerArquivo("Data/Conquistas.csv"), Erros);
    bool Ganhou = false;
    for (const std::string& N : ConferirConquistasDoProgresso(Conquistas, Semana)) Ganhou = Ganhou || N == "todoDia";
    CONFERIR(Ganhou);
}

void ArmasDoCenario()
{
    CasoAtual = "armas do cenário";
    std::vector<std::string> Erros;
    const std::vector<FArma> Armas = LerArmas(LerArquivo("Data/Armas.csv"), Erros);
    CONFERIR(Erros.empty());
    CONFERIR(Armas.size() == 6);
    // Toda fase da história (e o treino e a arena) tem ao menos uma arma.
    for (int Fase : { 0, 1, 2, 3, 4, 10 }) CONFERIR(!ArmasDaFase(Armas, Fase).empty());
    CONFERIR(ArmasDaFase(Armas, 7).empty());
    const FArma* Jarro = AcharArma(Armas, "jarroDeBarro");
    CONFERIR(Jarro && Jarro->Usos == 1 && Jarro->Derruba && Jarro->QuebraAoArremessar);
    CONFERIR(AcharArma(Armas, "tochaDaTorre")->Natureza == ENatureza::Fogo);

    std::vector<std::string> ErrosRuins;
    const std::vector<FArma> Ruins = LerArmas(
        "Id,Nome,Usos,Dano,Alcance,Natureza,DanoDoArremesso,Derruba,QuebraAoArremessar,Fases\n"
        "a,A,3,5,10,pancada,5,False,False,1\n"
        "a,Repetida,3,5,10,pancada,5,False,False,1\n"
        "b,B,0,5,10,pancada,5,False,False,1\n"
        "c,C,3,5,10,gelo,5,False,False,1\n"
        "d,D,3,5,10,pancada,5,False,False,\n"
        "e,E,3,5,500,pancada,5,False,False,1\n"
        "f,F,3,5,10,pancada,5,False,False,1 x\n"
        "g,G,3,0,10,pancada,5,False,False,1\n", ErrosRuins);
    CONFERIR(Ruins.size() == 1 && ErrosRuins.size() == 7);

    // Na mão: gasta no acerto, quebra no último uso; arremessar solta.
    const FArma* Bastao = AcharArma(Armas, "bastaoDeTreino");
    FArmaNaMao Mao;
    CONFERIR(!TemArma(Mao) && !GastarArma(Mao));
    Mao = PegarArma(*Bastao);
    CONFERIR(TemArma(Mao) && Mao.Usos == 8);
    for (int i = 0; i < 7; ++i) CONFERIR(!GastarArma(Mao));
    CONFERIR(GastarArma(Mao) && !TemArma(Mao) && Mao.Id.empty());
    Mao = PegarArma(*Bastao);
    CONFERIR(!ArremessarArma(Mao, *Bastao) && !TemArma(Mao));      // o bastão cai inteiro
    Mao = PegarArma(*Jarro);
    CONFERIR(ArremessarArma(Mao, *Jarro));                          // o jarro quebra
    CONFERIR(!ArremessarArma(Mao, *Jarro));                         // mão vazia: nada

    // Os acertos.
    const FAcertoEntrada Golpe = AcertoDaArma(*Bastao);
    CONFERIR(Golpe.Dano == 9.f && !Golpe.Derruba && Golpe.LadoDaOrigem == ELado::Jogador && Golpe.Recuo == RecuoDaArma);
    const FAcertoEntrada Voando = AcertoDoArremesso(*Bastao);
    CONFERIR(Voando.Dano == 12.f && Voando.Derruba && Voando.Recuo == RecuoDoArremesso);
    FAlvo Alvo;
    Alvo.Vida = 30.f;
    Alvo.VidaMax = 30.f;
    CONFERIR(ResolverAcerto(AcertoDaArma(*AcharArma(Armas, "lancaQuebrada")), Alvo, FDificuldade::Normal()).DanoAplicado == 12.f);

    // O que cai de inimigo: às vezes, e só da fase.
    FAleatorio Aleatorio(99u);
    int Cairam = 0;
    for (int i = 0; i < 5000; ++i)
    {
        const std::string Id = ArmaQueCai(Armas, 3, Aleatorio);
        if (Id.empty()) continue;
        ++Cairam;
        bool DaFase = false;
        for (const FArma& A : ArmasDaFase(Armas, 3)) DaFase = DaFase || A.Id == Id;
        CONFERIR(DaFase);
    }
    CONFERIR(Cairam > 250 && Cairam < 550);     // por volta de 8%
    CONFERIR(ArmaQueCai(Armas, 7, Aleatorio).empty());
}

void Bestiario()
{
    CasoAtual = "bestiário";
    std::vector<std::string> Erros;
    const std::vector<FLutador> Lutadores = LerLutadores(LerArquivo("Data/Lutadores.csv"), Erros);
    std::vector<std::string> Ids;
    for (const FLutador& L : Lutadores) Ids.push_back(L.Id);
    const std::vector<FFichaDoBestiario> Fichas = LerBestiario(LerArquivo("Data/Bestiario.csv"), Ids, Erros);
    CONFERIR(Erros.empty());
    // Todo inimigo da tabela tem ficha; os monges não.
    int Inimigos = 0;
    for (const FLutador& L : Lutadores)
    {
        if (L.Lado != ELado::Inimigo) { CONFERIR(!AcharFicha(Fichas, L.Id)); continue; }
        ++Inimigos;
        CONFERIR(AcharFicha(Fichas, L.Id) != nullptr);
    }
    CONFERIR(static_cast<int>(Fichas.size()) == Inimigos && Inimigos == 11);

    std::vector<std::string> ErrosRuins;
    const std::vector<FFichaDoBestiario> Ruins = LerBestiario(
        "Id,Descricao,Dica,DerrotasParaDica\n"
        "sombra,a,b,3\n"
        "sombra,a,b,3\n"
        "ninguem,a,b,3\n"
        "garra,,b,3\n"
        "bruto,a,b,0\n"
        "arqueiro,a,b,x\n", Ids, ErrosRuins);
    CONFERIR(Ruins.size() == 1 && ErrosRuins.size() == 5);
    // Sem lista de lutadores não confere o id.
    CONFERIR(LerBestiario("Id,Descricao,Dica,DerrotasParaDica\nqualquer,a,b,2\n", {}, ErrosRuins).size() == 1);

    // Derrotas: a ficha aparece na primeira, a dica na de número DerrotasParaDica.
    const FFichaDoBestiario* Bruto = AcharFicha(Fichas, "bruto");
    FBestiario B;
    CONFERIR(EstadoDaFicha(*Bruto, B) == EEstadoDaFicha::Escondida);
    CONFERIR(AnotarDerrota(B, "bruto"));
    CONFERIR(EstadoDaFicha(*Bruto, B) == EEstadoDaFicha::Revelada && !DicaAcabouDeAparecer(*Bruto, B));
    for (int i = 1; i < Bruto->DerrotasParaDica - 1; ++i) CONFERIR(!AnotarDerrota(B, "bruto"));
    CONFERIR(EstadoDaFicha(*Bruto, B) == EEstadoDaFicha::Revelada);
    AnotarDerrota(B, "bruto");
    CONFERIR(EstadoDaFicha(*Bruto, B) == EEstadoDaFicha::ComDica && DicaAcabouDeAparecer(*Bruto, B));
    AnotarDerrota(B, "bruto");
    CONFERIR(!DicaAcabouDeAparecer(*Bruto, B) && DerrotasDe(B, "bruto") == Bruto->DerrotasParaDica + 1);
    CONFERIR(!AnotarDerrota(B, ""));
    AnotarDerrota(B, "sombra");
    CONFERIR(FichasReveladas(Fichas, B) == 2 && DerrotasDe(B, "garra") == 0);

    // Progresso: ida e volta, e o tipo vira a medida da conquista.
    FProgresso P;
    P.Bestiario = B;
    const FProgresso Lido = LerProgresso(EscreverProgresso(P) + "bestiario.garra=-3\nbestiario.=4\nbestiario.arqueiro=x\n");
    CONFERIR(Lido.Bestiario.Tipos.size() == 2);
    CONFERIR(DerrotasDe(Lido.Bestiario, "bruto") == DerrotasDe(B, "bruto") && DerrotasDe(Lido.Bestiario, "sombra") == 1);
    long long Tipos = -1;
    for (const auto& M : MedidasDoProgresso(Lido)) if (M.first == "tiposDerrotados") Tipos = M.second;
    CONFERIR(Tipos == 2);
    const std::vector<FConquista> Conquistas = LerConquistas(LerArquivo("Data/Conquistas.csv"), Erros);
    bool TemConquista = false;
    for (const FConquista& C : Conquistas) TemConquista = TemConquista || (C.Medida == "tiposDerrotados" && C.Meta == Inimigos);
    CONFERIR(TemConquista);
}

void DesafioDosQuatro()
{
    CasoAtual = "desafio dos quatro";
    // A ordem é a da história, e cada um é chefe em Data/Lutadores.csv.
    std::vector<std::string> Erros;
    const std::vector<FLutador> Lutadores = LerLutadores(LerArquivo("Data/Lutadores.csv"), Erros);
    for (int i = 0; i < ChefesDoDesafio; ++i)
    {
        bool EhChefe = false;
        for (const FLutador& L : Lutadores) EhChefe = EhChefe || (L.Id == ChefeDoDesafio(i) && L.Chefe);
        CONFERIR(EhChefe);
    }
    CONFERIR(ChefeDoDesafio(0) == "mestreSombra" && ChefeDoDesafio(3) == "feiticeiro");
    CONFERIR(ChefeDoDesafio(-1).empty() && ChefeDoDesafio(4).empty());
    CONFERIR(!DesafioDosQuatroLiberado(0) && DesafioDosQuatroLiberado(1));

    CONFERIR(CurarEntreChefes(50.f, 100.f) == 85.f && CurarEntreChefes(90.f, 100.f) == 100.f);
    CONFERIR(CurarEntreChefes(0.f, 100.f) == 0.f);

    // A partida: entrada, quatro lutas com descanso entre elas, vitória.
    FDesafioDosQuatro D;
    CONFERIR(AvancarDesafioDosQuatro(D, 1.f, 0) == EEventoDoDesafio::Nada);
    CONFERIR(AvancarDesafioDosQuatro(D, 1.f, 0) == EEventoDoDesafio::ChefeEntra && D.Etapa == EEtapaDoDesafio::Lutando);
    CONFERIR(AvancarDesafioDosQuatro(D, 0.1f, 0) == EEventoDoDesafio::Nada);     // quadro de folga
    for (int i = 0; i < 100; ++i) CONFERIR(AvancarDesafioDosQuatro(D, 0.1f, 2) == EEventoDoDesafio::Nada);
    CONFERIR(AvancarDesafioDosQuatro(D, 0.1f, 1) == EEventoDoDesafio::Nada);
    CONFERIR(AvancarDesafioDosQuatro(D, 0.1f, 0) == EEventoDoDesafio::ChefeVencido && ChefesVencidos(D) == 1);
    CONFERIR(D.Etapa == EEtapaDoDesafio::Descanso);
    const float LutaAteAqui = D.TempoDeLuta;
    CONFERIR(LutaAteAqui > 10.1f && LutaAteAqui < 10.5f);
    CONFERIR(AvancarDesafioDosQuatro(D, 5.f, 0) == EEventoDoDesafio::Nada);
    CONFERIR(D.TempoDeLuta == LutaAteAqui);                                       // o descanso não conta
    CONFERIR(AvancarDesafioDosQuatro(D, 1.f, 0) == EEventoDoDesafio::ChefeEntra);
    int Vitorias = 0;
    int Vencidos = 0;
    for (int Quadro = 0; Quadro < 2000 && D.Etapa != EEtapaDoDesafio::Vencido; ++Quadro)
    {
        const EEventoDoDesafio E = AvancarDesafioDosQuatro(D, 0.1f, D.Etapa == EEtapaDoDesafio::Lutando && D.Tempo < 3.f ? 1 : 0);
        Vencidos += E == EEventoDoDesafio::ChefeVencido ? 1 : 0;
        Vitorias += E == EEventoDoDesafio::Venceu ? 1 : 0;
    }
    CONFERIR(Vencidos == 2 && Vitorias == 1 && ChefesVencidos(D) == 4);
    CONFERIR(AvancarDesafioDosQuatro(D, 1.f, 0) == EEventoDoDesafio::Nada);

    // O recorde: só vencendo, e só tempo menor.
    FRecordeDosQuatro R;
    CONFERIR(!RegistrarDesafioDosQuatro(R, false, 2, 100.f) && R.MaisLonge == 2 && R.MelhorTempo == 0);
    CONFERIR(RegistrarDesafioDosQuatro(R, true, 4, 300.5f) && R.MelhorTempo == 300500 && R.Vitorias == 1);
    CONFERIR(!RegistrarDesafioDosQuatro(R, true, 4, 310.f) && R.MelhorTempo == 300500 && R.Vitorias == 2);
    CONFERIR(RegistrarDesafioDosQuatro(R, true, 4, 290.f) && R.MelhorTempo == 290000 && R.MaisLonge == 4);
    CONFERIR(!RegistrarDesafioDosQuatro(R, false, 9, 1.f) && R.MaisLonge == 4);

    // Progresso: ida e volta, valores ruins ignorados, e a medida da conquista.
    FProgresso P;
    P.Quatro = R;
    const FProgresso Lido = LerProgresso(EscreverProgresso(P) + "quatro.maisLonge=99\n");
    CONFERIR(Lido.Quatro.MelhorTempo == 290000 && Lido.Quatro.Vitorias == 3 && Lido.Quatro.MaisLonge == 4);
    const FProgresso Ruim = LerProgresso("quatro.melhorTempo=-5\nquatro.vitorias=x\n");
    CONFERIR(Ruim.Quatro.MelhorTempo == 0 && Ruim.Quatro.Vitorias == 0);
    CONFERIR(EscreverDesafioDosQuatro(FRecordeDosQuatro()).empty());
    long long Medida = -1;
    for (const auto& M : MedidasDoProgresso(Lido)) if (M.first == "quatroVencido") Medida = M.second;
    CONFERIR(Medida == 3);
}

void Creditos()
{
    CasoAtual = "créditos";
    std::vector<std::string> Erros;
    const std::vector<FLinhaDosCreditos> Equipe = LerCreditos(LerArquivo("Data/Creditos.csv"), Erros);
    const std::vector<FLinhaDosCreditos> Terceiros = LerCreditos(LerArquivo("Data/CreditosDeTerceiros.csv"), Erros);
    CONFERIR(Erros.empty());
    CONFERIR(!Equipe.empty());
    // O gerado está em dia com docs/licencas.csv (Tools/gerar-creditos.py): na ordem, um crédito para cada asset com
    // a coluna "credito" preenchida, com o mesmo nome e o papel "asset (licença)". E toda licença CC BY tem o crédito
    // (é a atribuição que ela pede).
    {
        const auto Aparado = [](const std::string& T)
        {
            const size_t Ini = T.find_first_not_of(" \t\r\n");
            const size_t Fim = T.find_last_not_of(" \t\r\n");
            return Ini == std::string::npos ? std::string() : T.substr(Ini, Fim - Ini + 1);
        };
        std::vector<std::string> Cabecalho;
        const std::vector<FLinhaCsv> Licencas = LerCsv(LerArquivo("docs/licencas.csv"), Cabecalho, Erros);
        CONFERIR(Erros.empty());
        int ColAsset = -1, ColLicenca = -1, ColCredito = -1;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            if (Cabecalho[c] == "asset") ColAsset = static_cast<int>(c);
            if (Cabecalho[c] == "licenca") ColLicenca = static_cast<int>(c);
            if (Cabecalho[c] == "credito") ColCredito = static_cast<int>(c);
        }
        CONFERIR(ColAsset >= 0 && ColLicenca >= 0 && ColCredito >= 0);
        size_t Proximo = 0;
        for (const FLinhaCsv& Linha : Licencas)
        {
            if (ColAsset < 0 || ColLicenca < 0 || ColCredito < 0) break;
            const auto Campo = [&](int Col)
            {
                return static_cast<size_t>(Col) < Linha.Campos.size() ? Aparado(Linha.Campos[static_cast<size_t>(Col)]) : std::string();
            };
            const std::string Credito = Campo(ColCredito), Asset = Campo(ColAsset), Licenca = Campo(ColLicenca);
            std::string Prefixo = Licenca.substr(0, 5);
            for (char& Ch : Prefixo) Ch = static_cast<char>(std::toupper(static_cast<unsigned char>(Ch)));
            if (Prefixo == "CC BY") CONFERIR(!Credito.empty());
            if (Credito.empty()) continue;
            CONFERIR(Proximo < Terceiros.size());
            if (Proximo < Terceiros.size())
            {
                CONFERIR(Terceiros[Proximo].Nome == Credito);
                CONFERIR(Terceiros[Proximo].Papel == (Licenca.empty() ? Asset : Asset + " (" + Licenca + ")"));
            }
            ++Proximo;
        }
        CONFERIR(Terceiros.size() == Proximo);
    }
    for (const FLinhaDosCreditos& L : Terceiros) CONFERIR(L.Secao == "Recursos de terceiros");

    std::vector<std::string> ErrosRuins;
    CONFERIR(LerCreditos("Secao,Nome,Papel\nA,x,\n,y,z\nB,,z\n", ErrosRuins).size() == 1 && ErrosRuins.size() == 2);

    // Montar: a seção uma vez, na ordem em que aparece; a que volta junta os nomes à primeira.
    const std::vector<FLinhaDosCreditos> Um = { {"A", "n1", ""}, {"B", "n2", "p"}, {"A", "n3", ""} };
    const std::vector<FLinhaDosCreditos> Dois = { {"C", "n4", ""}, {"B", "n5", ""} };
    const std::vector<FItemDosCreditos> Itens = MontarCreditos({Um, Dois});
    CONFERIR(Itens.size() == 8);
    CONFERIR(Itens[0].Tipo == ETipoNosCreditos::Secao && Itens[0].Texto == "A");
    CONFERIR(Itens[1].Texto == "n1" && Itens[2].Texto == "n3");
    CONFERIR(Itens[3].Texto == "B" && Itens[4].Texto == "n2" && Itens[4].Papel == "p" && Itens[5].Texto == "n5");
    CONFERIR(Itens[6].Texto == "C" && Itens[7].Texto == "n4");
    CONFERIR(AlturaDosCreditos(Itens) == 3 * AlturaDaSecao + 5 * AlturaDoNome);
    CONFERIR(MontarCreditos({}).empty() && AlturaDosCreditos({}) == 0.f);

    // Rolagem: no tempo certo, e segurando quatro vezes mais rápido.
    const float Altura = AlturaDosCreditos(Itens);
    const float Tela = 1080.f;
    const float Normal = (Altura + Tela) / VelocidadeDosCreditos;
    FRolagem R;
    CONFERIR(!AvancarCreditos(R, Normal - 0.1f, false, Altura, Tela));
    CONFERIR(AvancarCreditos(R, 0.2f, false, Altura, Tela) && R.Acabou);
    CONFERIR(!AvancarCreditos(R, 1.f, false, Altura, Tela));
    FRolagem Rapida;
    CONFERIR(AvancarCreditos(Rapida, Normal / AceleracaoSegurando + 0.01f, true, Altura, Tela));
    FRolagem Parada;
    CONFERIR(!AvancarCreditos(Parada, -5.f, false, Altura, Tela) && Parada.Subiu == 0.f);
}

void EstatisticasDoMenu()
{
    CasoAtual = "estatísticas do menu";
    CONFERIR(TextoDoTempo(0) == "0 s" && TextoDoTempo(59) == "59 s" && TextoDoTempo(60) == "1 min");
    CONFERIR(TextoDoTempo(3599) == "59 min" && TextoDoTempo(3600) == "1 h 00 min" && TextoDoTempo(11100) == "3 h 05 min");
    CONFERIR(TextoDoTempo(-5) == "0 s");
    CONFERIR(TextoDoRelogio(247250) == "4:07.25" && TextoDoRelogio(0) == "0:00.00" && TextoDoRelogio(3723000) == "1:02:03.00");
    CONFERIR(TextoDoRelogio(999) == "0:00.99");
    CONFERIR(TextoDoNumero(0) == "0" && TextoDoNumero(999) == "999" && TextoDoNumero(1000) == "1.000");
    CONFERIR(TextoDoNumero(12345) == "12.345" && TextoDoNumero(1234567) == "1.234.567" && TextoDoNumero(-1000) == "-1.000");
    CONFERIR(TextoDoNumero(-9223372036854775807LL - 1) == "-9.223.372.036.854.775.808");

    // Progresso vazio: tudo zerado, arenas com traço.
    FTotaisDasTabelas Totais;
    Totais.Conquistas = 28;
    Totais.Fichas = 11;
    std::vector<FLinhaDeEstatistica> L = LinhasDasEstatisticas(FProgresso(), Totais);
    auto Valor = [&L](const std::string& Rotulo) {
        for (const FLinhaDeEstatistica& Linha : L) if (Linha.Rotulo == Rotulo) return Linha.Valor;
        return std::string("?");
    };
    CONFERIR(L.size() == 17);
    CONFERIR(Valor("Conquistas") == "0 de 28" && Valor("Bestiário") == "0 de 11" && Valor("Sobrevivência") == "—");
    // O que nunca se jogou mostra "—" (o desafio do dia também: "0 dias" parecia um recorde).
    CONFERIR(Valor("Desafio dos Quatro") == "—" && Valor("Desafio do dia") == "—" && Valor("Tempo jogado") == "0 s");
    CONFERIR(Valor("História vencida") == "0 vezes");
    for (const FLinhaDeEstatistica& Linha : L)
        CONFERIR(Linha.Grupo == "Jornada" || Linha.Grupo == "Combate" || Linha.Grupo == "Coleção" || Linha.Grupo == "Arenas");

    // Com números.
    FProgresso P;
    P.Estatisticas.TempoJogado = 7500;
    P.Estatisticas.Inimigos = 1532;
    P.Estatisticas.Vitorias = 1;
    P.Recorde = 254300;
    P.Conquistas.Ganhas = {"primeiroPasso", "oTemploResiste"};
    P.Sobrevivencia.Onda = 1;
    P.Sobrevivencia.Pontos = 4200;
    P.DesafioDoDia.DiasJogados = 1;
    P.Quatro.MaisLonge = 2;
    Totais.FichasReveladas = 4;
    L = LinhasDasEstatisticas(P, Totais);
    CONFERIR(Valor("Tempo jogado") == "2 h 05 min" && Valor("Inimigos derrotados") == "1.532");
    CONFERIR(Valor("História vencida") == "1 vez" && Valor("Recorde de pontos") == "254.300");
    CONFERIR(Valor("Conquistas") == "2 de 28" && Valor("Bestiário") == "4 de 11");
    CONFERIR(Valor("Sobrevivência") == "1 onda, 4.200 pontos" && Valor("Desafio do dia") == "1 dia");
    CONFERIR(Valor("Desafio dos Quatro") == "2 de 4 chefes");
    P.Quatro.MelhorTempo = 431870;
    L = LinhasDasEstatisticas(P, Totais);
    CONFERIR(Valor("Desafio dos Quatro") == "7:11.87");
    // Caiu na primeira onda, mas fez pontos: a Sobrevivência foi jogada e mostra os pontos.
    P.Sobrevivencia.Onda = 0;
    P.Sobrevivencia.Pontos = 1200;
    P.DesafioDoDia.DiasJogados = 3;
    L = LinhasDasEstatisticas(P, Totais);
    CONFERIR(Valor("Sobrevivência") == "0 ondas, 1.200 pontos" && Valor("Desafio do dia") == "3 dias");
}

void EscolherFase()
{
    CasoAtual = "escolher fase";
    CONFERIR(!PodeEscolherFase(1, 0) && PodeEscolherFase(1, 1) && !PodeEscolherFase(1, 2));
    CONFERIR(PodeEscolherFase(3, 3) && !PodeEscolherFase(3, 4) && PodeEscolherFase(4, 4));
    CONFERIR(!PodeEscolherFase(4, FaseDaSobrevivencia) && !PodeEscolherFase(4, 5) && !PodeEscolherFase(4, -1));

    std::vector<std::string> Erros;
    const std::vector<FFase> Fases = LerFases(LerArquivo("Data/Fases.csv"), Erros);
    CONFERIR(Erros.empty());
    FRecordesDasFases Recordes;
    std::vector<FFaseParaEscolher> Lista = FasesParaEscolher(Fases, 1, Recordes);
    // Só a história, de 1 a 4: nem a sala de treino nem a arena.
    CONFERIR(Lista.size() == static_cast<size_t>(UltimaFase));
    CONFERIR(Lista[0].Numero == 1 && Lista[0].Liberada && !Lista[1].Liberada && Lista[3].Numero == 4);
    CONFERIR(Lista[0].Nome == AcharFase(Fases, 1)->Nome && Lista[0].Medalha == EMedalha::Nenhuma && Lista[0].MelhorTempo == 0.f);

    const std::vector<FMetaDaFase> Metas = LerMedalhas(LerArquivo("Data/Medalhas.csv"), Erros);
    AnotarFase(Recordes, Metas, 2, 1.f, 500);
    Lista = FasesParaEscolher(Fases, 3, Recordes);
    CONFERIR(Lista[1].Liberada && Lista[2].Liberada && !Lista[3].Liberada);
    CONFERIR(Lista[1].Medalha == EMedalha::Ouro && Lista[1].MelhorTempo == 1.f);
    CONFERIR(FasesParaEscolher({}, 4, Recordes).empty());

    const FRegrasDaPartida Historia = RegrasDaPartida(false);
    CONFERIR(Historia.AvancaNaHistoria && Historia.ContaNoCaminho && Historia.EntraNoPlacar && Historia.ContaVitoria);
    const FRegrasDaPartida Avulsa = RegrasDaPartida(true);
    CONFERIR(!Avulsa.AvancaNaHistoria && !Avulsa.ContaNoCaminho && !Avulsa.EntraNoPlacar && !Avulsa.ContaVitoria);
}

void AtaqueEmDupla()
{
    CasoAtual = "ataque em dupla";
    // Sozinho: a corrente nunca passa de 1 e nunca é dupla.
    FDupla Sozinho;
    for (int I = 0; I < 6; ++I)
    {
        const FAcertoEmDupla A = AnotarGolpeNaDupla(Sozinho, 0);
        CONFERIR(!A.EmDupla && !A.Lanca && A.Corrente == 1);
        AvancarDupla(Sozinho, 0.3f);
    }

    // Alternando dentro da janela: 1, 2 (dupla), 3, 4 lança e recomeça em 1.
    FDupla D;
    CONFERIR(!AnotarGolpeNaDupla(D, 0).EmDupla);
    AvancarDupla(D, 0.5f);
    FAcertoEmDupla A = AnotarGolpeNaDupla(D, 1);
    CONFERIR(A.EmDupla && A.Corrente == 2 && !A.Lanca);
    AvancarDupla(D, 0.2f);
    // O mesmo monge de novo mantém a corrente viva, sem dupla e sem subir.
    A = AnotarGolpeNaDupla(D, 1);
    CONFERIR(!A.EmDupla && A.Corrente == 2);
    AvancarDupla(D, 0.7f);
    A = AnotarGolpeNaDupla(D, 2);
    CONFERIR(A.EmDupla && A.Corrente == 3 && !A.Lanca);
    A = AnotarGolpeNaDupla(D, 0);
    CONFERIR(A.EmDupla && A.Corrente == CorrenteQueLanca && A.Lanca);
    CONFERIR(D.Corrente == 1 && D.UltimoJogador == 0);
    A = AnotarGolpeNaDupla(D, 3);
    CONFERIR(A.EmDupla && A.Corrente == 2 && !A.Lanca);

    // Fora da janela a corrente se desfaz.
    AvancarDupla(D, JanelaDaDupla + 0.01f);
    CONFERIR(D.UltimoJogador == -1 && D.Corrente == 0);
    A = AnotarGolpeNaDupla(D, 1);
    CONFERIR(!A.EmDupla && A.Corrente == 1);
    // Exatamente na borda ainda vale; tempo negativo não volta o relógio.
    AvancarDupla(D, -5.f);
    AvancarDupla(D, JanelaDaDupla);
    CONFERIR(AnotarGolpeNaDupla(D, 2).EmDupla);

    // Golpe que não é de monge não mexe em nada.
    const FDupla Antes = D;
    A = AnotarGolpeNaDupla(D, -1);
    CONFERIR(!A.EmDupla && A.Corrente == Antes.Corrente && D.UltimoJogador == Antes.UltimoJogador && D.Desde == Antes.Desde);

    // O bônus: mais dano; no lançamento, sobe em vez de derrubar e nunca menos do que o golpe já lançava.
    FAcertoEntrada E;
    E.Dano = 10.f;
    E.Derruba = true;
    CONFERIR(GolpeEmDupla(E, FAcertoEmDupla(), false).Dano == 10.f && GolpeEmDupla(E, FAcertoEmDupla(), false).Derruba);
    FAcertoEmDupla Em;
    Em.EmDupla = true;
    const FAcertoEntrada Mais = GolpeEmDupla(E, Em, false);
    CONFERIR(std::fabs(Mais.Dano - 10.f * BonusDaDupla) < 0.001f && Mais.Derruba && Mais.Lanca == 0.f);
    Em.Lanca = true;
    const FAcertoEntrada Sobe = GolpeEmDupla(E, Em, false);
    CONFERIR(Sobe.Lanca == LancamentoDaDupla && !Sobe.Derruba);
    E.Lanca = 1600.f;
    CONFERIR(GolpeEmDupla(E, Em, false).Lanca == 1600.f);
    // Chefe ou armadura: o bônus vale, o voo não.
    E.Lanca = 0.f;
    const FAcertoEntrada Pesado = GolpeEmDupla(E, Em, true);
    CONFERIR(Pesado.Lanca == 0.f && Pesado.Derruba && std::fabs(Pesado.Dano - 10.f * BonusDaDupla) < 0.001f);
    CONFERIR(ResolverAcerto(Sobe, FAlvo(), FDificuldade::Normal()).Reacao == EReacao::Lancado);

    // Estilo, ficha da fase e destaque.
    CONFERIR(ValorDaAcao(EAcaoDeEstilo::Dupla) > 0.f);
    FFichaDaFase Ficha;
    Ficha.Duplas = 7;
    double Valor = 0;
    CONFERIR(ValorDaFicha(Ficha, "duplas", Valor) && Valor == 7);
}

void ListaDeGolpes()
{
    CasoAtual = "lista de golpes";
    std::vector<std::vector<std::string>> Passos;
    CONFERIR(PassosDoComando("agarrar chute", Passos) && Passos.size() == 2 && Passos[1][0] == "chute");
    CONFERIR(PassosDoComando("furia+especial", Passos) && Passos.size() == 1 && Passos[0].size() == 2);
    CONFERIR(PassosDoComando("", Passos) && Passos.empty());
    CONFERIR(!PassosDoComando("soco  soco", Passos) && Passos.empty());
    CONFERIR(!PassosDoComando("soco+", Passos) && !PassosDoComando("hadouken", Passos));
    CONFERIR(TextoDoComandoDoPoder(EComandoDoPoder::Tras) == "tras+especial" && TextoDoComandoDaFinalizacao(EComandoDeFinalizacao::Frente) == "frente+agarrar");
    for (const std::string& C : {TextoDoComandoDoPoder(EComandoDoPoder::Parado), TextoDoComandoDoPoder(EComandoDoPoder::Frente),
                                 TextoDoComandoDaFinalizacao(EComandoDeFinalizacao::Agarrar), TextoDoComandoDaFinalizacao(EComandoDeFinalizacao::Especial)})
        CONFERIR(PassosDoComando(C, Passos));

    std::vector<std::string> Erros;
    const std::vector<FLinhaDaLista> Linhas = LerListaDeGolpes(LerArquivo("Data/ListaDeGolpes.csv"), Erros);
    // 18 linhas: o chute é uma por monge (o do Long empurra, a varrida do Shen pega os dois lados).
    CONFERIR(Erros.empty() && Linhas.size() == 18);
    std::vector<FGolpe> Golpes = LerGolpes(LerArquivo("Data/Golpes.csv"), Erros);
    const std::vector<FGolpe> DosPoderes = LerGolpes(LerArquivo("Data/GolpesDosPoderes.csv"), Erros);
    Golpes.insert(Golpes.end(), DosPoderes.begin(), DosPoderes.end());
    const std::vector<FPoder> Poderes = LerPoderes(LerArquivo("Data/Poderes.csv"), Erros);
    const std::vector<FFinalizacao> Finalizacoes = LerFinalizacoes(LerArquivo("Data/Finalizacoes.csv"), Erros);
    CONFERIR(Erros.empty());
    CONFERIR(!Finalizacoes.empty() && !Finalizacoes[0].Descricao.empty());

    for (const char* Monge : {"long", "shen"})
    {
        const std::vector<FEntradaDaLista> Capitulo1 = MontarListaDeGolpes(Linhas, Poderes, Golpes, Finalizacoes, Monge, 1);
        CONFERIR(Capitulo1.size() == 17 + 3 + 4 + 5);
        // Na ordem dos grupos; todo comando é legível e todo poder tem nome e custo.
        int GrupoAntes = 0, Trancados = 0;
        for (const FEntradaDaLista& E : Capitulo1)
        {
            CONFERIR(static_cast<int>(E.Grupo) >= GrupoAntes);
            GrupoAntes = static_cast<int>(E.Grupo);
            CONFERIR(PassosDoComando(E.Comando, Passos) && !E.Nome.empty() && !E.Descricao.empty());
            if (E.Grupo == EGrupoDaLista::Poderes) CONFERIR(E.Descricao.find("de chi") != std::string::npos);
            if (!E.Liberado) ++Trancados;
        }
        CONFERIR(Trancados == 2);
        CONFERIR(Capitulo1.front().Grupo == EGrupoDaLista::Basicos && Capitulo1.back().Grupo == EGrupoDaLista::Juntos);
        int TrancadosNo3 = 0;
        for (const FEntradaDaLista& E : MontarListaDeGolpes(Linhas, Poderes, Golpes, Finalizacoes, Monge, 3))
            if (!E.Liberado) ++TrancadosNo3;
        CONFERIR(TrancadosNo3 == 0);
        // Fase 0 é a sala de treino: tudo liberado, como no jogo.
        int TrancadosNo0 = 0;
        for (const FEntradaDaLista& E : MontarListaDeGolpes(Linhas, Poderes, Golpes, Finalizacoes, Monge, 0))
            if (!E.Liberado) ++TrancadosNo0;
        CONFERIR(TrancadosNo0 == 0);
    }
    const std::vector<FEntradaDaLista> Long = MontarListaDeGolpes(Linhas, Poderes, Golpes, Finalizacoes, "long", 2);
    bool TemSopro = false, TemShen = false;
    for (const FEntradaDaLista& E : Long)
    {
        TemSopro = TemSopro || (E.Nome == "Sopro do Dragão" && E.Comando == "especial" && E.Liberado);
        TemShen = TemShen || E.Nome == "Tempestade do Bastão" || E.Nome == "Golpe do Pilão";
    }
    CONFERIR(TemSopro && !TemShen);

    // Linhas ruins.
    std::vector<std::string> ErrosRuins;
    const std::vector<FLinhaDaLista> Ruins = LerListaDeGolpes(
        "Lutador,Grupo,Nome,Comando,Descricao\n"
        "todos,poderes,X,soco,Y\n"
        "todos,basicos,X,voadora,Y\n"
        "todos,basicos,,soco,Y\n"
        "long,juntos,Bom,,Sem botão\n", ErrosRuins);
    CONFERIR(Ruins.size() == 1 && ErrosRuins.size() == 3);
    CONFERIR(ErrosRuins.size() == 3 && ErrosRuins[0].rfind("linha 2:", 0) == 0);
}

void CorrerEInvestida()
{
    CasoAtual = "correr e investida";
    FCorrida C;
    // Empurrar até o fim por TempoParaCorrer: corre (e avisa só no quadro em que muda).
    CONFERIR(!AvancarCorrida(C, 1.f, true, 0.2f) && !C.Correndo);
    CONFERIR(AvancarCorrida(C, 1.f, true, 0.1f) && C.Correndo);
    CONFERIR(!AvancarCorrida(C, 0.95f, true, 0.5f) && C.Correndo);
    // Afrouxar o analógico para.
    CONFERIR(AvancarCorrida(C, 0.5f, true, 0.016f) && !C.Correndo && C.Empurrando == 0.f);
    // Meio empurrado nunca corre; não poder andar zera a conta.
    for (int I = 0; I < 60; ++I) AvancarCorrida(C, 0.8f, true, 0.1f);
    CONFERIR(!C.Correndo);
    AvancarCorrida(C, 1.f, true, 0.25f);
    CONFERIR(!AvancarCorrida(C, 1.f, false, 0.1f) && C.Empurrando == 0.f);
    CONFERIR(!AvancarCorrida(C, 1.f, true, -1.f) && C.Empurrando == 0.f);
    AvancarCorrida(C, 1.f, true, 1.f);
    CONFERIR(PararCorrida(C) && !C.Correndo && !PararCorrida(C));

    // A razão vem da tabela; sem corrida (inimigo) é 1.
    std::vector<std::string> Erros;
    const std::vector<FLutador> Lutadores = LerLutadores(LerArquivo("Data/Lutadores.csv"), Erros);
    const FLutador* Long = AcharLutador(Lutadores, "long");
    const FLutador* Shen = AcharLutador(Lutadores, "shen");
    const FLutador* Sombra = AcharLutador(Lutadores, "sombra");
    CONFERIR(Long && Shen && Sombra);
    if (Long && Shen && Sombra)
    {
        PERTO(RazaoDaCorrida(*Long), 1075.f / 625.f);
        CONFERIR(RazaoDaCorrida(*Shen) > 1.5f && RazaoDaCorrida(*Sombra) == 1.f);
    }
    FLutador Ruim;
    Ruim.Velocidade = 0.f;
    Ruim.Corrida = 500.f;
    CONFERIR(RazaoDaCorrida(Ruim) == 1.f);

    PERTO(VelocidadeDoMonge(450.f, 1.72f, false, false), 450.f);
    PERTO(VelocidadeDoMonge(450.f, 1.72f, true, false), 450.f * 1.72f);
    PERTO(VelocidadeDoMonge(450.f, 1.72f, true, true), 450.f * 1.72f * RapidezNaFuria);
    PERTO(VelocidadeDoMonge(450.f, 0.5f, true, false), 450.f);

    CONFERIR(GolpeDoSoco(false, false) == "soco1" && GolpeDoSoco(false, true) == "investida" && GolpeDoSoco(true, true) == "chuteAereo");
    CONFERIR(GolpeDoChute(false, false) == "chute" && GolpeDoChute(false, true) == "investida" && GolpeDoChute(true, false) == "chuteAereo");
    // Os dois monges têm a investida na tabela (é ela que o botão chama).
    const std::vector<FGolpe> Golpes = LerGolpes(LerArquivo("Data/Golpes.csv"), Erros);
    CONFERIR(AcharGolpe(Golpes, "long.investida") && AcharGolpe(Golpes, "shen.investida"));
}

void FuriaECouracado()
{
    CasoAtual = "fúria e couraçado";
    FAcertoEntrada Leve;
    Leve.Dano = 5.f;
    FAcertoEntrada Lanca = Leve;
    Lanca.Lanca = 1400.f;
    FAcertoEntrada Derruba = Leve;
    Derruba.Derruba = true;
    FAlvo Furia;
    Furia.Lado = ELado::Jogador;
    Furia.Inabalavel = true;
    // Na Fúria, parado ou andando: nada o tira do lugar, mas o dano entra.
    for (const FAcertoEntrada& G : {Leve, Lanca, Derruba})
    {
        const FAcertoResultado R = ResolverAcerto(G, Furia, FDificuldade::Normal());
        CONFERIR(R.Reacao == EReacao::Aguentou && R.DanoAplicado > 0.f && R.VelocidadeVertical == 0.f);
    }
    // Mata do mesmo jeito; defendendo, defende; no ar, quica.
    Furia.Vida = 3.f;
    CONFERIR(ResolverAcerto(Leve, Furia, FDificuldade::Normal()).Reacao == EReacao::Morto);
    Furia.Vida = 100.f;
    Furia.Defendendo = true;
    CONFERIR(ResolverAcerto(Lanca, Furia, FDificuldade::Normal()).Reacao == EReacao::Bloqueou);
    Furia.Defendendo = false;
    Furia.NoAr = true;
    CONFERIR(ResolverAcerto(Lanca, Furia, FDificuldade::Normal()).Reacao == EReacao::Lancado);

    // Couraçado: golpe leve não faz cambalear nem parado; o que derruba ou lança, sim.
    FAlvo Couracado;
    Couracado.Firme = true;
    CONFERIR(ResolverAcerto(Leve, Couracado, FDificuldade::Normal()).Reacao == EReacao::Aguentou);
    CONFERIR(ResolverAcerto(Derruba, Couracado, FDificuldade::Normal()).Reacao == EReacao::Derrubado);
    CONFERIR(ResolverAcerto(Lanca, Couracado, FDificuldade::Normal()).Reacao == EReacao::Lancado);
    // O Bruto (armadura) continua: só aguenta atacando.
    FAlvo Bruto;
    Bruto.Armadura = true;
    CONFERIR(ResolverAcerto(Leve, Bruto, FDificuldade::Normal()).Reacao == EReacao::Atingido);
    Bruto.Atacando = true;
    CONFERIR(ResolverAcerto(Leve, Bruto, FDificuldade::Normal()).Reacao == EReacao::Aguentou);
}

void PassoDaEsquiva()
{
    CasoAtual = "passo da esquiva";
    FEsquiva E;
    CONFERIR(!EsquivaAndando(E));
    CONFERIR(ComecarEsquiva(E) && EsquivaAndando(E));
    // Andando com a velocidade cheia até o fim da invulnerabilidade, cobre a distância da bíblia.
    float Andou = 0.f;
    for (int I = 0; I < 60; ++I)
    {
        if (EsquivaAndando(E)) Andou += VelocidadeDaEsquiva() / 60.f;
        AvancarEsquiva(E, 1.f / 60.f);
    }
    CONFERIR(std::fabs(Andou - DistanciaDaEsquiva) < VelocidadeDaEsquiva() / 60.f + 0.01f);
    CONFERIR(!EsquivaAndando(E));
}

void CercoDe360()
{
    CasoAtual = "cerco de 360";
    // Um ou dois: os dois lados da tela.
    CONFERIR((VagasDoCerco(0) == std::vector<float>{0.f, 180.f}) && (VagasDoCerco(1) == std::vector<float>{0.f, 180.f}));
    CONFERIR(VagasDoCerco(2).size() == 2);
    // Mais: espaçadas por igual, sempre com uma vaga em cada lado da tela.
    for (int N = 2; N <= 8; ++N)
    {
        const std::vector<float> V = VagasDoCerco(N);
        CONFERIR(static_cast<int>(V.size()) == N);
        bool Direita = false, Esquerda = false;
        float MenorEspaco = 360.f;
        for (size_t I = 0; I < V.size(); ++I)
        {
            CONFERIR(V[I] >= 0.f && V[I] < 360.f);
            for (size_t J = I + 1; J < V.size(); ++J) MenorEspaco = std::min(MenorEspaco, DistanciaAngular(V[I], V[J]));
        }
        for (const float A : V)
        {
            Direita = Direita || DistanciaAngular(A, 0.f) <= 180.f / N + 0.01f;
            Esquerda = Esquerda || DistanciaAngular(A, 180.f) <= 180.f / N + 0.01f;
        }
        PERTO(MenorEspaco, 360.f / N);
        CONFERIR(Direita && Esquerda);
    }
    PERTO(DistanciaAngular(350.f, 10.f), 20.f);
    PERTO(DistanciaAngular(-90.f, 270.f), 0.f);

    // Cada um na vaga mais perto de onde está; ninguém atravessa o monge.
    const std::vector<float> Quatro = VagasDoCerco(4);     // 0, 90, 180, 270
    std::vector<int> Vagas = DistribuirVagas({10.f, 170.f, 100.f, 260.f}, Quatro);
    CONFERIR((Vagas == std::vector<int>{0, 2, 1, 3}));
    // Dois do mesmo lado: o mais perto fica, o outro pega a vaga vizinha, não a do outro lado.
    Vagas = DistribuirVagas({5.f, 20.f}, VagasDoCerco(2));
    CONFERIR((Vagas == std::vector<int>{0, 1}));
    Vagas = DistribuirVagas({5.f, 20.f, 40.f}, VagasDoCerco(3));     // 90, 210, 330
    CONFERIR(Vagas.size() == 3 && Vagas[0] != Vagas[1] && Vagas[1] != Vagas[2] && Vagas[0] != Vagas[2]);
    CONFERIR(DistribuirVagas({}, VagasDoCerco(0)).empty());

    // Ângulos no mundo (eixos da Unreal): a direita da tela é o eixo; para dentro (longe da câmera de yaw -90, -Y) é 90.
    const FPlano X{1.f, 0.f};
    PERTO(AnguloEmVolta(FPlano{3.f, 0.f}, X), 0.f);
    PERTO(AnguloEmVolta(FPlano{0.f, 2.f}, X), 270.f);
    PERTO(AnguloEmVolta(FPlano{-1.f, 0.f}, X), 180.f);
    PERTO(AnguloEmVolta(FPlano{0.f, -1.f}, X), 90.f);
    // Câmera girada: a direita da tela é o Y do mundo.
    const FPlano Y{0.f, 5.f};
    PERTO(AnguloEmVolta(FPlano{0.f, 1.f}, Y), 0.f);
    PERTO(AnguloEmVolta(FPlano{-1.f, 0.f}, Y), 270.f);
    for (const float G : {0.f, 45.f, 90.f, 200.f, 315.f})
    {
        const FPlano D = DirecaoDaVaga(G, Y);
        PERTO(D.X * D.X + D.Y * D.Y, 1.f);
        PERTO(DistanciaAngular(AnguloEmVolta(D, Y), G), 0.f);
    }

    // O contorno: vaga perto vai direto; longe, 45° por vez pelo lado mais curto, sem cortar pelo monge.
    PERTO(AnguloAteAVaga(0.f, 30.f), 30.f);
    PERTO(AnguloAteAVaga(350.f, 10.f), 10.f);
    PERTO(AnguloAteAVaga(0.f, 90.f), 45.f);
    PERTO(AnguloAteAVaga(0.f, 270.f), 315.f);
    PERTO(AnguloAteAVaga(10.f, 200.f), 325.f);
    PERTO(AnguloAteAVaga(0.f, 180.f), 45.f);       // empate: sempre o mesmo sentido
    // Passo a passo, chega na vaga do outro lado em quatro passos, sempre andando 45°.
    float Agora = 0.f;
    int Passos = 0;
    while (DistanciaAngular(Agora, 180.f) > 0.01f && Passos < 10)
    {
        const float Proximo = AnguloAteAVaga(Agora, 180.f);
        CONFERIR(DistanciaAngular(Agora, Proximo) <= PassoNoArco + 0.01f);
        Agora = Proximo;
        ++Passos;
    }
    CONFERIR(Passos == 4);
    // O raio: quem vem de longe fecha até a vaga + 1 m; quem está dentro abre até a vaga.
    PERTO(RaioDoContorno(800.f, 200.f), 300.f);
    PERTO(RaioDoContorno(150.f, 200.f), 200.f);
    PERTO(RaioDoContorno(250.f, 200.f), 250.f);
    // O atirador fica no lado da tela em que está.
    PERTO(VagaDoAtirador(100.f), 180.f);
    PERTO(VagaDoAtirador(260.f), 180.f);
    PERTO(VagaDoAtirador(80.f), 0.f);
    PERTO(VagaDoAtirador(300.f), 0.f);

    // O corpo comprido (o lobo): ocupa um traço no chão, e não só o ponto do meio.
    const auto Corpo = [](float PX, float PY, float FX, float FY, float Cede = 0.5f)
    { return FCorpoNoChao{FPlano{PX, PY}, FPlano{FX, FY}, 75.f, 12.f, 26.f, Cede}; };
    const FCorpoNoChao Eu = Corpo(0.f, 0.f, 1.f, 0.f);
    // Sozinho, ou lado a lado com folga, ninguém sai do lugar.
    PERTO(EmpurraoEntreCorpos(Eu, {}).X, 0.f);
    PERTO(EmpurraoEntreCorpos(Eu, {Corpo(0.f, 60.f, 1.f, 0.f)}).Y, 0.f);
    // Lado a lado e perto demais: cada um cede metade do que falta, para lados contrários.
    PERTO(EmpurraoEntreCorpos(Eu, {Corpo(0.f, 32.f, 1.f, 0.f)}).Y, -10.f);
    PERTO(EmpurraoEntreCorpos(Corpo(0.f, 32.f, 1.f, 0.f), {Eu}).Y, 10.f);
    // Focinho contra focinho, com os meios longe um do outro: os corpos se atravessam assim mesmo.
    CONFERIR(EmpurraoEntreCorpos(Eu, {Corpo(150.f, 0.f, -1.f, 0.f)}).X < -10.f);
    // O monge é um ponto grosso e não cede: quem sai da frente é o lobo, inteiro.
    const FCorpoNoChao MongeParado{FPlano{120.f, 0.f}, FPlano{1.f, 0.f}, 0.f, 0.f, 35.f, 1.f};
    PERTO(EmpurraoEntreCorpos(Eu, {MongeParado}).X, -16.f);
    // Cruzados em X: saem de lado, um para cada lado, e nunca ficam presos.
    const FCorpoNoChao Cruza = Corpo(30.f, -30.f, 0.f, 1.f);
    const FPlano MeuCruzado = EmpurraoEntreCorpos(Eu, {Cruza}), DeleCruzado = EmpurraoEntreCorpos(Cruza, {Eu});
    CONFERIR(std::fabs(MeuCruzado.X) + std::fabs(MeuCruzado.Y) > 1.f);
    CONFERIR(MeuCruzado.X * DeleCruzado.X + MeuCruzado.Y * DeleCruzado.Y < 0.f);
    // No mesmo lugar e virados igual, dois corpos também se separam.
    const FCorpoNoChao EmCima = Corpo(0.f, 0.5f, 1.f, 0.f);
    CONFERIR(EmpurraoEntreCorpos(Eu, {EmCima}).Y < 0.f && EmpurraoEntreCorpos(EmCima, {Eu}).Y > 0.f);
}

void Santuario()
{
    CasoAtual = "santuário";
    CONFERIR(TemSantuario(1, 2) && TemSantuario(3, 4));
    CONFERIR(!TemSantuario(4, 0) && !TemSantuario(4, 5) && !TemSantuario(0, 1) && !TemSantuario(2, 0) && !TemSantuario(2, 4));
    CONFERIR(!TemSantuario(FaseDaSobrevivencia, 0));

    FTelaDeResultado T = ComecarSantuario(0b101);     // jogadores 0 e 2
    // O botão que fechou o resultado não pula o santuário.
    CONFERIR(!SeguirNoSantuario(T, 0));
    CONFERIR(!AvancarSantuario(T, MinimoNoSantuario));
    CONFERIR(SeguirNoSantuario(T, 0) && !SeguirNoSantuario(T, 0) && !SeguirNoSantuario(T, 1));
    CONFERIR(!AvancarSantuario(T, 1.f));
    // Voltar atrás para comprar mais; depois os dois seguem e fecha.
    CONFERIR(VoltarNoSantuario(T, 0) && !VoltarNoSantuario(T, 0) && !VoltarNoSantuario(T, 2));
    CONFERIR(SeguirNoSantuario(T, 2) && !AvancarSantuario(T, 0.1f));
    CONFERIR(SeguirNoSantuario(T, 0) && AvancarSantuario(T, 0.f));
    // Ninguém prende o grupo para sempre; tempo negativo não volta o relógio.
    FTelaDeResultado Parado = ComecarSantuario(0b1);
    CONFERIR(!AvancarSantuario(Parado, -50.f) && Parado.Tempo == 0.f);
    CONFERIR(!AvancarSantuario(Parado, MaximoNoSantuario - 1.f) && AvancarSantuario(Parado, 1.f));
    CONFERIR(!SeguirNoSantuario(Parado, -1) && !SeguirNoSantuario(Parado, 40) && !VoltarNoSantuario(Parado, 40));

    // A coluna de cada um: uma linha por santuário aberto (duas habilidades lado a lado) e, embaixo, as melhorias.
    // Abre na habilidade do santuário de agora.
    FCursorDoSantuario C = ComecarCursor(2);
    CONFERIR(C.Linha == 1 && C.Lado == 0);
    CONFERIR(AndarNoSantuario(C, 2, 4, 1.f, 0.f) && C.Linha == 1 && C.Lado == 1);
    CONFERIR(!AndarNoSantuario(C, 2, 4, 1.f, 0.f) && C.Lado == 1);               // na ponta, para
    CONFERIR(AndarNoSantuario(C, 2, 4, 0.f, 1.f) && C.Linha == 0 && C.Lado == 1);  // para cima, na mesma coluna
    CONFERIR(!AndarNoSantuario(C, 2, 4, 0.f, 1.f) && C.Linha == 0);
    CONFERIR(AndarNoSantuario(C, 2, 4, 0.2f, -0.9f) && AndarNoSantuario(C, 2, 4, 0.f, -1.f) && C.Linha == 2);
    CONFERIR(!AndarNoSantuario(C, 2, 4, -1.f, 0.f) && C.Linha == 2 && C.Lado == 1);  // a melhoria não tem lados
    for (int I = 0; I < 9; ++I) AndarNoSantuario(C, 2, 4, 0.f, -1.f);
    CONFERIR(C.Linha == 5);
    CONFERIR(!AndarNoSantuario(C, 2, 4, 0.f, 0.f));
    // Sem a tabela das habilidades, só as melhorias; sem nada, o cursor não anda.
    FCursorDoSantuario Vazio = ComecarCursor(0);
    CONFERIR(Vazio.Linha == 0 && !AndarNoSantuario(Vazio, 0, 0, 0.f, -1.f) && Vazio.Linha == 0);
    CONFERIR(AndarNoSantuario(Vazio, 0, 4, 0.f, -1.f) && Vazio.Linha == 1);

    // Seguir sem escolher a habilidade: avisa uma vez; apertando de novo, segue.
    FTelaDeResultado Aviso = ComecarSantuario(0b11);
    CONFERIR(!AvisarAntesDeSeguir(Aviso, 0, false));                             // cedo demais: nem aviso
    AvancarSantuario(Aviso, MinimoNoSantuario);
    CONFERIR(!AvisarAntesDeSeguir(Aviso, 0, true));                              // quem escolheu segue direto
    CONFERIR(AvisarAntesDeSeguir(Aviso, 0, false) && !AvisarAntesDeSeguir(Aviso, 0, false));
    CONFERIR(AvisarAntesDeSeguir(Aviso, 1, false));                              // cada um com o seu aviso
    CONFERIR(!AvisarAntesDeSeguir(Aviso, 2, false) && !AvisarAntesDeSeguir(Aviso, -1, false));
}

// O "trás + RT" vale pelo olhar de antes de o monge virar, por um instante.
static void ParaTrasDoPoder()
{
    CasoAtual = "para trás do poder";
    {
        // No jogo, o monge vira antes de a memória anotar: no quadro em que a mira chega ele já andou 15°. O que vale é o quadro
        // anterior, senão o poder sai torto (1,1 m de erro num alvo a 4,2 m).
        FOlharAntesDaMira V;
        float VX = 0.f, VY = 0.f;
        AnotarOlharDaMira(V, 0.f, 0.f, 1.f, 0.f, 0.016f);
        AnotarOlharDaMira(V, -1.f, 0.f, 0.966f, -0.259f, 0.016f);
        OlharParaOComando(V, 0.866f, -0.5f, VX, VY);
        CONFERIR(VX > 0.999f && std::fabs(VY) < 0.01f);
        // Mira que salta para outro lado, com ele já parado naquela: a mesma coisa.
        for (int i = 0; i < 60; ++i) AnotarOlharDaMira(V, -1.f, 0.f, -1.f, 0.f, 0.016f);
        AnotarOlharDaMira(V, 0.f, 1.f, -0.966f, 0.259f, 0.016f);
        OlharParaOComando(V, -0.866f, 0.5f, VX, VY);
        CONFERIR(VX < -0.999f && std::fabs(VY) < 0.01f);
    }
    FOlharAntesDaMira M;
    float X = 0.f, Y = 0.f;
    // Solto, olhando para +X: o olhar acompanha.
    AnotarOlharDaMira(M, 0.f, 0.f, 1.f, 0.f, 0.016f);
    CONFERIR(!M.ComMira);
    // Puxa para trás (-X): guarda o olhar +X; o monge vira em seguida.
    AnotarOlharDaMira(M, -1.f, 0.f, 1.f, 0.f, 0.016f);
    CONFERIR(M.ComMira);
    AnotarOlharDaMira(M, -1.f, 0.f, -1.f, 0.f, 0.2f);      // já virou
    OlharParaOComando(M, -1.f, 0.f, X, Y);
    PERTO(X, 1.f);
    CONFERIR(ComandoDoPoder(-1.f * X, 1.f) == EComandoDoPoder::Tras);
    // Segurando além da janela: vale o olhar de agora (virou), e a mira é frente.
    AnotarOlharDaMira(M, -1.f, 0.f, -1.f, 0.f, 0.3f);
    OlharParaOComando(M, -1.f, 0.f, X, Y);
    PERTO(X, -1.f);
    // Mudar a mira de lado recomeça a janela com o olhar de então.
    AnotarOlharDaMira(M, 0.f, 1.f, -1.f, 0.f, 0.016f);
    CONFERIR(M.Idade == 0.f);
    OlharParaOComando(M, 0.f, 1.f, X, Y);
    PERTO(X, -1.f);
    // Parada além da janela: o olhar guardado vira o de agora.
    AnotarOlharDaMira(M, 0.f, 1.f, 0.f, 1.f, 0.5f);
    OlharParaOComando(M, 0.f, 1.f, X, Y);
    PERTO(Y, 1.f);
    PERTO(M.Y, 1.f);
    // Girar o analógico devagar, por baixo, de +X até -X: o monge vira junto, mas vale o olhar de antes do giro.
    FOlharAntesDaMira G;
    AnotarOlharDaMira(G, 1.f, 0.f, 1.f, 0.f, 0.016f);
    for (int i = 0; i < 60; ++i) AnotarOlharDaMira(G, 1.f, 0.f, 1.f, 0.f, 0.016f);     // anda para a direita 1 s
    for (int i = 1; i <= 8; ++i)
    {
        const float A = -3.14159265f * static_cast<float>(i) / 8.f;                    // 22,5° por quadro
        AnotarOlharDaMira(G, std::cos(A), std::sin(A), std::cos(A), std::sin(A), 0.016f);
    }
    OlharParaOComando(G, -1.f, 0.f, X, Y);
    PERTO(X, 1.f);
    CONFERIR(ComandoDoPoder(-1.f * X, 1.f) == EComandoDoPoder::Tras);
    // O ruído do analógico parado não segura a janela aberta para sempre.
    FOlharAntesDaMira R;
    AnotarOlharDaMira(R, 1.f, 0.f, -1.f, 0.f, 0.016f);                               // de costas, puxa para +X
    for (int i = 0; i < 60; ++i)
        AnotarOlharDaMira(R, 1.f, (i % 2) ? 0.02f : -0.02f, 1.f, 0.f, 0.016f);           // já virou; ±1° de ruído
    OlharParaOComando(R, 1.f, 0.f, X, Y);
    PERTO(X, 1.f);
    // Mira fraca solta a memória; olhar nulo não estraga.
    AnotarOlharDaMira(M, 0.1f, 0.f, 0.f, 0.f, 0.016f);
    CONFERIR(!M.ComMira);
    OlharParaOComando(M, 0.f, 0.f, X, Y);
    PERTO(X * X + Y * Y, 1.f);
}

// Vasos: o golpe do monge quebra e solta o que o vaso guarda.
static void Vasos()
{
    CasoAtual = "vasos";
    FVaso V = NovoVaso(1);
    CONFERIR(GolpesQueFaltam(V) == 1);
    CONFERIR(!AcertarVaso(V, false));       // inimigo não quebra
    CONFERIR(V.Golpes == 0);
    CONFERIR(AcertarVaso(V, true));
    CONFERIR(V.Quebrado);
    CONFERIR(!AcertarVaso(V, true));        // quebra uma vez só
    CONFERIR(GolpesQueFaltam(V) == 0);
    FVaso Urna = NovoVaso(3);
    CONFERIR(!AcertarVaso(Urna, true));
    CONFERIR(!AcertarVaso(Urna, true));
    CONFERIR(GolpesQueFaltam(Urna) == 1);
    CONFERIR(AcertarVaso(Urna, true));
    CONFERIR(NovoVaso(0).Resistencia == 1);
    CONFERIR(NovoVaso(99).Resistencia == ResistenciaMaximaDoVaso);
    CONFERIR(ItemDoVaso(EConteudoDoVaso::Nada, true) == EItem::Nenhum);
    CONFERIR(ItemDoVaso(EConteudoDoVaso::Cha, false) == EItem::Cha);
    CONFERIR(ItemDoVaso(EConteudoDoVaso::Pergaminho, true) == EItem::Pergaminho);
    CONFERIR(ItemDoVaso(EConteudoDoVaso::Sorteado, true) == EItem::Cha);
    CONFERIR(ItemDoVaso(EConteudoDoVaso::Sorteado, false) == EItem::Pergaminho);
    // A conquista dos vasos conta pela medida "vasos" (a ponte soma uma por vaso quebrado).
    std::vector<std::string> Erros;
    bool TemConquista = false;
    for (const FConquista& C : LerConquistas(LerArquivo("Data/Conquistas.csv"), Erros))
        TemConquista = TemConquista || (C.Medida == "vasos" && C.Meta == 30);
    CONFERIR(TemConquista && Erros.empty());
}

// Anúncios, clarões e tremores do protótipo.
static void Anuncios()
{
    CasoAtual = "anúncios e clarões";
    CONFERIR(PassouMarcoDoCombo(4, 5));
    CONFERIR(PassouMarcoDoCombo(9, 11));     // dois acertos de uma vez (o giro) ainda anunciam o 10
    CONFERIR(!PassouMarcoDoCombo(5, 6));
    CONFERIR(!PassouMarcoDoCombo(5, 5));
    CONFERIR(!PassouMarcoDoCombo(7, 0));     // o combo caiu
    CONFERIR(!PassouMarcoDoCombo(0, 4));
    CONFERIR(TextoDoCombo(10) == "COMBO ×10");
    CONFERIR(TextoDoAnuncio(EAnuncio::Arremesso) == "ARREMESSO!");
    CONFERIR(TextoDoAnuncio(EAnuncio::Finalize) == "FINALIZE!");
    CONFERIR(TextoDoAnuncio(EAnuncio::Golpe).empty());
    CONFERIR(TextoDoEstilo(500) == "+500 ESTILO");
    CONFERIR(TextoDoEstilo(1500) == "+1.500 ESTILO");
    CONFERIR(TextoDoEstilo(0).empty());      // sem pontos, sem texto
    CONFERIR(TextoDoAnuncio(EAnuncio::Estilo).empty());
    for (EAnuncio A : { EAnuncio::Finalizacao, EAnuncio::Invocacao, EAnuncio::ChefeDerrotado, EAnuncio::CaminhoLivre })
        CONFERIR(!TextoDoAnuncio(A).empty());

    const FClarao Forte = DadosDoClarao(EClarao::AcertoForte);
    PERTO(Forte.Duracao, 0.12f);
    PERTO(OpacidadeDoClarao(Forte, 0.f, 1.f), 0.12f);
    PERTO(OpacidadeDoClarao(Forte, 0.12f, 1.f), 0.f);
    PERTO(OpacidadeDoClarao(Forte, 1.f, 1.f), 0.f);
    const FClarao Morte = DadosDoClarao(EClarao::MorteFinalizada);
    PERTO(OpacidadeDoClarao(Morte, 0.f, 1.f), 0.5f);
    PERTO(OpacidadeDoClarao(Morte, 0.f, 0.35f), 0.175f);    // clarões suaves
    PERTO(OpacidadeDoClarao(Morte, -1.f, 1.f), 0.5f);
    CONFERIR(Morte.Cor.R > Morte.Cor.G);
    PERTO(DadosDoClarao(EClarao::Finalizacao).Cor.R, 0.f);
    PERTO(DadosDoClarao(EClarao::FaseConcluida).Duracao, 0.4f);
    CONFERIR(OpacidadeDoClarao(Morte, 0.f, 5.f) <= OpacidadeMaximaDoClarao);
    CONFERIR(TremorDaChegadaDoChefe > TremorDaQuedaDoChefe && TremorDoArremessoNoChao < 1.f);
}

// Toda fala tem o nome de quem fala na legenda.
static void QuemFala()
{
    CasoAtual = "quem fala";
    std::vector<std::string> Erros;
    const std::vector<FQuemFala> Tabela = LerQuemFala(LerArquivo("Data/QuemFala.csv"), Erros);
    CONFERIR(Erros.empty());
    const std::vector<FCenaDaHistoria> Cenas = LerCenas(LerArquivo("Data/Cenas.csv"), Erros);
    for (const FFala& F : LerFalas(LerArquivo("Data/Falas.csv"), Cenas, Erros))
    {
        bool Tem = false;
        for (const FQuemFala& Q : Tabela) Tem = Tem || Q.Id == F.Quem;
        if (!Tem) std::printf("  sem nome em QuemFala.csv: %s\n", F.Quem.c_str());
        CONFERIR(Tem);
    }
    CONFERIR(NomeDeQuemFala(Tabela, "wu") == "Mestre Wu");
    CONFERIR(NomeDeQuemFala(Tabela, "ninguem") == "ninguem");
    std::vector<std::string> ErrosRuins;
    CONFERIR(LerQuemFala("Id,Nome\na,A\na,B\nb,\n", ErrosRuins).size() == 1 && ErrosRuins.size() == 2);
}

void ModoFoto()
{
    CasoAtual = "modo foto";
    FModoFoto F;
    const FPonto3 Centro{0, 0, 100};
    const FPonto3 Camera{-1000, 0, 600};
    // Fechado, nada responde.
    CONFERIR(!MoverFoto(F, 0, 1, 0, 0, 0.1f) && !AjustarFoto(F, 0, 1) && !AlternarPainelDaFoto(F, 0));
    AbrirModoFoto(F, 1, Centro, 0, Camera, 0, -28, 55);
    CONFERIR(F.Aberto && F.Dono == 1);
    PERTO(F.CampoDeVisao, 55.f);
    PERTO(F.Vinheta, VinhetaDaFoto);
    PERTO(RaioDestaFoto(F), RaioDaFoto);
    // Só o dono mexe.
    CONFERIR(!MoverFoto(F, 0, 1, 0, 0, 0.1f) && !GirarFoto(F, 2, 1, 0, 0.1f) && !MoverNoPainelDaFoto(F, 0, 1));
    CONFERIR(!MoverFoto(F, 1, 0, 0, 0, 0.1f));                    // parado não conta
    // Para a frente com a guinada 0 anda em X; com 90, em Y; a direita de 0 é +Y.
    CONFERIR(MoverFoto(F, 1, 1, 0, 0, 1.f));
    PERTO(F.Posicao.X, -1000.f + VelocidadeDaFoto);
    PERTO(F.Posicao.Y, 0.f);
    MoverFoto(F, 1, 0, 1, 0, 0.5f);
    PERTO(F.Posicao.Y, VelocidadeDaFoto * 0.5f);
    F.Guinada = 90;
    const float YAntes = F.Posicao.Y;
    MoverFoto(F, 1, 1, 0, 0, 0.2f);
    PERTO(F.Posicao.Y, YAntes + VelocidadeDaFoto * 0.2f);
    // O raio segura a câmera; o chão também.
    for (int I = 0; I < 100; ++I) MoverFoto(F, 1, 1, 0, 0, 0.1f);
    const float Dx = F.Posicao.X - Centro.X, Dy = F.Posicao.Y - Centro.Y, Dz = F.Posicao.Z - Centro.Z;
    PERTO(std::sqrt(Dx * Dx + Dy * Dy + Dz * Dz), RaioDaFoto);
    for (int I = 0; I < 100; ++I) MoverFoto(F, 1, 0, 0, -1, 0.1f);
    PERTO(F.Posicao.Z, AcimaDoChaoNaFoto);
    // Uma câmera que já abre longe ganha o raio dela.
    FModoFoto Longe;
    AbrirModoFoto(Longe, 0, Centro, 0, FPonto3{-2000, 0, 100}, 0, 0, 55);
    PERTO(RaioDestaFoto(Longe), 2000.f);
    MoverFoto(Longe, 0, -1, 0, 0, 0.5f);
    PERTO(Longe.Posicao.X, -2000.f);
    // O giro dá a volta na guinada e prende a inclinação.
    F.Guinada = 170;
    GirarFoto(F, 1, 1, 0, 0.5f);
    PERTO(F.Guinada, 170.f + GiroDaFoto * 0.5f - 360.f);
    for (int I = 0; I < 50; ++I) GirarFoto(F, 1, 0, 1, 0.1f);
    PERTO(F.Inclinacao, InclinacaoMaximaDaFoto);
    // O painel dá a volta; cada item muda o seu valor.
    CONFERIR(AjusteMarcado(F) == EAjusteDaFoto::CampoDeVisao);
    MoverNoPainelDaFoto(F, 1, -1);
    CONFERIR(AjusteMarcado(F) == EAjusteDaFoto::Recentrar);
    MoverNoPainelDaFoto(F, 1, 1);
    for (int I = 0; I < 30; ++I) AjustarFoto(F, 1, -1);
    PERTO(F.CampoDeVisao, CampoMinimoDaFoto);
    CONFERIR(ValorDoAjusteDaFoto(F, EAjusteDaFoto::CampoDeVisao) == "20°");
    MoverNoPainelDaFoto(F, 1, 1);
    CONFERIR(AjusteMarcado(F) == EAjusteDaFoto::Desfoque);
    for (int I = 0; I < 3; ++I) AjustarFoto(F, 1, 1);
    PERTO(F.Desfoque, 0.3f);
    CONFERIR(ValorDoAjusteDaFoto(F, EAjusteDaFoto::Desfoque) == "30%");
    for (int I = 0; I < 20; ++I) AjustarFoto(F, 1, 1);
    PERTO(F.Desfoque, 1.f);
    PERTO(AberturaDaFoto(0), AberturaSemDesfoque);
    PERTO(AberturaDaFoto(1), AberturaComDesfoque);
    CONFERIR(AberturaDaFoto(0.5f) < AberturaSemDesfoque && AberturaDaFoto(0.5f) > AberturaComDesfoque);
    MoverNoPainelDaFoto(F, 1, 1);
    CONFERIR(ValorDoAjusteDaFoto(F, EAjusteDaFoto::Foco) == "Automático");
    // O foco automático é a distância até o ponto olhado.
    FModoFoto Perto;
    AbrirModoFoto(Perto, 0, Centro, 0, FPonto3{-300, 0, 500}, 0, 0, 55);
    PERTO(DistanciaDoFoco(Perto), 500.f);
    AjustarFoto(F, 1, -1);
    PERTO(F.Foco, 0.f);
    AjustarFoto(F, 1, 1);
    AjustarFoto(F, 1, 1);
    PERTO(DistanciaDoFoco(F), 2.f * PassoDoFoco);
    CONFERIR(ValorDoAjusteDaFoto(F, EAjusteDaFoto::Foco) == "1.0 m");
    MoverNoPainelDaFoto(F, 1, 1);
    CONFERIR(AjusteMarcado(F) == EAjusteDaFoto::Filtro);
    AjustarFoto(F, 1, -1);
    CONFERIR(F.Filtro == EFiltroDaFoto::Inverno && ValorDoAjusteDaFoto(F, EAjusteDaFoto::Filtro) == "Inverno");
    AjustarFoto(F, 1, 1);
    AjustarFoto(F, 1, 1);
    CONFERIR(F.Filtro == EFiltroDaFoto::PretoEBranco);
    PERTO(DadosDoFiltro(F.Filtro).Saturacao, 0.f);
    PERTO(DadosDoFiltro(EFiltroDaFoto::Natural).Contraste, 1.f);
    CONFERIR(DadosDoFiltro(EFiltroDaFoto::Nanquim).Contraste > 1.5f && DadosDoFiltro(EFiltroDaFoto::Sepia).B < 1.f);
    for (int I = 0; I < QuantosFiltrosDaFoto; ++I)
    {
        CONFERIR(!NomeDoFiltroDaFoto(static_cast<EFiltroDaFoto>(I)).empty());
    }
    MoverNoPainelDaFoto(F, 1, 1);
    for (int I = 0; I < 20; ++I) AjustarFoto(F, 1, -1);
    PERTO(F.Vinheta, 0.f);
    CONFERIR(ValorDoAjusteDaFoto(F, EAjusteDaFoto::Vinheta) == "0%");
    MoverNoPainelDaFoto(F, 1, 1);
    for (int I = 0; I < 20; ++I) AjustarFoto(F, 1, 1);
    PERTO(F.Rolagem, RolagemMaximaDaFoto);
    for (int I = 0; I < QuantosAjustesDaFoto; ++I)
    {
        CONFERIR(!NomeDoAjusteDaFoto(static_cast<EAjusteDaFoto>(I)).empty());
    }
    // Recentrar devolve a câmera e mantém filtro e desfoque.
    MoverNoPainelDaFoto(F, 1, 1);
    CONFERIR(AjusteMarcado(F) == EAjusteDaFoto::Recentrar && ValorDoAjusteDaFoto(F, EAjusteDaFoto::Recentrar).empty());
    CONFERIR(AjustarFoto(F, 1, 1));
    PERTO(F.Posicao.X, Camera.X);
    PERTO(F.Posicao.Z, Camera.Z);
    PERTO(F.Guinada, 0.f);
    PERTO(F.Inclinacao, -28.f);
    PERTO(F.CampoDeVisao, 55.f);
    PERTO(F.Rolagem, 0.f);
    CONFERIR(F.Filtro == EFiltroDaFoto::PretoEBranco);
    PERTO(F.Desfoque, 1.f);
    // Confirmar esconde e mostra o painel; fechar zera tudo.
    CONFERIR(AlternarPainelDaFoto(F, 1) && F.PainelEscondido);
    AlternarPainelDaFoto(F, 1);
    CONFERIR(!F.PainelEscondido);
    FecharModoFoto(F);
    CONFERIR(!F.Aberto && F.Dono == -1 && F.Filtro == EFiltroDaFoto::Natural);
}

void Carregamento()
{
    CasoAtual = "carregamento";
    std::vector<std::string> Erros;
    const std::vector<FFraseDeCarregamento> Todas = LerFrasesDeCarregamento(LerArquivo("Data/Carregamento.csv"), Erros);
    CONFERIR(Erros.empty());
    CONFERIR(Todas.size() >= 20);
    // Toda fase de Data/Fases.csv tem frase sua, e toda frase de fase aponta uma fase que existe.
    const std::vector<FFase> Fases = LerFases(LerArquivo("Data/Fases.csv"), Erros);
    CONFERIR(Erros.empty() && !Fases.empty());
    for (const FFase& Fase : Fases)
    {
        bool TemSua = false;
        for (const FFraseDeCarregamento& F : Todas) TemSua = TemSua || F.Fase == Fase.Numero;
        CONFERIR(TemSua);
    }
    const char* Marcas[] = {"{soco}", "{chute}", "{defesa}", "{direcional}", "{agarrar}", "{poder}", "{furia}", "{mover}", "{provocar}"};
    int Conselhos = 0;
    for (const FFraseDeCarregamento& F : Todas)
    {
        CONFERIR(F.Fase == FraseDeTodasAsFases || AcharFase(Fases, F.Fase) != nullptr);
        Conselhos += F.Tipo == ETipoDaFrase::Conselho ? 1 : 0;
        // Só as marcas de botão que a interface das dicas conhece.
        for (size_t Abre = F.Texto.find('{'); Abre != std::string::npos; Abre = F.Texto.find('{', Abre + 1))
        {
            const std::string Marca = F.Texto.substr(Abre, F.Texto.find('}', Abre) - Abre + 1);
            bool Conhecida = false;
            for (const char* M : Marcas) Conhecida = Conhecida || Marca == M;
            CONFERIR(Conhecida);
        }
        // Cabe no tempo máximo de leitura (texto longo demais some antes de ser lido).
        CONFERIR(TempoDeLeitura(F.Texto) < LeituraMaximaDoCarregamento);
    }
    CONFERIR(Conselhos >= 5);
    // Sorteio entre as da fase e as de todas; a última não se repete.
    const std::string Csv = "Id,Fase,Tipo,Texto\na,1,historia,Um\nb,todas,conselho,Dois\nc,2,historia,Três\n";
    const std::vector<FFraseDeCarregamento> Poucas = LerFrasesDeCarregamento(Csv, Erros);
    CONFERIR(Erros.empty() && Poucas.size() == 3);
    CONFERIR(FrasesDaFase(Poucas, 1).size() == 2 && FrasesDaFase(Poucas, 7).size() == 1);
    CONFERIR(EscolherFraseDeCarregamento(Poucas, 1, "", 0)->Id == "a");
    CONFERIR(EscolherFraseDeCarregamento(Poucas, 1, "", 3)->Id == "b");
    for (unsigned S = 0; S < 6; ++S)
    {
        CONFERIR(EscolherFraseDeCarregamento(Poucas, 1, "a", S)->Id == "b");
    }
    CONFERIR(EscolherFraseDeCarregamento(Poucas, 7, "b", 5)->Id == "b");      // só uma: repete
    CONFERIR(EscolherFraseDeCarregamento(std::vector<FFraseDeCarregamento>(), 1, "", 0) == nullptr);
    // Só as de todas (prólogo pendente, desafios): a da fase não sai, nem repetindo a última.
    for (unsigned S = 0; S < 6; ++S)
    {
        CONFERIR(EscolherFraseDeCarregamento(Poucas, 1, "", S, true)->Id == "b");
        CONFERIR(EscolherFraseDeCarregamento(Poucas, 1, "b", S, true)->Id == "b");
    }
    // Erros: tipo, fase, id repetido, texto vazio.
    Erros.clear();
    LerFrasesDeCarregamento("Id,Fase,Tipo,Texto\nx,1,lenda,A\ny,meio,conselho,B\nz,1.5,conselho,C\nw,1,conselho,D\nw,2,conselho,E\nv,1,conselho,\n", Erros);
    CONFERIR(Erros.size() == 5);
    // O tempo de ler da legenda, entre os limites da tela.
    PERTO(TempoDoCarregamento("ã"), LeituraMinimaDoCarregamento);
    PERTO(TempoDoCarregamento(std::string(90, 'a')), TempoDeLeitura(std::string(90, 'a')));
    std::string Acentos;
    for (int I = 0; I < 90; ++I) Acentos += "ç";
    PERTO(TempoDoCarregamento(Acentos), TempoDoCarregamento(std::string(90, 'a')));
    PERTO(TempoDoCarregamento(std::string(1000, 'a')), LeituraMaximaDoCarregamento);
}

void Provocacao()
{
    CasoAtual = "provocação";
    FProvocacao P;
    CONFERIR(PodeProvocar(P, true) && !PodeProvocar(P, false));
    // Puxa os mais perto, sem chefe, sem quem não pode trocar, dentro do raio, até o máximo.
    std::vector<FPuxavel> Em;
    auto Pux = [](float D, bool Chefe = false, bool Pode = true) { FPuxavel X; X.Distancia = D; X.Chefe = Chefe; X.PodeTrocar = Pode; return X; };
    Em.push_back(Pux(900));
    Em.push_back(Pux(200, true));
    Em.push_back(Pux(300));
    Em.push_back(Pux(RaioDaProvocacao + 1));
    Em.push_back(Pux(100, false, false));
    Em.push_back(Pux(500));
    Em.push_back(Pux(400));
    Em.push_back(Pux(RaioDaProvocacao));
    const std::vector<int> Puxados = ComecarProvocacao(P, Em);
    CONFERIR(Puxados.size() == static_cast<size_t>(MaximoPuxadosPelaProvocacao));
    CONFERIR(Puxados[0] == 2 && Puxados[1] == 6 && Puxados[2] == 5 && Puxados[3] == 0);
    CONFERIR(P.Provocando && P.PuxouAlguem);
    PERTO(P.Recarga, RecargaDaProvocacao);
    CONFERIR(!PodeProvocar(P, true));                               // provocando
    // Aguentou até o fim: chi; acabou, mas a recarga segura a próxima.
    CONFERIR(TerminarProvocacao(P, true) == ChiDaProvocacao);
    CONFERIR(!P.Provocando && !PodeProvocar(P, true));
    CONFERIR(TerminarProvocacao(P, true) == 0);                     // terminar de novo não paga
    PassarRecargaDaProvocacao(P, RecargaDaProvocacao - 0.5f);
    CONFERIR(!PodeProvocar(P, true));
    PassarRecargaDaProvocacao(P, 1.f);
    PERTO(P.Recarga, 0.f);
    CONFERIR(PodeProvocar(P, true));
    // Apanhou no meio: sem chi. Ninguém em volta: sem chi (provocar o vento não enche).
    ComecarProvocacao(P, Em);
    CONFERIR(TerminarProvocacao(P, false) == 0);
    FProvocacao Sozinho;
    CONFERIR(ComecarProvocacao(Sozinho, {Pux(200, true), Pux(5000)}).empty() && !Sozinho.PuxouAlguem);
    CONFERIR(TerminarProvocacao(Sozinho, true) == 0);
    // O empate fica na ordem de entrada.
    FProvocacao Empate;
    const std::vector<int> Iguais = ComecarProvocacao(Empate, {Pux(300), Pux(300), Pux(100)});
    CONFERIR(Iguais.size() == 3 && Iguais[0] == 2 && Iguais[1] == 0 && Iguais[2] == 1);
    // A conquista conta pela medida "provocacoes" (a ponte soma uma por provocação que puxou alguém).
    std::vector<std::string> Erros;
    bool TemIsca = false;
    for (const FConquista& C : LerConquistas(LerArquivo("Data/Conquistas.csv"), Erros))
        TemIsca = TemIsca || (C.Medida == "provocacoes" && C.Meta == 25);
    CONFERIR(TemIsca && Erros.empty());
}

void CameraLentaDoFim()
{
    CasoAtual = "câmera lenta do fim";
    FCameraLenta L;
    PERTO(PesoDaCameraLenta(L), 0.f);
    PERTO(DilatacaoDaCameraLenta(L), 1.f);
    CONFERIR(!AvancarCameraLenta(L, 0.1f));
    // A do chefe: sobe suave, fica no ritmo, gira, desce e acaba no tempo.
    const FDadosDaCameraLenta Chefe = DadosDaCameraLenta(ECameraLenta::Chefe);
    CONFERIR(Chefe.MoveCamera && Chefe.Volta > 0 && Chefe.Ritmo < 1 && Chefe.Entrada + Chefe.Saida < Chefe.Duracao);
    CONFERIR(ComecarCameraLenta(L, ECameraLenta::Chefe));
    PERTO(PesoDaCameraLenta(L), 0.f);                         // no primeiro instante ainda não mudou nada
    PERTO(DilatacaoDaCameraLenta(L), 1.f);
    AvancarCameraLenta(L, Chefe.Entrada * 0.5f);
    PERTO(PesoDaCameraLenta(L), 0.5f);
    AvancarCameraLenta(L, Chefe.Entrada);
    PERTO(PesoDaCameraLenta(L), 1.f);
    PERTO(DilatacaoDaCameraLenta(L), Chefe.Ritmo);
    // A volta anda sempre para a frente e chega ao total no fim.
    float GiroAntes = GiroDaCameraLenta(L);
    bool SempreAndou = true;
    float Peso = 1.f;
    while (L.Tempo + 0.05f < Chefe.Duracao)
    {
        AvancarCameraLenta(L, 0.05f);
        SempreAndou = SempreAndou && GiroDaCameraLenta(L) > GiroAntes;
        GiroAntes = GiroDaCameraLenta(L);
        Peso = PesoDaCameraLenta(L);
    }
    CONFERIR(SempreAndou);
    CONFERIR(Peso < 0.1f);                                    // já voltando, perto do fim
    CONFERIR(GiroAntes > Chefe.Volta * 0.95f && GiroAntes <= Chefe.Volta);
    // O último da arena não passa por cima do chefe.
    CONFERIR(!ComecarCameraLenta(L, ECameraLenta::UltimoDaArena) && L.Tipo == ECameraLenta::Chefe);
    CONFERIR(AvancarCameraLenta(L, 1.f));                     // acabou neste quadro
    CONFERIR(!L.Ativa);
    PERTO(DilatacaoDaCameraLenta(L), 1.f);
    // O último da arena: curta, sem mexer a câmera; o chefe passa por cima dela.
    CONFERIR(!DadosDaCameraLenta(ECameraLenta::UltimoDaArena).MoveCamera);
    CONFERIR(ComecarCameraLenta(L, ECameraLenta::UltimoDaArena));
    AvancarCameraLenta(L, 0.3f);
    PERTO(DilatacaoDaCameraLenta(L), DadosDaCameraLenta(ECameraLenta::UltimoDaArena).Ritmo);
    PERTO(GiroDaCameraLenta(L), 0.f);
    CONFERIR(ComecarCameraLenta(L, ECameraLenta::Chefe) && L.Tipo == ECameraLenta::Chefe);
    PERTO(L.Tempo, 0.f);
    FCameraLenta Curta;
    ComecarCameraLenta(Curta, ECameraLenta::UltimoDaArena);
    CONFERIR(!AvancarCameraLenta(Curta, 0.f));                // tempo parado não anda
    CONFERIR(AvancarCameraLenta(Curta, DadosDaCameraLenta(ECameraLenta::UltimoDaArena).Duracao));
}

void Continuar()
{
    CasoAtual = "continuar";
    CONFERIR(PodeContinuar(false, false));
    CONFERIR(!PodeContinuar(true, false) && !PodeContinuar(false, true));
    FContinuar C;
    CONFERIR(NumeroDoContinuar(C) == 0 && !AceitarContinuar(C) && !AvancarContinuar(C, 1.f));
    AbrirContinuar(C);
    CONFERIR(C.Aberto && NumeroDoContinuar(C) == 10);
    AvancarContinuar(C, 0.01f);
    CONFERIR(NumeroDoContinuar(C) == 10);                     // 9,99 ainda mostra 10
    AvancarContinuar(C, 0.99f);
    CONFERIR(NumeroDoContinuar(C) == 9);
    CONFERIR(!AvancarContinuar(C, 0.f));
    // Start: continua, fecha e conta.
    CONFERIR(AceitarContinuar(C) && !C.Aberto && C.Usados == 1);
    CONFERIR(!AceitarContinuar(C) && C.Usados == 1);          // o segundo Start do mesmo quadro não conta de novo
    // Sem ninguém apertar, a contagem chega a zero uma vez só.
    AbrirContinuar(C);
    bool Acabou = false;
    int Vezes = 0;
    for (int I = 0; I < 120; ++I)
    {
        if (AvancarContinuar(C, 0.1f)) { Acabou = true; ++Vezes; }
    }
    CONFERIR(Acabou && Vezes == 1 && !C.Aberto && NumeroDoContinuar(C) == 0 && C.Usados == 1);
    CONFERIR(!AceitarContinuar(C));                           // tarde demais
}

void Vibracao()
{
    CasoAtual = "vibracao";
    auto Perto = [](float A, float B) { return std::fabs(A - B) < 1e-3f; };
    // Cada tipo tem duração e não passa de 1.
    for (int T = 0; T <= static_cast<int>(EVibracao::Furia); ++T)
    {
        const FDadosDaVibracao D = DadosDaVibracao(static_cast<EVibracao>(T));
        CONFERIR(D.Duracao > 0 && D.Forte <= 1 && D.Fraco <= 1 && (D.Forte > 0 || D.Fraco > 0));
    }
    CONFERIR(VibracaoDeAcertar(true, true) == EVibracao::Bloqueou);
    CONFERIR(VibracaoDeAcertar(false, true) == EVibracao::AcertouForte && VibracaoDeAcertar(false, false) == EVibracao::AcertouLeve);
    CONFERIR(VibracaoDeReceber(true, true, true) == EVibracao::Caiu && VibracaoDeReceber(true, true, false) == EVibracao::Bloqueou);
    CONFERIR(VibracaoDeReceber(false, true, false) == EVibracao::ApanhouForte && VibracaoDeReceber(false, false, false) == EVibracao::Apanhou);
    // O soco forte é mais forte que o leve.
    CONFERIR(DadosDaVibracao(EVibracao::AcertouForte).Forte > DadosDaVibracao(EVibracao::AcertouLeve).Forte);

    FVibracao V;
    CONFERIR(MotoresDaVibracao(V).Forte == 0 && MotoresDaVibracao(V).Fraco == 0);
    // A opção em 0 desliga.
    CONFERIR(!Vibrar(V, EVibracao::Caiu, 0.f) && MotoresDaVibracao(V).Forte == 0);
    CONFERIR(Vibrar(V, EVibracao::Caiu, 1.f));
    CONFERIR(Perto(MotoresDaVibracao(V).Forte, 1.f) && Perto(MotoresDaVibracao(V).Fraco, 0.5f));
    // Cheio na primeira metade (0,6 s), metade da força a 3/4.
    AvancarVibracao(V, 0.3f);
    CONFERIR(Perto(MotoresDaVibracao(V).Forte, 1.f));
    AvancarVibracao(V, 0.15f);
    CONFERIR(Perto(MotoresDaVibracao(V).Forte, 0.5f));
    AvancarVibracao(V, 1.f);
    CONFERIR(MotoresDaVibracao(V).Forte == 0 && MotoresDaVibracao(V).Fraco == 0);
    // A escala da opção.
    Vibrar(V, EVibracao::Caiu, 0.5f);
    CONFERIR(Perto(MotoresDaVibracao(V).Forte, 0.5f));
    CONFERIR(Vibrar(V, EVibracao::Caiu, 3.f) && Perto(MotoresDaVibracao(V).Forte, 1.f));       // não passa de 1
    PararVibracao(V);
    CONFERIR(MotoresDaVibracao(V).Forte == 0);
    // Cada motor segue o pulso mais forte: o bloqueio (só o pequeno) junto com a queda.
    Vibrar(V, EVibracao::Caiu, 1.f);
    Vibrar(V, EVibracao::Bloqueou, 1.f);
    CONFERIR(Perto(MotoresDaVibracao(V).Forte, 1.f) && Perto(MotoresDaVibracao(V).Fraco, 0.5f));
    // Cheio: o quinto pulso troca o que está mais perto de acabar, e a queda (mais longa) fica.
    Vibrar(V, EVibracao::AcertouLeve, 1.f);
    Vibrar(V, EVibracao::AcertouLeve, 1.f);
    AvancarVibracao(V, 0.05f);
    Vibrar(V, EVibracao::EsquivaPerfeita, 1.f);
    CONFERIR(Perto(MotoresDaVibracao(V).Forte, 1.f) && Perto(MotoresDaVibracao(V).Fraco, 0.6f));
    int Tocando = 0;
    for (const FPulsoDaVibracao& P : V.Pulsos) Tocando += P.Restante > 0 ? 1 : 0;
    CONFERIR(Tocando == 4);
    AvancarVibracao(V, -1.f);                                   // tempo negativo não volta
    CONFERIR(Perto(MotoresDaVibracao(V).Forte, 1.f));
}

void AvisoDeGolpe()
{
    CasoAtual = "aviso de golpe";
    auto Perto = [](float A, float B) { return std::fabs(A - B) < 1e-2f; };
    auto Ameaca = [](float X, float Y, float Restante)
    {
        FAmeaca A;
        A.Posicao = {X, Y};
        A.PreparoTotal = 0.4f;
        A.PreparoRestante = Restante;
        A.Alcance = 120.f;
        A.ContraEsteMonge = true;
        return A;
    };
    const FPontoNoChao Zero{0, 0}, ParaX{1, 0}, Camera{1, 0};
    // Pelas costas (o monge olha para +X, o inimigo em -X): avisa, apontando para baixo na tela.
    std::vector<FAvisoDeGolpe> V = AvisosDeGolpe(Zero, ParaX, Camera, {Ameaca(-150, 0, 0.3f)});
    CONFERIR(V.size() == 1 && V[0].Ameaca == 0 && Perto(std::fabs(V[0].Angulo), 180.f) && Perto(V[0].Urgencia, 0.25f));
    // Na frente: ele vê, sem aviso. De lado (90°) está dentro do cone de 100°.
    CONFERIR(AvisosDeGolpe(Zero, ParaX, Camera, {Ameaca(150, 0, 0.3f)}).empty());
    CONFERIR(AvisosDeGolpe(Zero, ParaX, Camera, {Ameaca(0, 150, 0.3f)}).empty());
    // Atrás e à direita (+Y é a direita olhando para +X): o ângulo é positivo.
    V = AvisosDeGolpe(Zero, ParaX, Camera, {Ameaca(-100, 100, 0.2f)});
    CONFERIR(V.size() == 1 && Perto(V[0].Angulo, 135.f));
    V = AvisosDeGolpe(Zero, ParaX, Camera, {Ameaca(-100, -100, 0.2f)});
    CONFERIR(V.size() == 1 && Perto(V[0].Angulo, -135.f));
    // A tela segue a câmera: olhando para +Y, a direita é -X, então o inimigo em -X fica à direita da tela.
    V = AvisosDeGolpe(Zero, ParaX, FPontoNoChao{0, 1}, {Ameaca(-150, 0, 0.2f)});
    CONFERIR(V.size() == 1 && Perto(V[0].Angulo, 90.f));
    // Longe demais (alcance 120 + folga 150), contra outro monge, sem preparar, já batendo: nada.
    CONFERIR(AvisosDeGolpe(Zero, ParaX, Camera, {Ameaca(-300, 0, 0.3f)}).empty());
    CONFERIR(AvisosDeGolpe(Zero, ParaX, Camera, {Ameaca(-260, 0, 0.3f)}).size() == 1);
    FAmeaca Outro = Ameaca(-150, 0, 0.3f);
    Outro.ContraEsteMonge = false;
    CONFERIR(AvisosDeGolpe(Zero, ParaX, Camera, {Outro, Ameaca(-150, 0, 0.f)}).empty());
    // Em cima do monge ou sem frente: nada para apontar.
    CONFERIR(AvisosDeGolpe(Zero, ParaX, Camera, {Ameaca(0, 0, 0.2f)}).empty());
    CONFERIR(AvisosDeGolpe(Zero, Zero, Camera, {Ameaca(-150, 0, 0.2f)}).empty());
    // Até 3, os mais urgentes primeiro.
    V = AvisosDeGolpe(Zero, ParaX, Camera,
        {Ameaca(-150, 0, 0.35f), Ameaca(-150, 20, 0.05f), Ameaca(-150, -20, 0.2f), Ameaca(-140, 0, 0.3f)});
    CONFERIR(V.size() == 3 && V[0].Ameaca == 1 && V[1].Ameaca == 2 && V[2].Ameaca == 3);
    CONFERIR(V[0].Urgencia > V[1].Urgencia && V[1].Urgencia > V[2].Urgencia);
    // A faixa do golpe (o inimigo na origem olhando para +X, alcance 200, largura 120): na frente pega, até 350 de
    // comprimento e 100 de lado; atrás só no golpe dos dois lados; sem frente, nada.
    CONFERIR(MongeNaFaixaDoGolpe(Zero, ParaX, FPontoNoChao{150, 0}, 200.f, 120.f, false));
    CONFERIR(MongeNaFaixaDoGolpe(Zero, ParaX, FPontoNoChao{340, 90}, 200.f, 120.f, false));
    CONFERIR(!MongeNaFaixaDoGolpe(Zero, ParaX, FPontoNoChao{360, 0}, 200.f, 120.f, false));
    CONFERIR(!MongeNaFaixaDoGolpe(Zero, ParaX, FPontoNoChao{150, 110}, 200.f, 120.f, false));
    CONFERIR(!MongeNaFaixaDoGolpe(Zero, ParaX, FPontoNoChao{-150, 0}, 200.f, 120.f, false));
    CONFERIR(MongeNaFaixaDoGolpe(Zero, ParaX, FPontoNoChao{-150, 0}, 200.f, 120.f, true));
    CONFERIR(!MongeNaFaixaDoGolpe(Zero, Zero, FPontoNoChao{150, 0}, 200.f, 120.f, false));
    // O projétil em voo: vindo pelo eixo X a 1000 cm/s, chega ao monge a 500 cm em 0,5 s; passando a 50 de lado
    // (raio 60) também; a 80, não; já passou ou parado, não.
    float Tempo = 0.f;
    CONFERIR(ProjetilVemNoMonge(Zero, FPontoNoChao{1000, 0}, FPontoNoChao{500, 0}, 60.f, Tempo) && Perto(Tempo, 0.5f));
    CONFERIR(ProjetilVemNoMonge(Zero, FPontoNoChao{1000, 0}, FPontoNoChao{500, 50}, 60.f, Tempo));
    CONFERIR(!ProjetilVemNoMonge(Zero, FPontoNoChao{1000, 0}, FPontoNoChao{500, 80}, 60.f, Tempo));
    CONFERIR(!ProjetilVemNoMonge(Zero, FPontoNoChao{1000, 0}, FPontoNoChao{-500, 0}, 60.f, Tempo));
    CONFERIR(!ProjetilVemNoMonge(Zero, Zero, FPontoNoChao{500, 0}, 60.f, Tempo));
}

void Reliquias()
{
    CasoAtual = "reliquias";
    std::vector<std::string> Erros;
    const std::vector<FReliquia> Todas = LerReliquias(LerArquivo("Data/Reliquias.csv"), Erros);
    CONFERIR(Erros.empty() && Todas.size() == 8);
    // Duas em cada fase da história.
    for (int Fase = 1; Fase <= 4; ++Fase)
    {
        CONFERIR(ReliquiasNaFase(Todas, Fase) == 2 && ReliquiasDaFase(Todas, Fase).size() == 2);
    }
    CONFERIR(ReliquiasNaFase(Todas) == 8 && ReliquiasNaFase(Todas, 5) == 0);
    CONFERIR(AcharReliquia(Todas, "lanternaDoFestival") && AcharReliquia(Todas, "lanternaDoFestival")->Fase == 1);
    CONFERIR(!AcharReliquia(Todas, "nenhuma"));
    // A conquista pede todas.
    bool Conquista = false;
    for (const FConquista& C : LerConquistas(LerArquivo("Data/Conquistas.csv"), Erros))
    {
        Conquista = Conquista || (C.Medida == "reliquias" && C.Meta == static_cast<long long>(Todas.size()));
    }
    CONFERIR(Conquista);

    // A tabela recusa o que está errado.
    Erros.clear();
    const std::vector<FReliquia> Ruins = LerReliquias(
        "Id,Fase,Nome,Texto\n"
        "boa,1,Boa,Texto\n"
        "boa,2,Repetida,Texto\n"
        "com ponto.x,1,Ponto,Texto\n"
        "semNome,1,,Texto\n"
        "faseZero,0,Zero,Texto\n"
        "faseMeia,1.5,Meia,Texto\n", Erros);
    CONFERIR(Ruins.size() == 1 && Erros.size() == 5);

    // Guardar: só a primeira vez é nova, e conta por fase.
    FReliquiasAchadas A;
    CONFERIR(GuardarReliquia(A, "lanternaDoFestival") && !GuardarReliquia(A, "lanternaDoFestival"));
    CONFERIR(!GuardarReliquia(A, "") && !GuardarReliquia(A, "a=b"));
    CONFERIR(GuardarReliquia(A, "placaDosMestres"));
    CONFERIR(ReliquiasAchadas(Todas, A) == 2 && ReliquiasAchadas(Todas, A, 1) == 1 && ReliquiasAchadas(Todas, A, 2) == 0);
    GuardarReliquia(A, "deUmaVersaoVelha");             // fora da tabela: guarda, mas não conta
    CONFERIR(ReliquiasAchadas(Todas, A) == 2 && TemReliquia(A, "deUmaVersaoVelha"));

    // Vai e volta pelo progresso, e o novo jogo não zera.
    FProgresso P;
    P.Reliquias = A;
    const FProgresso Lido = LerProgresso(EscreverProgresso(P));
    CONFERIR(Lido.Reliquias.Ids == A.Ids);
    CONFERIR(ValorDaMedida(Lido.Conquistas, MedidasDoProgresso(Lido), "reliquias") == 3);
    FReliquiasAchadas B;
    CONFERIR(LerLinhaDasReliquias(B, "reliquia.cartaDeKuro", "1") && TemReliquia(B, "cartaDeKuro"));
    CONFERIR(LerLinhaDasReliquias(B, "reliquia.outra", "0") && !TemReliquia(B, "outra"));     // valor estranho: ignora
    CONFERIR(!LerLinhaDasReliquias(B, "bestiario.sombra", "1"));
    // O id que saiu da tabela sai do progresso.
    PodarReliquias(A, Todas);
    CONFERIR(A.Ids.size() == 2 && !TemReliquia(A, "deUmaVersaoVelha") && TemReliquia(A, "placaDosMestres"));
}

void CaminhoDoMestre()
{
    CasoAtual = "caminho do mestre";
    FProgresso P;
    CONFERIR(!CaminhoDoMestreLiberado(P));
    // Sem vencer a história, o pedido de Mestre vira um novo jogo comum.
    P.Caminho.Experiencia = 500;
    ComecarVolta(P, true);
    CONFERIR(!P.CaminhoDoMestre && P.Caminho.Experiencia == 0);

    P.Estatisticas.Vitorias = 1;
    CONFERIR(CaminhoDoMestreLiberado(P));
    P.Caminho.Experiencia = 800;
    P.Caminho.Finalizados = 12;
    P.Caminho.Poupados = 3;
    P.Caminho.Niveis.push_back({"long", "vida", 2});
    ComecarVolta(P, true);
    // Guarda as melhorias e a experiência; o placar do final recomeça.
    CONFERIR(P.CaminhoDoMestre && P.Caminho.Experiencia == 800 && P.Caminho.Niveis.size() == 1);
    CONFERIR(P.Caminho.Finalizados == 0 && P.Caminho.Poupados == 0);
    // Vai e volta pelo progresso (o "Continuar" segue na mesma volta).
    CONFERIR(LerProgresso(EscreverProgresso(P)).CaminhoDoMestre);
    CONFERIR(!LerProgresso(EscreverProgresso(FProgresso())).CaminhoDoMestre);
    // O "Continuar" da volta do Mestre começa onde ela chegou, não na fase mais longe de sempre.
    P.FaseAlcancada = 4;
    CONFERIR(FaseParaContinuar(P) == 1);
    RegistrarFaseAlcancada(P, 3);
    CONFERIR(FaseParaContinuar(P) == 3 && P.FaseAlcancada == 4);
    CONFERIR(LerProgresso(EscreverProgresso(P)).FaseDaVolta == 3);
    ComecarVolta(P, true);
    CONFERIR(FaseParaContinuar(P) == 1);
    // O novo jogo comum tira a marca e zera tudo, e também recomeça da fase 1 (não da mais longe de sempre, com o
    // caminho zerado): o "Continuar" só volta depois de passar da 1.
    ComecarVolta(P, false);
    CONFERIR(!P.CaminhoDoMestre && P.Caminho.Experiencia == 0 && P.Caminho.Niveis.empty());
    CONFERIR(FaseParaContinuar(P) == 1 && P.FaseAlcancada == 4);
    CONFERIR(ItensDoMenu(P).front() == EItemDoMenu::NovoJogo);
    RegistrarFaseAlcancada(P, 2);
    CONFERIR(FaseParaContinuar(P) == 2 && ItensDoMenu(P).front() == EItemDoMenu::Continuar);
    // Venceu a última: a volta acabou, e o "Continuar" some (não reabre a Torre para ganhar experiência de novo).
    TerminarVolta(P);
    CONFERIR(FaseParaContinuar(P) == 0 && ItensDoMenu(P).front() == EItemDoMenu::NovoJogo);
    CONFERIR(LerProgresso(EscreverProgresso(P)).FaseDaVolta == 0);
    RegistrarFaseAlcancada(P, 3);
    CONFERIR(FaseParaContinuar(P) == 0);
    // Progresso gravado antes da fase da volta: o "Continuar" segue o que era (a fase do Mestre, ou a mais longe).
    CONFERIR(LerProgresso("fase=3\n").FaseDaVolta == 3);
    CONFERIR(LerProgresso("fase=4\ncaminhoDoMestre=sim\nfaseDoMestre=2\n").FaseDaVolta == 2);

    // Por cima da dificuldade escolhida.
    const FDificuldade Dificil = DificuldadeNoMestre(FDificuldade::Dificil(), true);
    PERTO(Dificil.Vida, 1.3f * VidaNoMestre);
    PERTO(Dificil.Dano, 1.4f * DanoNoMestre);
    const FDificuldade Igual = DificuldadeNoMestre(FDificuldade::Facil(), false);
    PERTO(Igual.Vida, 0.7f);
    PERTO(Igual.Dano, 0.65f);
    // Elites: mais onde já há; nenhuma onde não há; nunca passa de 1.
    PERTO(ChanceDeEliteNoMestre(0.2f, true), 0.35f);
    PERTO(ChanceDeEliteNoMestre(0.2f, false), 0.2f);
    PERTO(ChanceDeEliteNoMestre(0.f, true), 0.f);
    PERTO(ChanceDeEliteNoMestre(0.95f, true), 1.f);
}

void LegendasDeSom()
{
    CasoAtual = "legendas de som";
    std::vector<std::string> Erros;
    const std::vector<FLegendaDeSom> Todas = LerLegendasDeSom(LerArquivo("Data/LegendasDeSom.csv"), Erros);
    CONFERIR(Erros.empty() && Todas.size() >= 8);
    for (const char* Id : {"chefeEntra", "companheiroCaido", "inimigosChegando", "projetil", "armadilha", "chefeInvoca", "chefeSome", "inimigoSome", "sino", "trovao"})
    {
        CONFERIR(AcharLegendaDeSom(Todas, Id) != nullptr);        // os que a ponte chama
    }
    Erros.clear();
    CONFERIR(LerLegendasDeSom("Id,Texto,Prioridade,Duracao\nboa,texto,2,2\nboa,de novo,2,2\nsemTexto,,1,2\n"
                              "prio,texto,4,2\ncurta,texto,1,0.2\n", Erros).size() == 1 && Erros.size() == 4);

    // O lado pela tela.
    CONFERIR(LadoNaTela(0.f) == ELadoDoSom::Centro && LadoNaTela(0.3f) == ELadoDoSom::Centro);
    CONFERIR(LadoNaTela(-0.5f) == ELadoDoSom::Esquerda && LadoNaTela(2.5f) == ELadoDoSom::Direita);
    CONFERIR(LadoNaTela(std::nanf("")) == ELadoDoSom::Centro);

    const FLegendaDeSom Passos{"passos", "passos se aproximando", 2, 2.f};
    const FLegendaDeSom Sino{"sino", "sino tocando", 1, 3.f};
    const FLegendaDeSom Chefe{"chefe", "rugido de chefe", 3, 3.f};
    FLegendas L;
    CONFERIR(MostrarLegenda(L, Passos, ELadoDoSom::Esquerda, 0.f));
    CONFERIR(TextoDaLegenda(L.Linhas[0]) == "\xE2\x97\x80 [passos se aproximando]");
    // De novo do mesmo lado: renova e conta.
    CONFERIR(MostrarLegenda(L, Passos, ELadoDoSom::Esquerda, 1.5f) && L.Linhas.size() == 1 && L.Linhas[0].Vezes == 2);
    CONFERIR(TextoDaLegenda(L.Linhas[0]) == "\xE2\x97\x80 [passos se aproximando] \xC3\x97" "2");
    CONFERIR(LinhasDaLegenda(L, 3.4f).size() == 1);           // renovada até 3,5
    CONFERIR(LinhasDaLegenda(L, 3.5f).empty());
    // Do outro lado é outra linha.
    MostrarLegenda(L, Passos, ELadoDoSom::Esquerda, 10.f);
    MostrarLegenda(L, Passos, ELadoDoSom::Direita, 10.f);
    CONFERIR(L.Linhas.size() == 2 && TextoDaLegenda(L.Linhas[1]) == "[passos se aproximando] \xE2\x96\xB6");
    // Cheia: o sino entra no lugar de nada mais importante? Não: só tira o de prioridade igual ou menor.
    CONFERIR(MostrarLegenda(L, Sino, ELadoDoSom::Centro, 10.f) && L.Linhas.size() == 3);
    const FLegendaDeSom Sino2{"sino2", "outro sino", 1, 3.f};
    CONFERIR(MostrarLegenda(L, Sino2, ELadoDoSom::Centro, 10.5f) && L.Linhas.size() == 3);       // tira o sino
    CONFERIR(L.Linhas[2].Id == "sino2" && L.Linhas[0].Id == "passos" && L.Linhas[1].Id == "passos");
    // O chefe tira um dos passos (o que some antes); o sino não entra com três mais importantes.
    CONFERIR(MostrarLegenda(L, Chefe, ELadoDoSom::Direita, 11.f) && L.Linhas.size() == 3);
    CONFERIR(MostrarLegenda(L, Chefe, ELadoDoSom::Esquerda, 11.f));
    CONFERIR(MostrarLegenda(L, Chefe, ELadoDoSom::Centro, 11.f));
    CONFERIR(!MostrarLegenda(L, Sino, ELadoDoSom::Centro, 11.f));
    for (const FLinhaDeLegenda& Linha : L.Linhas) CONFERIR(Linha.Id == "chefe");

    // A opção vai e volta pelo progresso, desligada por padrão.
    FProgresso P;
    CONFERIR(!P.Opcoes.LegendasDeSom);
    P.Opcoes.LegendasDeSom = true;
    CONFERIR(LerProgresso(EscreverProgresso(P)).Opcoes.LegendasDeSom);
}

void Aparar()
{
    CasoAtual = "aparar";
    FAparar A;
    FEsquiva E;
    FCombo Combo;
    FAcertoEntrada Golpe;
    Golpe.Dano = 10.f;
    Golpe.LadoDaOrigem = ELado::Inimigo;
    // Sem apertar: fora da janela.
    CONFERIR(!ApararGolpe(A, E, Combo, Golpe, true, true));
    CONFERIR(ApertouDefesa(A) && NaJanelaDoAparar(A));
    // Na janela: apara, enche o chi e abre o contra.
    AvancarAparar(A, 0.1f);
    CONFERIR(ApararGolpe(A, E, Combo, Golpe, true, true));
    CONFERIR(Combo.Chi == ChiDoAparar && EmContra(E));
    // Dois golpes no mesmo instante: os dois.
    CONFERIR(ApararGolpe(A, E, Combo, Golpe, true, true) && Combo.Chi == 2 * ChiDoAparar);
    // Pelas costas, sem defender ou golpe que fura a defesa: não.
    CONFERIR(!ApararGolpe(A, E, Combo, Golpe, true, false));
    CONFERIR(!ApararGolpe(A, E, Combo, Golpe, false, true));
    FAcertoEntrada Agarrao = Golpe;
    Agarrao.IgnoraDefesa = true;
    CONFERIR(!ApararGolpe(A, E, Combo, Agarrao, true, true));
    // Passou da janela: vira defesa comum; com a folga do Aprendiz, ainda apara.
    AvancarAparar(A, 0.1f);
    CONFERIR(!NaJanelaDoAparar(A));
    CONFERIR(NaJanelaDoAparar(A, AjudaDoAprendiz(true).FolgaDoAparar));
    CONFERIR(AjudaDoAprendiz(false).FolgaDoAparar == 0.f);
    // Apertar sem parar não reabre a janela antes do intervalo.
    CONFERIR(!ApertouDefesa(A));
    AvancarAparar(A, IntervaloDoAparar);
    CONFERIR(ApertouDefesa(A) && NaJanelaDoAparar(A));
    AvancarAparar(A, -5.f);
    CONFERIR(NaJanelaDoAparar(A));
    // O chi não passa do máximo.
    Combo.Chi = ChiMaximo - 3;
    CONFERIR(ApararGolpe(A, E, Combo, Golpe, true, true) && Combo.Chi == ChiMaximo);
    CONFERIR(DesequilibrioDeQuemBateu(true) < DesequilibrioDeQuemBateu(false));
    // Estilo, ficha e conquista.
    CONFERIR(ValorDaAcao(EAcaoDeEstilo::Aparar) > 0.f);
    FFichaDaFase Ficha;
    Ficha.Aparos = 3;
    double Valor = 0;
    CONFERIR(ValorDaFicha(Ficha, "aparos", Valor) && Valor == 3);
    std::vector<std::string> Erros;
    bool Achou = false;
    for (const FConquista& C : LerConquistas(LerArquivo("Data/Conquistas.csv"), Erros))
    {
        if (C.Id == "maoDeSeda") Achou = C.Medida == "aparos" && C.Meta == 25;
    }
    CONFERIR(Achou);
}

void Pisao()
{
    CasoAtual = "pisão";
    const FPlano Frente{ 1.f, 0.f };
    const std::vector<FPlano> Nenhum;
    const std::vector<FPlano> AFrente{ { 120.f, 10.f } };
    const std::vector<FPlano> Atras{ { -120.f, 0.f } };
    const std::vector<FPlano> Longe{ { AlcanceDoPisao + 50.f, 0.f } };
    // De pé, parado, caído à frente: pisão. Sem caído, longe, atrás, no ar ou correndo: o chute de sempre.
    CONFERIR(GolpeDoChuteOuPisao(false, false, AFrente, Frente) == "pisao");
    CONFERIR(GolpeDoChuteOuPisao(false, false, Nenhum, Frente) == "chute");
    CONFERIR(GolpeDoChuteOuPisao(false, false, Longe, Frente) == "chute");
    CONFERIR(GolpeDoChuteOuPisao(false, false, Atras, Frente) == "chute");
    // Muito de lado (fora do cone ou longe da caixa do acerto): chute.
    const std::vector<FPlano> DeLado{ { 120.f, 100.f } };
    CONFERIR(GolpeDoChuteOuPisao(false, false, DeLado, Frente) == "chute");
    const std::vector<FPlano> DeLadoPerto{ { 150.f, LarguraDoPisao + 5.f } };
    CONFERIR(GolpeDoChuteOuPisao(false, false, DeLadoPerto, Frente) == "chute");
    // O pisão é do pé: no sangue, arranca perna, não braço.
    FGolpe PisaoDaTabela;
    PisaoDaTabela.Id = "pisao";
    CONFERIR(AcertoDoGolpe(PisaoDaTabela).ComOPe);
    CONFERIR(GolpeDoChuteOuPisao(true, false, AFrente, Frente) == "chuteAereo");
    CONFERIR(GolpeDoChuteOuPisao(false, true, AFrente, Frente) == "investida");
    // Duas vezes por queda.
    CONFERIR(AguentaPisao(0) && AguentaPisao(1) && !AguentaPisao(2));
    // O acerto: tira o dano, não levanta nem empurra; se mata, morto.
    FAcertoEntrada Golpe;
    Golpe.Dano = 9.f;
    Golpe.NoChao = true;
    FAlvo Caido;
    Caido.Vida = 30.f;
    FAcertoResultado R = ResolverPisao(Golpe, Caido);
    CONFERIR(R.Reacao == EReacao::Aguentou && R.DanoAplicado == 9.f && R.VidaRestante == 21.f);
    CONFERIR(R.VelocidadeHorizontal == 0.f && R.VelocidadeVertical == 0.f && R.Forte);
    Caido.Vida = 5.f;
    R = ResolverPisao(Golpe, Caido);
    CONFERIR(R.Reacao == EReacao::Morto && R.VidaRestante == 0.f);
    // A tabela tem o pisão dos dois monges, sem lançar nem empurrar.
    std::vector<std::string> Erros;
    const std::vector<FGolpe> Golpes = LerGolpes(LerArquivo("Data/Golpes.csv"), Erros);
    for (const char* Chave : { "long.pisao", "shen.pisao" })
    {
        const FGolpe* G = AcharGolpe(Golpes, Chave);
        CONFERIR(G && G->Dano > 0.f && G->Lanca == 0.f && G->Recuo == 0.f && !G->Derruba && G->PesoIa == 0.f);
        CONFERIR(G && G->Alcance >= AlcanceDoPisao);
        CONFERIR(G && AcaoDoAcerto(*G, EReacao::Aguentou) == EAcaoDeEstilo::Chute);
    }
}

void Postura()
{
    CasoAtual = "postura";
    auto Perto = [](float A, float B) { return std::fabs(A - B) < 1e-3f; };
    FPostura P;
    // Soco de 6: 8 + 9 = 17 por golpe; o sexto quebra (102), não o quinto (85).
    int Golpes = 0;
    bool Quebrou = false;
    while (!Quebrou && Golpes < 20)
    {
        Quebrou = DefenderNaPostura(P, 6.f);
        ++Golpes;
    }
    CONFERIR(Quebrou && Golpes == 6 && P.Valor == 0.f);
    // O Aprendiz enche mais devagar: o mesmo soco leva mais golpes.
    FPostura Aprendiz;
    int GolpesDoAprendiz = 0;
    Quebrou = false;
    while (!Quebrou && GolpesDoAprendiz < 20)
    {
        Quebrou = DefenderNaPostura(Aprendiz, 6.f, PosturaNoAprendiz);
        ++GolpesDoAprendiz;
    }
    CONFERIR(GolpesDoAprendiz > Golpes);
    // O descanso: no primeiro segundo nada esvazia; depois, 30 por segundo.
    FPostura D;
    DefenderNaPostura(D, 12.f);   // 8 + 18 = 26
    CONFERIR(Perto(D.Valor, 26.f) && Perto(FracaoDaPostura(D), 0.26f));
    AvancarPostura(D, 0.5f);
    CONFERIR(Perto(D.Valor, 26.f));
    AvancarPostura(D, 0.7f);      // 0,2 s depois do descanso
    CONFERIR(Perto(D.Valor, 20.f));
    AvancarPostura(D, 5.f);
    CONFERIR(D.Valor == 0.f);
    // Um golpe defendido reinicia o descanso.
    DefenderNaPostura(D, 0.f);
    AvancarPostura(D, 0.9f);
    CONFERIR(Perto(D.Valor, 8.f));
    // Aparar zera; tempo negativo não faz nada; o chefe fica aberto menos tempo.
    ZerarPostura(D);
    CONFERIR(D.Valor == 0.f && FracaoDaPostura(D) == 0.f);
    AvancarPostura(D, -3.f);
    CONFERIR(D.Valor == 0.f);
    CONFERIR(TempoDaGuardaQuebrada(true) < TempoDaGuardaQuebrada(false));
    // A IA que segura um golpe segue defendendo (senão a guarda dela nunca quebraria).
    FCerebroIa Cerebro;
    ManterDefesaAoBloquear(Cerebro);
    CONFERIR(Cerebro.DefendendoPor == DuracaoDaDefesaIa);
    Cerebro.DefendendoPor = 2.f;
    ManterDefesaAoBloquear(Cerebro);
    CONFERIR(Cerebro.DefendendoPor == 2.f);
    // A conquista conta as guardas abertas.
    std::vector<std::string> Erros;
    bool Achou = false;
    for (const FConquista& C : LerConquistas(LerArquivo("Data/Conquistas.csv"), Erros))
    {
        if (C.Id == "quebraMuralha") Achou = C.Medida == "guardasQuebradas" && C.Meta == 30;
    }
    CONFERIR(Achou);
}

void Quique()
{
    CasoAtual = "quique";
    auto Perto = [](float A, float B) { return std::fabs(A - B) < 1e-2f; };
    FQuique Q;
    const FPlano Parede{ -1.f, 0.f };   // parede à direita (+X), normal apontando de volta
    // Rápido contra a parede: quica; devagar ou de raspão: não.
    CONFERIR(QuicaNaParede(Q, FPlano{ 800.f, 0.f }, Parede));
    CONFERIR(!QuicaNaParede(Q, FPlano{ 200.f, 0.f }, Parede));
    CONFERIR(!QuicaNaParede(Q, FPlano{ 100.f, 900.f }, Parede));
    // O terceiro soco (recuo 350) quica.
    CONFERIR(QuicaNaParede(Q, FPlano{ 350.f, 0.f }, Parede));
    CONFERIR(!QuicaNaParede(Q, FPlano{ -800.f, 0.f }, Parede));   // indo embora da parede
    CONFERIR(!QuicaNaParede(Q, FPlano{ 800.f, 0.f }, FPlano{ 0.f, 0.f }));
    // A volta: o que ia contra volta com 45%; o que ia ao longo fica pela metade.
    const FPlano Depois = VelocidadeDepoisDaParede(FPlano{ 800.f, 200.f }, Parede);
    CONFERIR(Perto(Depois.X, -800.f * RetornoDaParede) && Perto(Depois.Y, 200.f * AtritoDaParede));
    // A normal sem tamanho 1 dá o mesmo.
    const FPlano Depois2 = VelocidadeDepoisDaParede(FPlano{ 800.f, 200.f }, FPlano{ -3.f, 0.f });
    CONFERIR(Perto(Depois2.X, Depois.X) && Perto(Depois2.Y, Depois.Y));
    // O golpe da parede: dano, sobe, fura a defesa; uma vez por voo.
    const FAcertoEntrada Batida = AcertoDaParede(Q);
    CONFERIR(Batida.Dano == DanoDaParede && Batida.Lanca == SubidaDaParede && Batida.IgnoraDefesa);
    CONFERIR(!QuicaNaParede(Q, FPlano{ 800.f, 0.f }, Parede));
    NovoVoo(Q);
    CONFERIR(QuicaNaParede(Q, FPlano{ 800.f, 0.f }, Parede));
    // Cravar: só monge no ar, golpe que derruba, alvo no ar, uma vez por voo.
    CONFERIR(CravaNoChao(Q, true, true, true));
    CONFERIR(!CravaNoChao(Q, false, true, true) && !CravaNoChao(Q, true, false, true) && !CravaNoChao(Q, true, true, false));
    FAcertoEntrada Chute;
    Chute.Dano = 10.f;
    Chute.Derruba = true;
    Chute.Crava = true;
    FAlvo NoAr;
    NoAr.Vida = 50.f;
    NoAr.NoAr = true;
    FAcertoResultado R = ResolverAcerto(Chute, NoAr, FDificuldade::Normal());
    CONFERIR(R.Reacao == EReacao::Malabarismo && R.Cravado && R.VelocidadeVertical < 0.f);
    // Sem cravar, o chute aéreo no ar é o malabarismo de sempre (para cima).
    Chute.Crava = false;
    R = ResolverAcerto(Chute, NoAr, FDificuldade::Normal());
    CONFERIR(R.Reacao == EReacao::Malabarismo && !R.Cravado && R.VelocidadeVertical > 0.f);
    // Tocou o chão cravado: quica uma vez; depois, não crava mais neste voo.
    Q.VaiQuicarNoChao = true;
    CONFERIR(!CravaNoChao(Q, true, true, true));
    CONFERIR(QuicarAoTocarOChao(Q) && !QuicarAoTocarOChao(Q));
    CONFERIR(!CravaNoChao(Q, true, true, true));
    const FAcertoEntrada Chao = AcertoDoQuiqueNoChao();
    CONFERIR(Chao.Lanca == SubidaDoQuiqueNoChao && Chao.Dano == DanoDoQuiqueNoChao && Chao.IgnoraDefesa);
    // O quique lança de volta (Lancado), mesmo no ar.
    FAlvo Caindo;
    Caindo.Vida = 50.f;
    Caindo.NoAr = true;
    R = ResolverAcerto(Chao, Caindo, FDificuldade::Normal());
    CONFERIR(R.Reacao == EReacao::Lancado && R.VelocidadeVertical == SubidaDoQuiqueNoChao);
    // A velocidade cravada da regra bate com a do quique.
    Chute.Crava = true;
    R = ResolverAcerto(Chute, NoAr, FDificuldade::Normal());
    CONFERIR(R.VelocidadeVertical == -VelocidadeCravada);
}

void DesenhosDeBotao()
{
    CasoAtual = "desenhos de botão";
    // A família: o console manda; no PC, o aparelho.
    EFamiliaDeBotoes F = EFamiliaDeBotoes::Teclado;
    CONFERIR(FamiliaDaPlataforma("PS5", F) && F == EFamiliaDeBotoes::PlayStation);
    CONFERIR(FamiliaDaPlataforma("XSX", F) && F == EFamiliaDeBotoes::Xbox);
    CONFERIR(FamiliaDaPlataforma("Switch", F) && F == EFamiliaDeBotoes::Nintendo);
    CONFERIR(!FamiliaDaPlataforma("Windows", F) && !FamiliaDaPlataforma("Linux", F) && !FamiliaDaPlataforma("Mac", F));
    CONFERIR(!FamiliaDaPlataforma("WinGDK", F));    // o PC pela loja da Microsoft: vale o aparelho
    CONFERIR(FamiliaDaPlataforma("XboxOneGDK", F) && F == EFamiliaDeBotoes::Xbox);
    // Por jogador, pela distribuição dos controles.
    FControleDoJogador SoTeclado; SoTeclado.Teclado = ETeclado::Inteiro; SoTeclado.Pode = true;
    FControleDoJogador SoControle; SoControle.Controle = 0; SoControle.Pode = true;
    FControleDoJogador Ambos; Ambos.Teclado = ETeclado::Inteiro; Ambos.Controle = 0; Ambos.Pode = true;
    CONFERIR(FamiliaDoJogador(SoTeclado, true, "DualSense", true, EFamiliaDeBotoes::Xbox) == EFamiliaDeBotoes::Teclado);
    CONFERIR(FamiliaDoJogador(SoControle, true, "DualSense", true, EFamiliaDeBotoes::Xbox) == EFamiliaDeBotoes::PlayStation);
    // O teclado do usuário 0 não é de quem só tem o controle 0.
    CONFERIR(FamiliaDoJogador(SoControle, true, "KBM", false, EFamiliaDeBotoes::PlayStation) == EFamiliaDeBotoes::PlayStation);
    CONFERIR(FamiliaDoJogador(SoControle, true, "KBM", false, EFamiliaDeBotoes::Teclado) == EFamiliaDeBotoes::Xbox);
    CONFERIR(FamiliaDoJogador(SoControle, false, "", false, EFamiliaDeBotoes::Teclado) == EFamiliaDeBotoes::Xbox);
    CONFERIR(FamiliaDoJogador(Ambos, true, "KBM", false, EFamiliaDeBotoes::Xbox) == EFamiliaDeBotoes::Teclado);
    CONFERIR(FamiliaDoJogador(Ambos, true, "XInputController", true, EFamiliaDeBotoes::Teclado) == EFamiliaDeBotoes::Xbox);
    CONFERIR(FamiliaDoJogador(Ambos, false, "", false, EFamiliaDeBotoes::Teclado) == EFamiliaDeBotoes::Teclado);
    CONFERIR(FamiliaDoJogador(FControleDoJogador(), true, "DualSense", true, EFamiliaDeBotoes::Nintendo) == EFamiliaDeBotoes::Nintendo);
    CONFERIR(FamiliaDoAparelho("DualSense", true) == EFamiliaDeBotoes::PlayStation);
    CONFERIR(FamiliaDoAparelho("DualShock4", true) == EFamiliaDeBotoes::PlayStation);
    CONFERIR(FamiliaDoAparelho("SwitchProController", true) == EFamiliaDeBotoes::Nintendo);
    CONFERIR(FamiliaDoAparelho("XInputController", true) == EFamiliaDeBotoes::Xbox);
    CONFERIR(FamiliaDoAparelho("", true) == EFamiliaDeBotoes::Xbox);
    CONFERIR(FamiliaDoAparelho("DualSense", false) == EFamiliaDeBotoes::Teclado);
    CONFERIR(FamiliaQueVale("PS5", "XInputController", true) == EFamiliaDeBotoes::PlayStation);
    CONFERIR(FamiliaQueVale("PS5", "KBM", false) == EFamiliaDeBotoes::PlayStation);   // no console, nunca teclado
    CONFERIR(FamiliaQueVale("Windows", "DualSense", true) == EFamiliaDeBotoes::PlayStation);
    CONFERIR(FamiliaQueVale("Windows", "KBM", false) == EFamiliaDeBotoes::Teclado);
    for (int f = 0; f < NumeroDeFamilias; ++f)
    {
        EFamiliaDeBotoes Lida = EFamiliaDeBotoes::Teclado;
        CONFERIR(LerFamilia(NomeDaFamilia(static_cast<EFamiliaDeBotoes>(f)), Lida) && static_cast<int>(Lida) == f);
    }
    CONFERIR(!LerFamilia("sega", F));

    // Posição e nome: o mesmo botão de baixo é A, Cruz ou B.
    CONFERIR(LinhaDoDesenho(EFamiliaDeBotoes::Xbox, "Gamepad_FaceButton_Bottom") == "Xbox_Baixo");
    CONFERIR(LinhaDoDesenho(EFamiliaDeBotoes::PlayStation, "Gamepad_RightTriggerAxis") == "PlayStation_GatilhoDireito");
    CONFERIR(LinhaDoDesenho(EFamiliaDeBotoes::Nintendo, "Gamepad_LeftX") == "Nintendo_AnalogicoEsquerdo");
    CONFERIR(LinhaDoDesenho(EFamiliaDeBotoes::Teclado, "Gamepad_FaceButton_Bottom").empty());
    CONFERIR(LinhaDoDesenho(EFamiliaDeBotoes::Xbox, "Z").empty());
    CONFERIR(NomeEscritoDaTecla(EFamiliaDeBotoes::Xbox, "Gamepad_FaceButton_Bottom") == "A");
    CONFERIR(NomeEscritoDaTecla(EFamiliaDeBotoes::PlayStation, "Gamepad_FaceButton_Bottom") == "Cruz");
    CONFERIR(NomeEscritoDaTecla(EFamiliaDeBotoes::Nintendo, "Gamepad_FaceButton_Bottom") == "B");
    CONFERIR(NomeEscritoDaTecla(EFamiliaDeBotoes::Nintendo, "Gamepad_FaceButton_Right") == "A");
    CONFERIR(NomeEscritoDaTecla(EFamiliaDeBotoes::PlayStation, "Gamepad_RightShoulder") == "R1");
    CONFERIR(NomeEscritoDaTecla(EFamiliaDeBotoes::Xbox, "Gamepad_DPad_Down") == "Direcional para baixo");
    CONFERIR(NomeEscritoDaTecla(EFamiliaDeBotoes::Teclado, "SpaceBar") == "Espaço");
    CONFERIR(NomeEscritoDaTecla(EFamiliaDeBotoes::Teclado, "Up") == "↑");
    CONFERIR(NomeEscritoDaTecla(EFamiliaDeBotoes::Teclado, "Z") == "Z");
    // Toda tecla do controle que troca tem desenho, e toda posição tem nome em cada família.
    for (const std::string& P : PosicoesComDesenho())
    {
        bool Achou = false;
        for (const char* T : {"Gamepad_FaceButton_Bottom", "Gamepad_FaceButton_Right", "Gamepad_FaceButton_Left",
                 "Gamepad_FaceButton_Top", "Gamepad_LeftShoulder", "Gamepad_RightShoulder", "Gamepad_LeftTrigger",
                 "Gamepad_RightTrigger", "Gamepad_LeftThumbstick", "Gamepad_RightThumbstick", "Gamepad_Left2D",
                 "Gamepad_Right2D", "Gamepad_DPad_Up", "Gamepad_DPad_Down", "Gamepad_DPad_Left", "Gamepad_DPad_Right",
                 "Gamepad_Special_Left", "Gamepad_Special_Right"})
        {
            if (PosicaoDaTecla(T) == P)
            {
                Achou = true;
                for (int f = 1; f < NumeroDeFamilias; ++f)
                {
                    CONFERIR(!NomeEscritoDaTecla(static_cast<EFamiliaDeBotoes>(f), T).empty());
                    CONFERIR(NomeEscritoDaTecla(static_cast<EFamiliaDeBotoes>(f), T) != T);
                }
            }
        }
        CONFERIR(Achou);
    }
    CONFERIR(PosicoesComDesenho().size() == 18);

    // As marcas: o padrão do controle e do teclado, com uma troca do jogador.
    FTeclas Padroes;
    FTeclasDoPerfil& PC = Padroes.Perfis[static_cast<int>(EPerfilDeTeclas::Controle)];
    PC.Tecla[static_cast<int>(EBotaoDoJogo::Soco)] = "Gamepad_FaceButton_Left";
    PC.Tecla[static_cast<int>(EBotaoDoJogo::Chute)] = "Gamepad_FaceButton_Top";
    PC.Tecla[static_cast<int>(EBotaoDoJogo::Especial)] = "Gamepad_RightTriggerAxis";
    FTeclasDoPerfil& PT = Padroes.Perfis[static_cast<int>(EPerfilDeTeclas::Teclado)];
    PT.Tecla[static_cast<int>(EBotaoDoJogo::Soco)] = "J";
    PT.Tecla[static_cast<int>(EBotaoDoJogo::Especial)] = "LeftShift";
    FTeclasFixas Fixas;
    Fixas.Perfis[static_cast<int>(EPerfilDeTeclas::Controle)].Mover = {"Gamepad_Left2D", "Gamepad_LeftX", "Gamepad_LeftY"};
    Fixas.Perfis[static_cast<int>(EPerfilDeTeclas::Controle)].Provocar = {"Gamepad_DPad_Down"};
    Fixas.Perfis[static_cast<int>(EPerfilDeTeclas::Teclado)].Mover = {"W", "A", "S", "D"};
    FTeclas Teclas;
    CONFERIR(TrocarMarcas("{soco} soca", EFamiliaDeBotoes::Xbox, EPerfilDeTeclas::Controle, Teclas, Padroes, Fixas)
        == "<img id=\"Xbox_Esquerda\"/> soca");
    CONFERIR(TrocarMarcas("{poder}!", EFamiliaDeBotoes::PlayStation, EPerfilDeTeclas::Controle, Teclas, Padroes, Fixas)
        == "<img id=\"PlayStation_GatilhoDireito\"/>!");
    // Controle com o perfil do teclado na mão: vale o do controle.
    CONFERIR(TrocarMarcas("{soco}", EFamiliaDeBotoes::Nintendo, EPerfilDeTeclas::Teclado, Teclas, Padroes, Fixas)
        == "<img id=\"Nintendo_Esquerda\"/>");
    // Teclado: a tecla em forma de tecla; perfil do controle vira o do teclado.
    CONFERIR(TrocarMarcas("{poder}", EFamiliaDeBotoes::Teclado, EPerfilDeTeclas::Controle, Teclas, Padroes, Fixas)
        == "<tecla>Shift</>");
    // Andar: os três eixos do analógico são um desenho só; no teclado, as quatro teclas.
    CONFERIR(TrocarMarcas("{mover} anda", EFamiliaDeBotoes::Xbox, EPerfilDeTeclas::Controle, Teclas, Padroes, Fixas)
        == "<img id=\"Xbox_AnalogicoEsquerdo\"/> anda");
    CONFERIR(TrocarMarcas("{mover}", EFamiliaDeBotoes::Teclado, EPerfilDeTeclas::Teclado, Teclas, Padroes, Fixas)
        == "<tecla>W</><tecla>A</><tecla>S</><tecla>D</>");
    CONFERIR(TrocarMarcasPorNomes("{mover} anda, {provocar} chama", EFamiliaDeBotoes::Xbox, EPerfilDeTeclas::Controle, Teclas,
        Padroes, Fixas) == "Analógico esquerdo anda, Direcional para baixo chama");
    CONFERIR(TrocarMarcasPorNomes("{mover}", EFamiliaDeBotoes::Teclado, EPerfilDeTeclas::Teclado, Teclas, Padroes, Fixas) == "W/A/S/D");
    // A troca do jogador vale na hora.
    CONFERIR(TrocarTecla(Teclas, Padroes, EPerfilDeTeclas::Controle, EBotaoDoJogo::Soco, "Gamepad_FaceButton_Right")
        != EResultadoDaTroca::NaoServe);
    CONFERIR(TrocarMarcasPorNomes("{soco}", EFamiliaDeBotoes::PlayStation, EPerfilDeTeclas::Controle, Teclas, Padroes, Fixas) == "Círculo");
    // Sem tecla anotada ou marca desconhecida: nunca sobra chave na tela.
    CONFERIR(TrocarMarcas("{agarrar} e {direcional}", EFamiliaDeBotoes::Xbox, EPerfilDeTeclas::Controle, Teclas, Padroes, Fixas)
        == "[agarrar] e [direcional]");
    CONFERIR(TrocarMarcas("{voar}", EFamiliaDeBotoes::Xbox, EPerfilDeTeclas::Controle, Teclas, Padroes, Fixas) == "[voar]");
    CONFERIR(TrocarMarcas("sem marca", EFamiliaDeBotoes::Xbox, EPerfilDeTeclas::Controle, Teclas, Padroes, Fixas) == "sem marca");
    CONFERIR(TrocarMarcas("aberta {soco", EFamiliaDeBotoes::Xbox, EPerfilDeTeclas::Controle, Teclas, Padroes, Fixas) == "aberta {soco");
    // Texto rico: o que não é marca vai escapado; só nomes, não.
    CONFERIR(TrocarMarcas("a<b & \"c\">", EFamiliaDeBotoes::Xbox, EPerfilDeTeclas::Controle, Teclas, Padroes, Fixas)
        == "a&lt;b &amp; &quot;c&quot;&gt;");
    CONFERIR(TrocarMarcasPorNomes("a<b", EFamiliaDeBotoes::Xbox, EPerfilDeTeclas::Controle, Teclas, Padroes, Fixas) == "a<b");
    CONFERIR(NomeEscritoDaTecla(EFamiliaDeBotoes::Teclado, "LeftMouseButton") == "Botão esquerdo do mouse");

    // Conferir marcas, e as tabelas que as usam.
    CONFERIR(ConferirMarcas("{soco} e {chute}").empty());
    CONFERIR(ConferirMarcas("{voar}").size() == 1);
    CONFERIR(ConferirMarcas("{soco").size() == 1);
    CONFERIR(ConferirMarcas("soco}").size() == 1);
    CONFERIR(ConferirMarcas("{so{soco}").size() == 1);
    std::vector<std::string> Erros;
    for (const FDica& D : LerDicas(LerArquivo("Data/Dicas.csv"), Erros)) CONFERIR(ConferirMarcas(D.Texto).empty());
    for (const FFraseDeCarregamento& Frase : LerFrasesDeCarregamento(LerArquivo("Data/Carregamento.csv"), Erros))
    {
        CONFERIR(ConferirMarcas(Frase.Texto).empty());
    }
    CONFERIR(Erros.empty());
}

void Gravacao()
{
    CasoAtual = "gravação";
    FGravacao G;
    std::string Proximo;
    CONFERIR(!AvisoDeSalvandoVisivel(G, 0.0) && !AvisoDeErroVisivel(G, 0.0));
    // Uma gravação rápida: o aviso fica o tempo mínimo.
    CONFERIR(PedirGravacao(G, "v1", 10.0));
    CONFERIR(G.Gravando && AvisoDeSalvandoVisivel(G, 10.0));
    CONFERIR(!TerminouGravacao(G, true, 10.1, Proximo));
    CONFERIR(!G.Gravando && G.Gravacoes == 1);
    CONFERIR(AvisoDeSalvandoVisivel(G, 11.0));
    CONFERIR(!AvisoDeSalvandoVisivel(G, 10.0 + TempoMinimoDoAviso + 0.01));
    // Uma lenta: o aviso vai até o fim dela.
    CONFERIR(PedirGravacao(G, "v2", 20.0));
    CONFERIR(AvisoDeSalvandoVisivel(G, 25.0));
    CONFERIR(!TerminouGravacao(G, true, 26.0, Proximo));
    CONFERIR(!AvisoDeSalvandoVisivel(G, 26.0));
    // Pedidos no meio: só o mais novo vale, e começa assim que a em curso termina; o aviso não recomeça.
    CONFERIR(PedirGravacao(G, "v3", 30.0));
    CONFERIR(!PedirGravacao(G, "v4", 30.1));
    CONFERIR(!PedirGravacao(G, "v5", 30.2));
    CONFERIR(TerminouGravacao(G, true, 30.3, Proximo) && Proximo == "v5");
    CONFERIR(G.Gravando && G.EmCurso == "v5" && !G.TemPendente);
    CONFERIR(G.InicioDoAviso == 30.0);
    CONFERIR(!TerminouGravacao(G, true, 30.4, Proximo));
    CONFERIR(G.Gravacoes == 4);
    // Falha: o mesmo texto de novo depois do respiro (0,5 s, depois 1 s), até 3 falhas; depois, o erro.
    CONFERIR(PedirGravacao(G, "v6", 40.0));
    CONFERIR(!TerminouGravacao(G, false, 40.1, Proximo));
    CONFERIR(G.TemPendente && G.Pendente == "v6" && AvisoDeSalvandoVisivel(G, 40.2));
    CONFERIR(!PassarTempoDaGravacao(G, 40.5, Proximo));
    CONFERIR(PassarTempoDaGravacao(G, 40.6, Proximo) && Proximo == "v6");
    CONFERIR(!TerminouGravacao(G, false, 40.7, Proximo));
    CONFERIR(!PassarTempoDaGravacao(G, 41.6, Proximo));
    // Um pedido no respiro espera o respiro e substitui o texto que falhou.
    CONFERIR(!PedirGravacao(G, "v7", 41.0));
    CONFERIR(PassarTempoDaGravacao(G, 41.7, Proximo) && Proximo == "v7");
    CONFERIR(!AvisoDeErroVisivel(G, 41.7));
    CONFERIR(!TerminouGravacao(G, false, 41.8, Proximo));
    CONFERIR(!G.Gravando && !G.TemPendente && AvisoDeErroVisivel(G, 42.0));
    CONFERIR(!AvisoDeSalvandoVisivel(G, 42.0));      // o de erro toma o lugar
    CONFERIR(!AvisoDeErroVisivel(G, 41.8 + TempoDoAvisoDeErro + 0.01) && G.Falhas == 0);
    // Uma boa depois do erro apaga o erro na hora.
    CONFERIR(PedirGravacao(G, "v8", 43.0));
    CONFERIR(!TerminouGravacao(G, true, 43.1, Proximo));
    CONFERIR(!AvisoDeErroVisivel(G, 43.2));
    // Falha com um texto mais novo esperando: o novo vai depois do respiro, no lugar do que falhou.
    CONFERIR(PedirGravacao(G, "v9", 50.0));
    CONFERIR(!PedirGravacao(G, "v10", 50.1));
    CONFERIR(!TerminouGravacao(G, false, 50.2, Proximo) && G.Pendente == "v10");
    CONFERIR(PassarTempoDaGravacao(G, 50.8, Proximo) && Proximo == "v10");
    CONFERIR(!TerminouGravacao(G, true, 50.9, Proximo) && G.Falhas == 0);
    // Na hora, sem nada em curso: aviso mínimo.
    FecharFila(G);
    CONFERIR(!G.Gravando);
    GravouNaHora(G, 60.0, true, true);
    CONFERIR(!G.Fechada && AvisoDeSalvandoVisivel(G, 60.5) && !AvisoDeSalvandoVisivel(G, 61.6));
    // Na hora com uma em curso e uma pendente: a pendente sai, a em curso termina sem puxar outra.
    CONFERIR(PedirGravacao(G, "v11", 70.0));
    CONFERIR(!PedirGravacao(G, "v12", 70.05));
    FecharFila(G);
    CONFERIR(!G.TemPendente);
    CONFERIR(!PedirGravacao(G, "v13", 70.06));       // fechada: nada começa
    G.TemPendente = false;
    CONFERIR(!TerminouGravacao(G, false, 70.1, Proximo));   // falhou, mas fechada: sem nova tentativa
    CONFERIR(!G.Gravando && !G.TemPendente);
    GravouNaHora(G, 70.2, true, false);               // o jogo fechando: a fila fica fechada
    CONFERIR(G.Fechada && !PedirGravacao(G, "v14", 70.3));
    CONFERIR(!PassarTempoDaGravacao(G, 80.0, Proximo));
    // A na hora que falha mostra o erro, e não o salvando.
    FGravacao H;
    FecharFila(H);
    GravouNaHora(H, 90.0, false, true);
    CONFERIR(AvisoDeErroVisivel(H, 90.1) && !AvisoDeSalvandoVisivel(H, 90.1));
    // Resposta perdida, sem nada em curso: ignorada.
    CONFERIR(!TerminouGravacao(H, true, 91.0, Proximo) && !H.Gravando);
}

void ComandoComMarcasDaLista()
{
    CasoAtual = "lista de golpes com marcas";
    CONFERIR(ComandoComMarcas("soco soco soco") == "{soco}, {soco}, {soco}");
    CONFERIR(ComandoComMarcas("frente+especial") == "{mover} para a frente + {poder}");
    CONFERIR(ComandoComMarcas("tras+agarrar") == "{mover} para trás + {agarrar}");
    CONFERIR(ComandoComMarcas("segurar+agarrar") == "segure {agarrar}");
    CONFERIR(ComandoComMarcas("correr soco") == "correndo, {soco}");
    CONFERIR(ComandoComMarcas("furia+especial") == "{furia} + {poder}");
    CONFERIR(ComandoComMarcas("direcao+defender") == "{mover} + {defesa}");
    CONFERIR(ComandoComMarcas("mira") == "{direcional}");
    CONFERIR(ComandoComMarcas("").empty() && ComandoComMarcas("voar").empty());
    // Toda linha da tabela, todo poder e toda finalização viram marcas conhecidas.
    std::vector<std::string> Erros;
    for (const FLinhaDaLista& L : LerListaDeGolpes(LerArquivo("Data/ListaDeGolpes.csv"), Erros))
    {
        CONFERIR(L.Comando.empty() || !ComandoComMarcas(L.Comando).empty());
        CONFERIR(ConferirMarcas(ComandoComMarcas(L.Comando)).empty());
    }
    CONFERIR(Erros.empty());
    for (EComandoDoPoder C : {EComandoDoPoder::Parado, EComandoDoPoder::Frente, EComandoDoPoder::Tras})
        CONFERIR(ConferirMarcas(ComandoComMarcas(TextoDoComandoDoPoder(C))).empty() && !ComandoComMarcas(TextoDoComandoDoPoder(C)).empty());
    for (EComandoDeFinalizacao C : {EComandoDeFinalizacao::Agarrar, EComandoDeFinalizacao::Frente, EComandoDeFinalizacao::Tras, EComandoDeFinalizacao::Especial})
        CONFERIR(ConferirMarcas(ComandoComMarcas(TextoDoComandoDaFinalizacao(C))).empty() && !ComandoComMarcas(TextoDoComandoDaFinalizacao(C)).empty());
}

void ConfirmarNaPlataforma()
{
    CasoAtual = "confirmar na plataforma";
    CONFERIR(!ConfirmarFicaADireita("Gamepad_FaceButton_Bottom"));
    CONFERIR(ConfirmarFicaADireita("Gamepad_FaceButton_Right"));
    CONFERIR(!ConfirmarFicaADireita(""));
    CONFERIR(TeclaDoMenuNaPlataforma("Gamepad_FaceButton_Bottom", false) == "Gamepad_FaceButton_Bottom");
    CONFERIR(TeclaDoMenuNaPlataforma("Gamepad_FaceButton_Bottom", true) == "Gamepad_FaceButton_Right");
    CONFERIR(TeclaDoMenuNaPlataforma("Gamepad_FaceButton_Right", true) == "Gamepad_FaceButton_Bottom");
    CONFERIR(TeclaDoMenuNaPlataforma("Enter", true) == "Enter");
    CONFERIR(TeclaDoMenuNaPlataforma("Gamepad_FaceButton_Top", true) == "Gamepad_FaceButton_Top");
    // Trocar duas vezes volta ao começo.
    CONFERIR(TeclaDoMenuNaPlataforma(TeclaDoMenuNaPlataforma("Gamepad_FaceButton_Right", true), true) == "Gamepad_FaceButton_Right");
    // As marcas {confirmar} e {voltar}: no Switch 2, A confirma e B volta; no PC com o mesmo controle, a posição de baixo.
    FTeclas Teclas, Padroes;
    FTeclasFixas Fixas;
    CONFERIR(TrocarMarcasPorNomes("{confirmar} segue, {voltar} volta", EFamiliaDeBotoes::Xbox, EPerfilDeTeclas::Controle,
        Teclas, Padroes, Fixas) == "A segue, B volta");
    CONFERIR(TrocarMarcasPorNomes("{confirmar}", EFamiliaDeBotoes::PlayStation, EPerfilDeTeclas::Controle, Teclas, Padroes, Fixas) == "Cruz");
    CONFERIR(TrocarMarcasPorNomes("{confirmar}", EFamiliaDeBotoes::Nintendo, EPerfilDeTeclas::Controle, Teclas, Padroes, Fixas) == "B");
    Fixas.ConfirmarADireita = true;
    CONFERIR(TrocarMarcasPorNomes("{confirmar} / {voltar}", EFamiliaDeBotoes::Nintendo, EPerfilDeTeclas::Controle, Teclas, Padroes,
        Fixas) == "A / B");
    CONFERIR(TrocarMarcas("{confirmar}", EFamiliaDeBotoes::Nintendo, EPerfilDeTeclas::Controle, Teclas, Padroes, Fixas)
        == "<img id=\"Nintendo_Direita\"/>");
    CONFERIR(TrocarMarcasPorNomes("{confirmar} {voltar}", EFamiliaDeBotoes::Teclado, EPerfilDeTeclas::Teclado, Teclas, Padroes, Fixas)
        == "Enter Backspace");
}

void PerfilDeDesempenho()
{
    CasoAtual = "perfil de desempenho";
    CONFERIR(PerfilDaPlataforma("Windows") == EPerfilDeDesempenho::Completo);
    CONFERIR(PerfilDaPlataforma("PS5") == EPerfilDeDesempenho::Completo);
    CONFERIR(PerfilDaPlataforma("XSX") == EPerfilDeDesempenho::Completo);
    CONFERIR(PerfilDaPlataforma("Switch2") == EPerfilDeDesempenho::Portatil);
    CONFERIR(PerfilDaPlataforma("Switch") == EPerfilDeDesempenho::Portatil);
    const FLimitesDeEfeitos C = LimitesDoPerfil(EPerfilDeDesempenho::Completo);
    const FLimitesDeEfeitos P = LimitesDoPerfil(EPerfilDeDesempenho::Portatil);
    // O completo é o de sempre (as constantes do sangue).
    CONFERIR(C.PartesNoChao == PartesNoChaoNoMaximo && C.Manchas == ManchasNoMaximo && C.Jatos == JatosNoMaximo);
    CONFERIR(C.TempoDasPartes == TempoDasPartes && C.TempoDasManchas == TempoDasManchas && C.EscalaDeEfeitos == 1.f);
    // O portátil tem menos de tudo, mas nunca zero (o sangue continua lá).
    CONFERIR(P.PartesNoChao < C.PartesNoChao && P.PartesNoChao > 0);
    CONFERIR(P.Manchas < C.Manchas && P.Manchas > 0);
    CONFERIR(P.TempoDasPartes < C.TempoDasPartes && P.TempoDasManchas < C.TempoDasManchas);
    CONFERIR(P.TempoDasManchas > 5.f);     // a ponte some a mancha nos últimos 5 s
    CONFERIR(P.Jatos < C.Jatos && P.Jatos > 0);
    CONFERIR(P.EscalaDeEfeitos > 0.f && P.EscalaDeEfeitos < 1.f);
    CONFERIR(C.MortosNoChao == MortosNoChaoNoMaximo && P.MortosNoChao < C.MortosNoChao && P.MortosNoChao > 0);
    CONFERIR(P.SombrasDaEsquiva < C.SombrasDaEsquiva && P.SombrasDaEsquiva > 0);
    for (EPerfilDeDesempenho Perfil : {EPerfilDeDesempenho::Completo, EPerfilDeDesempenho::Portatil})
    {
        EPerfilDeDesempenho Lido = EPerfilDeDesempenho::Completo;
        CONFERIR(LerPerfilDeDesempenho(NomeDoPerfilDeDesempenho(Perfil), Lido) && Lido == Perfil);
    }
    EPerfilDeDesempenho Lixo = EPerfilDeDesempenho::Completo;
    CONFERIR(!LerPerfilDeDesempenho("ultra", Lixo));
}

void DesenhosNasOpcoes()
{
    CasoAtual = "desenhos nas opções";
    CONFERIR(FamiliaDoPerfil(EPerfilDeTeclas::Controle, EFamiliaDeBotoes::PlayStation) == EFamiliaDeBotoes::PlayStation);
    CONFERIR(FamiliaDoPerfil(EPerfilDeTeclas::Controle, EFamiliaDeBotoes::Teclado) == EFamiliaDeBotoes::Xbox);
    CONFERIR(FamiliaDoPerfil(EPerfilDeTeclas::Setas, EFamiliaDeBotoes::Nintendo) == EFamiliaDeBotoes::Teclado);
    CONFERIR(FamiliaDoPerfil(EPerfilDeTeclas::Teclado, EFamiliaDeBotoes::Teclado) == EFamiliaDeBotoes::Teclado);
    // A coluna do controle: o aparelho na mão, o último controle dele, o de outro jogador, Xbox.
    const EFamiliaDeBotoes Tec = EFamiliaDeBotoes::Teclado;
    CONFERIR(FamiliaDoControleNasOpcoes(EFamiliaDeBotoes::Nintendo, EFamiliaDeBotoes::PlayStation, {}) == EFamiliaDeBotoes::Nintendo);
    CONFERIR(FamiliaDoControleNasOpcoes(Tec, EFamiliaDeBotoes::PlayStation, {EFamiliaDeBotoes::Xbox}) == EFamiliaDeBotoes::PlayStation);
    CONFERIR(FamiliaDoControleNasOpcoes(Tec, Tec, {Tec, EFamiliaDeBotoes::PlayStation}) == EFamiliaDeBotoes::PlayStation);
    CONFERIR(FamiliaDoControleNasOpcoes(Tec, Tec, {Tec, Tec, Tec}) == EFamiliaDeBotoes::Xbox);
    CONFERIR(DesenhoDaTecla(EFamiliaDeBotoes::Nintendo, "Gamepad_FaceButton_Right") == "<img id=\"Nintendo_Direita\"/>");
    CONFERIR(DesenhoDaTecla(EFamiliaDeBotoes::Teclado, "SpaceBar") == "<tecla>Espaço</>");
    CONFERIR(DesenhoDaTecla(EFamiliaDeBotoes::Teclado, "").empty());

    FTeclas Padroes;
    Padroes.Perfis[static_cast<int>(EPerfilDeTeclas::Controle)].Tecla[static_cast<int>(EBotaoDoJogo::Soco)] = "Gamepad_FaceButton_Left";
    Padroes.Perfis[static_cast<int>(EPerfilDeTeclas::Setas)].Tecla[static_cast<int>(EBotaoDoJogo::Soco)] = "Z";
    FTeclas Teclas;
    CONFERIR(DesenhoDoBotao(EFamiliaDeBotoes::PlayStation, EPerfilDeTeclas::Controle, EBotaoDoJogo::Soco, Teclas, Padroes)
        == "<img id=\"PlayStation_Esquerda\"/>");
    CONFERIR(NomeDoBotaoNoAparelho(EFamiliaDeBotoes::PlayStation, EPerfilDeTeclas::Controle, EBotaoDoJogo::Soco, Teclas, Padroes) == "Quadrado");
    // A coluna do controle de quem está no teclado mostra o do Xbox, não uma tecla.
    CONFERIR(NomeDoBotaoNoAparelho(EFamiliaDeBotoes::Teclado, EPerfilDeTeclas::Controle, EBotaoDoJogo::Soco, Teclas, Padroes) == "X");
    CONFERIR(DesenhoDoBotao(EFamiliaDeBotoes::Xbox, EPerfilDeTeclas::Setas, EBotaoDoJogo::Soco, Teclas, Padroes) == "<tecla>Z</>");
    // Trocada vale a do jogador.
    CONFERIR(TrocarTecla(Teclas, Padroes, EPerfilDeTeclas::Controle, EBotaoDoJogo::Soco, "Gamepad_RightShoulder") == EResultadoDaTroca::Trocou);
    CONFERIR(NomeDoBotaoNoAparelho(EFamiliaDeBotoes::Nintendo, EPerfilDeTeclas::Controle, EBotaoDoJogo::Soco, Teclas, Padroes) == "R");
    // Sem padrão anotado: vazio (a tela mostra um traço).
    CONFERIR(DesenhoDoBotao(EFamiliaDeBotoes::Xbox, EPerfilDeTeclas::Wasd, EBotaoDoJogo::Furia, Teclas, Padroes).empty());

    CONFERIR(PerfisNasOpcoes(false).size() == 1 && PerfisNasOpcoes(false)[0] == EPerfilDeTeclas::Controle);
    CONFERIR(PerfisNasOpcoes(true).size() == static_cast<size_t>(NumeroDePerfis));

    // O texto em volta das marcas sai escapado para o texto rico, antes e depois da marca.
    FTeclasFixas Fixas;
    CONFERIR(TrocarMarcas("a<b {soco} c&d", EFamiliaDeBotoes::Xbox, EPerfilDeTeclas::Controle, FTeclas(), Padroes, Fixas)
        == "a&lt;b <img id=\"Xbox_Esquerda\"/> c&amp;d");
    CONFERIR(TrocarMarcasPorNomes("a<b {soco}", EFamiliaDeBotoes::Xbox, EPerfilDeTeclas::Controle, FTeclas(), Padroes, Fixas) == "a<b X");
}

void LimitesPadraoSaoOsDoSangue()
{
    CasoAtual = "limites padrão";
    const FLimitesDeEfeitos Padrao;
    CONFERIR(Padrao.PartesNoChao == PartesNoChaoNoMaximo && Padrao.Manchas == ManchasNoMaximo);
    CONFERIR(Padrao.TempoDasPartes == TempoDasPartes && Padrao.TempoDasManchas == TempoDasManchas);
    CONFERIR(Padrao.Jatos == JatosNoMaximo && Padrao.EscalaDeEfeitos == 1.f);
}

void OpcoesDoPortatil()
{
    CasoAtual = "opções do portátil";
    CONFERIR(OpcoesPadraoDoPerfil(EPerfilDeDesempenho::Completo).TamanhoDoTexto == 1.f);
    const FOpcoes Portatil = OpcoesPadraoDoPerfil(EPerfilDeDesempenho::Portatil);
    CONFERIR(Portatil.TamanhoDoTexto > 1.f && Portatil.TamanhoDoTexto <= MaiorTexto);
    {
        // Só o texto muda: com o texto de volta a 1, o salvo escrito é igual ao padrão.
        FProgresso ComPortatil;
        ComPortatil.Opcoes = Portatil;
        ComPortatil.Opcoes.TamanhoDoTexto = 1.f;
        CONFERIR(EscreverProgresso(ComPortatil) == EscreverProgresso(FProgresso()));
    }
    // Primeira vez: o padrão do perfil.
    CONFERIR(ProgressoAoAbrir("", EPerfilDeDesempenho::Portatil).Opcoes.TamanhoDoTexto == Portatil.TamanhoDoTexto);
    CONFERIR(ProgressoAoAbrir(" \n", EPerfilDeDesempenho::Portatil).Opcoes.TamanhoDoTexto == Portatil.TamanhoDoTexto);
    CONFERIR(ProgressoAoAbrir("", EPerfilDeDesempenho::Completo).Opcoes.TamanhoDoTexto == 1.f);
    CONFERIR(ProgressoAoAbrir("", EPerfilDeDesempenho::Portatil).FaseAlcancada == 1);
    // Com salvo, vale a escolha do jogador, mesmo no portátil.
    FProgresso Meu;
    Meu.Opcoes.TamanhoDoTexto = 0.9f;
    const FProgresso Lido = ProgressoAoAbrir(EscreverProgresso(Meu), EPerfilDeDesempenho::Portatil);
    CONFERIR(Lido.Opcoes.TamanhoDoTexto > 0.89f && Lido.Opcoes.TamanhoDoTexto < 0.91f);
    // Salvo de antes da opção de texto (sem a linha): 1, mesmo no portátil (o salvo é de quem já jogava).
    CONFERIR(ProgressoAoAbrir("faseAlcancada=2\n", EPerfilDeDesempenho::Portatil).Opcoes.TamanhoDoTexto == 1.f);
}

void LeituraDoSalvo()
{
    CasoAtual = "leitura do salvo";
    const FLeituraDoArquivo Nada;
    const FLeituraDoArquivo Bom{true, true, true};
    const FLeituraDoArquivo Cortado{true, true, false};
    const FLeituraDoArquivo NaoVeio{true, false, false};
    CONFERIR(AvaliarLeitura({Nada, Nada}) == EResultadoDaLeitura::Novo);
    CONFERIR(AvaliarLeitura({}) == EResultadoDaLeitura::Novo);
    CONFERIR(AvaliarLeitura({Bom, Nada}) == EResultadoDaLeitura::Lido);
    CONFERIR(AvaliarLeitura({Cortado, Bom}) == EResultadoDaLeitura::Lido);      // a reserva salva
    CONFERIR(AvaliarLeitura({NaoVeio, Bom}) == EResultadoDaLeitura::Lido);
    CONFERIR(AvaliarLeitura({Cortado, Nada}) == EResultadoDaLeitura::Estragado);
    CONFERIR(AvaliarLeitura({Cortado, Cortado}) == EResultadoDaLeitura::Estragado);
    CONFERIR(AvaliarLeitura({NaoVeio, Nada}) == EResultadoDaLeitura::Falhou);
    CONFERIR(AvaliarLeitura({Cortado, NaoVeio}) == EResultadoDaLeitura::Falhou);   // a reserva pode estar inteira
    CONFERIR(LerDeNovo(EResultadoDaLeitura::Falhou) && !LerDeNovo(EResultadoDaLeitura::Estragado));
    CONFERIR(!PodeGravarPorCima(EResultadoDaLeitura::Falhou));
    CONFERIR(PodeGravarPorCima(EResultadoDaLeitura::Novo) && PodeGravarPorCima(EResultadoDaLeitura::Lido)
        && PodeGravarPorCima(EResultadoDaLeitura::Estragado));
}

void ArmadilhasPorFase()
{
    CasoAtual = "Armadilhas por fase (bíblia, seção 8)";
    std::vector<std::string> Erros;
    const std::vector<FArmadilha> Todas = LerArmadilhas(LerArquivo("Data/Armadilhas.csv"), Erros);
    CONFERIR(Erros.empty());
    // Cada fase tem as suas; todas vão para a Sala de Treino.
    const char* PorFase[5][4] = {
        {nullptr, nullptr, nullptr, nullptr},
        {"braseiro", "sino", "escadaria", nullptr},
        {"estacas", "raizes", "troncos", nullptr},
        {"abismo", "espetos", "correntes", nullptr},
        {"beirada", "raio", "vitral", "ritual"},
    };
    int Contadas = 0;
    for (int Fase = 1; Fase <= 4; ++Fase)
    {
        for (const char* Id : PorFase[Fase])
        {
            if (!Id) continue;
            const FArmadilha* A = AcharArmadilha(Todas, Id);
            CONFERIR(A != nullptr);
            if (!A) continue;
            ++Contadas;
            CONFERIR(ArmadilhaNaFase(*A, Fase));
            CONFERIR(ArmadilhaNaFase(*A, 0));
            for (int Outra = 1; Outra <= 4; ++Outra)
                if (Outra != Fase) CONFERIR(!ArmadilhaNaFase(*A, Outra));
        }
    }
    CONFERIR(Contadas == static_cast<int>(Todas.size()));
    // Fase ilegível é erro; sem a coluna, a armadilha não está em fase nenhuma (e ainda se lê).
    std::vector<std::string> ErrosRuins;
    LerArmadilhas("Name,Recarga,Fases\nx,1,1 dois\n", ErrosRuins);
    CONFERIR(ErrosRuins.size() == 1);
    std::vector<std::string> ErrosSem;
    const std::vector<FArmadilha> Sem = LerArmadilhas("Name,Recarga\nx,1\n", ErrosSem);
    CONFERIR(ErrosSem.empty() && Sem.size() == 1 && Sem[0].Fases.empty());
}

void CamadaDoCorpo()
{
    CasoAtual = "Camada do corpo: ajuste do golpe";
    FGolpe Soco;
    Soco.Id = "soco1";
    Soco.Alcance = 160.f;
    const FPlano Frente{ 1.f, 0.f };
    // Alvo a 250 cm na frente: o ideal é 96 cm (0,6 do alcance); anda 150 (o máximo), não os 154 que faltam.
    {
        const FAjusteDoGolpe A = AjustarGolpe(Soco, { FPlano{ 250.f, 0.f } }, Frente);
        CONFERIR(A.TemAlvo && A.Alvo == 0);
        CONFERIR(std::fabs(A.Anda - AjusteMaximo) < 0.01f);
        CONFERIR(std::fabs(A.Destino.X - AjusteMaximo) < 0.01f && std::fabs(A.Destino.Y) < 0.01f);
        CONFERIR(std::fabs(A.Rumo) < 0.01f);
    }
    // A 150 cm: anda 54 e para com o alvo a 96 cm.
    {
        const FAjusteDoGolpe A = AjustarGolpe(Soco, { FPlano{ 150.f, 0.f } }, Frente);
        CONFERIR(std::fabs(A.Anda - 54.f) < 0.01f);
    }
    // Já perto (80 cm): gira, mas não anda nem recua.
    {
        const FAjusteDoGolpe A = AjustarGolpe(Soco, { FPlano{ 0.f, 80.f } }, FPlano{ 0.707f, 0.707f });
        CONFERIR(A.TemAlvo && A.Anda == 0.f);
        CONFERIR(std::fabs(A.Rumo - 90.f) < 0.01f);
    }
    // Golpe curto: o ideal nunca é menor que a distância mínima (os corpos não se encaixam).
    {
        FGolpe Curto = Soco;
        Curto.Alcance = 60.f;
        const FAjusteDoGolpe A = AjustarGolpe(Curto, { FPlano{ 150.f, 0.f } }, Frente);
        CONFERIR(std::fabs(A.Anda - (150.f - DistanciaMinima)) < 0.01f);
    }
    // Fora do cone (60°) ou longe demais: nada.
    CONFERIR(!AjustarGolpe(Soco, { FPlano{ 100.f, 173.2f } }, Frente).TemAlvo);
    CONFERIR(!AjustarGolpe(Soco, { FPlano{ Soco.Alcance + AjusteMaximo + 10.f, 0.f } }, Frente).TemAlvo);
    CONFERIR(!AjustarGolpe(Soco, {}, Frente).TemAlvo);
    // Dois alvos: o mais perto e alinhado, como o golpe direcional.
    {
        const std::vector<FPlano> Dois{ FPlano{ 280.f, 0.f }, FPlano{ 140.f, 20.f } };
        CONFERIR(AjustarGolpe(Soco, Dois, Frente).Alvo == EscolherAlvoNaDirecao(Dois, Frente, Soco.Alcance + AjusteMaximo, MeioConeDoAjuste));
        CONFERIR(AjustarGolpe(Soco, Dois, Frente).Alvo == 1);
    }
    // Giro do Shen (dos dois lados): não ajusta.
    {
        FGolpe Giro = Soco;
        Giro.DosDoisLados = true;
        CONFERIR(!AjustarGolpe(Giro, { FPlano{ 150.f, 0.f } }, Frente).TemAlvo);
    }
    // Investida e projétil: só giram, e procuram mais longe.
    {
        FGolpe Investida = Soco;
        Investida.Avanco = 1000.f;
        Investida.Ativo = 0.3f;
        const FAjusteDoGolpe A = AjustarGolpe(Investida, { FPlano{ 500.f, 100.f } }, Frente);
        CONFERIR(A.TemAlvo && A.Anda == 0.f && A.Destino.X == 0.f);
        CONFERIR(A.Rumo > 10.f && A.Rumo < 12.f);
        FGolpe Flecha;
        Flecha.Tipo = ETipoGolpe::Projetil;
        Flecha.Alcance = 0.f;
        const FAjusteDoGolpe B = AjustarGolpe(Flecha, { FPlano{ 1200.f, 0.f } }, Frente);
        CONFERIR(B.TemAlvo && B.Anda == 0.f);
        CONFERIR(!AjustarGolpe(Flecha, { FPlano{ AlcanceDaMira + 1.f, 0.f } }, Frente).TemAlvo);
    }

    CasoAtual = "Camada do corpo: a parte atingida";
    auto Parte = [](const char* Id, const char* Coluna) {
        FGolpe G;
        G.Id = Id;
        G.Parte = Coluna;
        return ParteDoGolpe(G);
    };
    CONFERIR(Parte("soco1", "") == EParteDoCorpo::Peito);
    CONFERIR(Parte("soco3", "") == EParteDoCorpo::Cabeca);
    CONFERIR(Parte("chute", "") == EParteDoCorpo::Barriga);
    CONFERIR(Parte("chuteAereo", "") == EParteDoCorpo::Peito);
    CONFERIR(Parte("rasteira", "") == EParteDoCorpo::Pernas);
    CONFERIR(Parte("pisao", "") == EParteDoCorpo::Pernas);
    CONFERIR(Parte("soco1", "pernas") == EParteDoCorpo::Pernas);
    CONFERIR(ParteValida("") && ParteValida("cabeca") && !ParteValida("braco"));
    // A coluna na tabela: lida, e valor desconhecido é erro.
    {
        std::vector<std::string> Erros;
        const std::vector<FGolpe> Lidos = LerGolpes("Name,Lutador,Golpe,Parte\nlong.soco1,long,soco1,cabeca\nlong.soco2,long,soco2,\n", Erros);
        CONFERIR(Erros.empty() && Lidos.size() == 2);
        CONFERIR(Lidos.size() == 2 && Lidos[0].Parte == "cabeca" && Lidos[1].Parte.empty());
        std::vector<std::string> ErrosRuins;
        LerGolpes("Name,Lutador,Golpe,Parte\nlong.soco1,long,soco1,braco\n", ErrosRuins);
        CONFERIR(ErrosRuins.size() == 1);
    }
    // As tabelas de verdade continuam lendo sem erro, e todo golpe cai numa parte.
    for (const char* Arquivo : { "Data/Golpes.csv", "Data/GolpesDosChefes.csv", "Data/GolpesDosPoderes.csv" })
    {
        std::vector<std::string> Erros;
        const std::vector<FGolpe> Todos = LerGolpes(LerArquivo(Arquivo), Erros);
        CONFERIR(Erros.empty() && !Todos.empty());
    }

    CasoAtual = "Camada do corpo: a reação";
    FPancada P;
    P.Frente = FPlano{ 1.f, 0.f };
    P.DeOnde = FPlano{ 100.f, 0.f };     // quem bateu está na frente
    P.Parte = EParteDoCorpo::Peito;
    // Golpe fraco e golpe forte: o forte cede mais e por mais tempo; o impulso é para trás (longe de quem bateu).
    P.Dano = 0.f;
    const FReacaoDoCorpo Fraco = ReagirNoCorpo(P);
    CONFERIR(Fraco.Fisica && !Fraco.BonecoDePano);
    CONFERIR(std::fabs(Fraco.Peso - PesoMinimo) < 1e-4f && std::fabs(Fraco.Duracao - DuracaoMinima) < 1e-4f);
    P.Dano = 60.f;
    const FReacaoDoCorpo Forte = ReagirNoCorpo(P);
    CONFERIR(std::fabs(Forte.Peso - PesoMaximo) < 1e-4f && std::fabs(Forte.Duracao - DuracaoMaxima) < 1e-4f);
    CONFERIR(Forte.Impulso.X < 0.f && std::fabs(Forte.Impulso.X + ImpulsoDoCorpoMaximo) < 0.01f);
    CONFERIR(!Forte.PelasCostas);
    P.Dano = 15.f;
    const FReacaoDoCorpo Medio = ReagirNoCorpo(P);
    CONFERIR(Medio.Peso > Fraco.Peso && Medio.Peso < Forte.Peso);
    CONFERIR(std::fabs(Medio.Impulso.X + 15.f * ImpulsoDoCorpoPorDano) < 0.01f);
    // De que lado: a direita de quem olha para +X é +Y (eixos da Unreal).
    P.DeOnde = FPlano{ 0.f, 100.f };
    CONFERIR(ReagirNoCorpo(P).PelaDireita);
    P.DeOnde = FPlano{ 0.f, -100.f };
    CONFERIR(!ReagirNoCorpo(P).PelaDireita);
    P.DeOnde = FPlano{ -100.f, 0.f };
    CONFERIR(ReagirNoCorpo(P).PelasCostas);
    CONFERIR(ReagirNoCorpo(P).Impulso.X > 0.f);
    // Quem voa já voa pelo movimento: sem física parcial.
    for (EReacao Voo : { EReacao::Lancado, EReacao::Malabarismo, EReacao::Derrubado })
    {
        P.Reacao = Voo;
        const FReacaoDoCorpo R = ReagirNoCorpo(P);
        CONFERIR(!R.Fisica && !R.BonecoDePano);
    }
    // Morto no vão do cenário: cai reto. Com o impulso da morte, o corpo passava por cima do abismo.
    P.Reacao = EReacao::Morto;
    P.Dano = 100000.f;
    P.NoVao = true;
    const FReacaoDoCorpo NoVao = ReagirNoCorpo(P);
    CONFERIR(NoVao.BonecoDePano && NoVao.CaiReto && NoVao.Impulso.X == 0.f && NoVao.Impulso.Y == 0.f && NoVao.Subida == 0.f);
    P.NoVao = false;
    CONFERIR(!ReagirNoCorpo(P).CaiReto && ReagirNoCorpo(P).Subida > 0.f);
    P.Dano = 15.f;
    // Defesa e armadura: pouco; a defesa sempre no peito.
    P.Reacao = EReacao::Bloqueou;
    P.Parte = EParteDoCorpo::Pernas;
    CONFERIR(ReagirNoCorpo(P).Fisica && ReagirNoCorpo(P).Peso == PesoDoBloqueio && ReagirNoCorpo(P).Parte == EParteDoCorpo::Peito);
    P.Reacao = EReacao::Aguentou;
    CONFERIR(ReagirNoCorpo(P).Peso == PesoDaArmadura && ReagirNoCorpo(P).Parte == EParteDoCorpo::Pernas);
    // Morto: corpo solto, com impulso entre o mínimo e o máximo, para longe de quem bateu.
    P.Reacao = EReacao::Morto;
    P.DeOnde = FPlano{ 100.f, 0.f };
    P.Dano = 1.f;
    const FReacaoDoCorpo Morto = ReagirNoCorpo(P);
    CONFERIR(Morto.BonecoDePano && !Morto.Fisica);
    CONFERIR(std::fabs(Morto.Impulso.X + ImpulsoDaMorteMinimo) < 0.01f);
    CONFERIR(std::fabs(Morto.Subida - ImpulsoDaMorteMinimo * SubidaDaMorte) < 0.01f);
    CONFERIR(Fraco.Subida == 0.f);
    P.Dano = 1000.f;
    CONFERIR(std::fabs(ReagirNoCorpo(P).Impulso.X + ImpulsoDaMorteMaximo) < 0.01f);
    // Sem direção (os dois no mesmo ponto): para trás de quem apanhou, sem dividir por zero.
    P.DeOnde = FPlano{ 0.f, 0.f };
    const FReacaoDoCorpo Junto = ReagirNoCorpo(P);
    CONFERIR(Junto.Impulso.X < 0.f && std::isfinite(Junto.Impulso.X) && std::isfinite(Junto.Impulso.Y));
    // Morto pelo pisão, já deitado: solto, mas sem voo, por maior que seja o dano.
    P.DeOnde = FPlano{ 100.f, 0.f };
    P.NoChao = true;
    const FReacaoDoCorpo Pisado = ReagirNoCorpo(P);
    CONFERIR(Pisado.BonecoDePano && !Pisado.Fisica);
    CONFERIR(Pisado.Impulso.X == 0.f && Pisado.Impulso.Y == 0.f && Pisado.Subida == 0.f);
    // De pé, o mesmo golpe voa.
    P.NoChao = false;
    CONFERIR(ReagirNoCorpo(P).Subida > 0.f);

    // Os mortos no chão, do mais velho para o mais novo.
    using D = EDestinoDoMorto;
    CONFERIR(DestinoDosMortos({}, 8).empty());
    // Todos na tela, dentro do limite: ficam.
    std::vector<FMortoNoChao> Mortos(3);
    CONFERIR(DestinoDosMortos(Mortos, 8) == std::vector<D>({ D::Fica, D::Fica, D::Fica }));
    // Fora da tela por tempo bastante: some; um instante fora (a câmera passando) não.
    Mortos[1].ForaDaTela = ForaDaTelaParaSumir;
    Mortos[2].ForaDaTela = ForaDaTelaParaSumir * 0.5f;
    CONFERIR(DestinoDosMortos(Mortos, 8) == std::vector<D>({ D::Fica, D::Some, D::Fica }));
    // Passou do limite na tela: o mais velho se desfaz; o que sai da tela não conta para o limite.
    CONFERIR(DestinoDosMortos(Mortos, 1) == std::vector<D>({ D::Desfaz, D::Some, D::Fica }));
    // Quem já se desfaz não conta e não é chamado de novo: o próximo mais velho é que sai.
    Mortos[1].ForaDaTela = 0.f;
    Mortos[0].Desfazendo = true;
    CONFERIR(DestinoDosMortos(Mortos, 1) == std::vector<D>({ D::Fica, D::Desfaz, D::Fica }));
    // Fora da tela, até o que se desfaz some de vez.
    Mortos[0].ForaDaTela = 5.f;
    CONFERIR(DestinoDosMortos(Mortos, 2)[0] == D::Some);
    // Limite zero ou negativo: nenhum fica na tela.
    std::vector<FMortoNoChao> Dois(2);
    CONFERIR(DestinoDosMortos(Dois, 0) == std::vector<D>({ D::Desfaz, D::Desfaz }));
    CONFERIR(DestinoDosMortos(Dois, -3) == std::vector<D>({ D::Desfaz, D::Desfaz }));
}

// Monta caminhos para os testes: retas e curvas amostradas, como a ponte amostra a spline do mapa.
struct FTracado
{
    std::vector<FPonto3> Pontos{ FPonto3{} };
    float RumoGraus = 0.f;      // 0 = X; positivo gira para a direita (para o Y)
    float Subida = 0.f;         // cm de altura por cm andado

    void Andar(float Cm)
    {
        const float R = RumoGraus / 57.2957795f;
        const FPonto3 U = Pontos.back();
        Pontos.push_back(FPonto3{ U.X + std::cos(R) * Cm, U.Y + std::sin(R) * Cm, U.Z + Subida * Cm });
    }
    void Reto(float Cm, float Passo = 100.f)
    {
        for (float Feito = 0.f; Feito + 0.5f < Cm; Feito += Passo)
        {
            Andar(std::min(Passo, Cm - Feito));
        }
    }
    // Graus positivos para a direita, em passos de 5 graus (a corda de cada passo).
    void Curva(float Raio, float Graus)
    {
        const float Passo = Graus > 0.f ? 5.f : -5.f;
        const float Corda = 2.f * Raio * std::sin(2.5f / 57.2957795f);
        for (float Feito = 0.f; std::fabs(Feito) + 0.01f < std::fabs(Graus); Feito += Passo)
        {
            RumoGraus += Passo * 0.5f;
            Andar(Corda);
            RumoGraus += Passo * 0.5f;
        }
    }
};

bool TemProblema(const std::vector<FProblemaDoCaminho>& Problemas, EProblemaDoCaminho Tipo)
{
    return std::any_of(Problemas.begin(), Problemas.end(), [Tipo](const FProblemaDoCaminho& P) { return P.Tipo == Tipo; });
}

void CaminhoDaFase()
{
    CasoAtual = "caminho da fase: sem caminho é a reta de sempre";
    {
        FCaminhoDaFase Reta;
        CONFERIR(!Reta.TemCaminho());
        const FNoCaminho No = Reta.Projetar(FPonto3{ 300.f, -50.f, 10.f });
        PERTO(No.Eixo, 300.f);
        PERTO(No.Lado, -50.f);
        PERTO(No.Altura, 0.f);
        const FPonto3 P = Reta.Ponto(300.f, -50.f);
        PERTO(P.X, 300.f);
        PERTO(P.Y, -50.f);
        PERTO(Reta.Rumo(500.f), 0.f);
        CONFERIR(ConferirCaminho(Reta, 9000.f, { 1250.f, 4625.f }).empty());
        // Um ponto só, ou pontos repetidos, também não fazem caminho.
        Reta.Definir({ FPonto3{ 5.f, 5.f, 0.f }, FPonto3{ 5.4f, 5.f, 0.f } });
        CONFERIR(!Reta.TemCaminho());
    }

    CasoAtual = "caminho da fase: reta de dois pontos, antes da entrada e depois do fim";
    {
        FCaminhoDaFase C;
        C.Definir({ FPonto3{ 0.f, 0.f, 0.f }, FPonto3{ 0.f, 0.f, 0.f }, FPonto3{ 9000.f, 0.f, 0.f } });
        CONFERIR(C.TemCaminho());
        PERTO(C.Comprimento(), 9000.f);
        FNoCaminho No = C.Projetar(FPonto3{ 4000.f, 250.f, 0.f });
        PERTO(No.Eixo, 4000.f);
        PERTO(No.Lado, 250.f);
        No = C.Projetar(FPonto3{ -200.f, 30.f, 0.f });
        PERTO(No.Eixo, -200.f);
        PERTO(No.Lado, 30.f);
        No = C.Projetar(FPonto3{ 9500.f, -40.f, 0.f });
        PERTO(No.Eixo, 9500.f);
        PERTO(No.Lado, -40.f);
        const FPonto3 P = C.Ponto(9500.f, 100.f);
        PERTO(P.X, 9500.f);
        PERTO(P.Y, 100.f);
    }

    CasoAtual = "caminho da fase: o lado tem sinal (direita positiva)";
    {
        FCaminhoDaFase C;
        C.Definir({ FPonto3{ 0.f, 0.f, 0.f }, FPonto3{ 1000.f, 1000.f, 0.f } });
        // Indo para X e Y ao mesmo tempo, o ponto (1000, 0) fica à esquerda.
        const FNoCaminho No = C.Projetar(FPonto3{ 1000.f, 0.f, 0.f });
        CONFERIR(std::fabs(No.Eixo - 707.107f) < 0.1f);
        CONFERIR(std::fabs(No.Lado + 707.107f) < 0.1f);
        CONFERIR(std::fabs(C.Rumo(500.f) - 45.f) < 0.01f);
    }

    CasoAtual = "caminho da fase: curva para a direita, ida e volta";
    {
        FTracado T;
        T.Reto(2000.f);
        T.Curva(2000.f, 90.f);
        T.Reto(3000.f);
        FCaminhoDaFase C;
        C.Definir(T.Pontos);
        const float Arco = 18.f * 2.f * 2000.f * std::sin(2.5f / 57.2957795f);
        CONFERIR(std::fabs(C.Comprimento() - (2000.f + Arco + 3000.f)) < 1.f);
        // Depois da curva anda para Y: o lado de dentro (a direita) é o X menor.
        const FPonto3 Fim = T.Pontos.back();
        FNoCaminho No = C.Projetar(FPonto3{ Fim.X + 100.f, Fim.Y - 1000.f, 0.f });
        CONFERIR(std::fabs(No.Eixo - (C.Comprimento() - 1000.f)) < 1.f);
        CONFERIR(std::fabs(No.Lado + 100.f) < 1.f);
        CONFERIR(std::fabs(C.Rumo(C.Comprimento() - 1000.f) - 90.f) < 0.5f);
        CONFERIR(std::fabs(C.Rumo(2000.f + Arco * 0.5f) - 45.f) < 3.f);
        CONFERIR(C.Rumo(500.f) < 0.5f);
        // Ida e volta pela curva, dos dois lados, sem saltos.
        bool bVoltou = true;
        for (float E = 1500.f; E < 2000.f + Arco + 500.f; E += 37.f)
        {
            for (const float Lado : { -450.f, 0.f, 450.f })
            {
                const FPonto3 P = C.Ponto(E, Lado);
                const FNoCaminho De = C.Projetar(P);
                const FPonto3 Q = C.Ponto(De.Eixo, De.Lado);
                bVoltou = bVoltou && std::fabs(De.Eixo - E) < 20.f && std::fabs(De.Lado - Lado) < 20.f
                          && std::hypot(Q.X - P.X, Q.Y - P.Y) < 20.f;
            }
        }
        CONFERIR(bVoltou);
        // O lado muda aos poucos: dois Eixos vizinhos, o mesmo lado, pontos vizinhos (sem salto na quina).
        bool bMacio = true;
        for (float E = 1500.f; E < 2000.f + Arco + 500.f; E += 10.f)
        {
            const FPonto3 A = C.Ponto(E, 450.f);
            const FPonto3 B = C.Ponto(E + 10.f, 450.f);
            bMacio = bMacio && std::hypot(B.X - A.X, B.Y - A.Y) < 20.f;
        }
        CONFERIR(bMacio);
        // A curva larga não tem problema; arenas nas retas, nem elas.
        CONFERIR(ConferirCaminho(C, C.Comprimento(), { 1200.f, C.Comprimento() - 1300.f }).empty());
    }

    CasoAtual = "caminho da fase: altura";
    {
        FCaminhoDaFase C;
        C.Definir({ FPonto3{ 0.f, 0.f, 0.f }, FPonto3{ 1000.f, 0.f, 0.f }, FPonto3{ 2000.f, 0.f, 300.f } });
        const FNoCaminho No = C.Projetar(FPonto3{ 1500.f, 50.f, 999.f });
        PERTO(No.Eixo, 1500.f);
        PERTO(No.Altura, 150.f);
        PERTO(C.Ponto(1500.f, 0.f).Z, 150.f);
        PERTO(C.Ponto(2600.f, 0.f).Z, 300.f);
        PERTO(C.Ponto(-300.f, 0.f).Z, 0.f);
        // O Eixo é medido no plano: a rampa não alonga a fase.
        PERTO(C.Comprimento(), 2000.f);
    }

    CasoAtual = "caminho da fase: o que o mapa não pode ter";
    {
        FCaminhoDaFase C;
        // Quina: dois pontos e uma curva de 90 graus seca.
        C.Definir({ FPonto3{ 0.f, 0.f, 0.f }, FPonto3{ 1000.f, 0.f, 0.f }, FPonto3{ 1000.f, 1000.f, 0.f } });
        std::vector<FProblemaDoCaminho> Problemas = ConferirCaminho(C, 2000.f, {});
        CONFERIR(Problemas.size() == 1 && Problemas[0].Tipo == EProblemaDoCaminho::Quina);
        CONFERIR(!Problemas.empty() && std::fabs(Problemas[0].Eixo - 1000.f) < 0.1f && std::fabs(Problemas[0].Valor - 90.f) < 0.1f);

        // Curva fechada: raio de 3 m, menor que a meia largura (6 m). Um problema só, não um por ponto.
        FTracado Fechada;
        Fechada.Reto(1000.f);
        Fechada.Curva(300.f, 90.f);
        Fechada.Reto(1000.f);
        C.Definir(Fechada.Pontos);
        Problemas = ConferirCaminho(C, C.Comprimento(), {});
        CONFERIR(Problemas.size() == 1 && Problemas[0].Tipo == EProblemaDoCaminho::CurvaFechada);
        CONFERIR(!Problemas.empty() && std::fabs(Problemas[0].Valor - 300.f) < 5.f);

        // Ladeira: 45 graus.
        C.Definir({ FPonto3{ 0.f, 0.f, 0.f }, FPonto3{ 1000.f, 0.f, 0.f }, FPonto3{ 2000.f, 0.f, 1000.f } });
        Problemas = ConferirCaminho(C, 2000.f, {});
        CONFERIR(TemProblema(Problemas, EProblemaDoCaminho::Ladeira));
        CONFERIR(!TemProblema(Problemas, EProblemaDoCaminho::Quina));

        // Rampa de 20 graus: anda, mas não serve para arena.
        FTracado Rampa;
        Rampa.Reto(3000.f);
        Rampa.Subida = std::tan(20.f / 57.2957795f);
        Rampa.Reto(3000.f);
        Rampa.Subida = 0.f;
        Rampa.Reto(3000.f);
        C.Definir(Rampa.Pontos);
        Problemas = ConferirCaminho(C, 9000.f, { 1200.f, 4500.f, 7800.f });
        CONFERIR(Problemas.size() == 1 && Problemas[0].Tipo == EProblemaDoCaminho::ArenaEmLadeira);
        CONFERIR(!Problemas.empty() && std::fabs(Problemas[0].Eixo - 4500.f) < 0.1f && std::fabs(Problemas[0].Valor - 20.f) < 0.5f);

        // Arena torta: a curva de 20 m de raio dentro dos 24 m da arena gira mais de 30 graus.
        FTracado Larga;
        Larga.Reto(3000.f);
        Larga.Curva(2000.f, 90.f);
        Larga.Reto(3000.f);
        C.Definir(Larga.Pontos);
        Problemas = ConferirCaminho(C, C.Comprimento(), { 3000.f + 1570.f });
        CONFERIR(Problemas.size() == 1 && Problemas[0].Tipo == EProblemaDoCaminho::ArenaTorta);

        // Perto de si: depois de 270 graus de curva, o caminho volta para perto da entrada.
        FTracado Volta;
        Volta.Reto(1000.f);
        Volta.Curva(700.f, 270.f);
        Volta.Reto(3000.f);
        C.Definir(Volta.Pontos);
        Problemas = ConferirCaminho(C, C.Comprimento(), {});
        CONFERIR(TemProblema(Problemas, EProblemaDoCaminho::PertoDeSi));
        CONFERIR(!TemProblema(Problemas, EProblemaDoCaminho::CurvaFechada));
        // Uma volta de 180 graus com folga (raio de 7 m) não acusa.
        FTracado Grampo;
        Grampo.Reto(3000.f);
        Grampo.Curva(700.f, 180.f);
        Grampo.Reto(3000.f);
        C.Definir(Grampo.Pontos);
        CONFERIR(!TemProblema(ConferirCaminho(C, C.Comprimento(), {}), EProblemaDoCaminho::PertoDeSi));

        // Curto: 30 m de caminho para uma fase de 90 m.
        C.Definir({ FPonto3{ 0.f, 0.f, 0.f }, FPonto3{ 3000.f, 0.f, 0.f } });
        Problemas = ConferirCaminho(C, 9000.f, {});
        CONFERIR(Problemas.size() == 1 && Problemas[0].Tipo == EProblemaDoCaminho::CaminhoCurto);
        CONFERIR(!Problemas.empty() && std::fabs(Problemas[0].Valor - 6000.f) < 0.1f);
        CONFERIR(std::string(DescreverProblemaDoCaminho(EProblemaDoCaminho::CaminhoCurto)).find("curto") != std::string::npos);
    }
}

// Fora do editor, o FName guarda um jeito só de escrever cada nome: "sombra" pode voltar da ponte como "Sombra".
void IdsSemCaixa()
{
    CasoAtual = "ids sem caixa";
    CONFERIR(MesmoId("sombra", "Sombra") && MesmoId("garraFlamejante", "GarraFlamejante") && MesmoId("", ""));
    CONFERIR(!MesmoId("soco1", "soco") && !MesmoId("long", "shen") && !MesmoId("a", ""));
    std::vector<std::string> Erros;
    const std::vector<FGolpe> Golpes = LerGolpes(LerArquivo("Data/Golpes.csv"), Erros);
    const FGolpe* DoSombra = AcharGolpe(Golpes, "Sombra.soco1");
    CONFERIR(DoSombra && DoSombra->Chave == "sombra.soco1");
    CONFERIR(AcharGolpe(Golpes, "long.Especial") != nullptr);
    const std::vector<FMelhoria> Melhorias = LerMelhorias(LerArquivo("Data/Melhorias.csv"), Erros);
    const FMelhoria* Vida = AcharMelhoria(Melhorias, "Vida");
    CONFERIR(Vida && Vida->Id == "vida" && AcharMelhoria(Melhorias, "FURIA") != nullptr);
    FCaminho C;
    C.Experiencia = 100000;
    CONFERIR(ComprarMelhoria(C, Melhorias, "Long", "Vida"));
    CONFERIR(NivelDaMelhoria(C, "long", "vida") == 1 && NivelDaMelhoria(C, "LONG", "VIDA") == 1);
    // As medidas das conquistas: o FName da ficha pode chegar como "EsquivasPerfeitas" no empacotado.
    FConquistas Q;
    SomarMedida(Q, "EsquivasPerfeitas", 3);
    SomarMedida(Q, "esquivasPerfeitas", 2);
    AnotarMaximo(Q, "NotaMaxima", 4);
    CONFERIR(Q.Contadores.size() == 2 && ValorDoContador(Q, "esquivasperfeitas") == 5);
    const FMedidasFixas Fixas = {{"inimigos", 7}};
    CONFERIR(ValorDaMedida(Q, Fixas, "notaMaxima") == 4 && ValorDaMedida(Q, Fixas, "Inimigos") == 7);
    CONFERIR(Erros.empty());
}

static void Traducao()
{
    // O idioma do sistema: português fica em português; o resto vai para o inglês.
    CONFERIR(IdiomaDaCultura("pt-BR") == EIdioma::Portugues && IdiomaDaCultura("PT_pt") == EIdioma::Portugues);
    CONFERIR(IdiomaDaCultura("pt") == EIdioma::Portugues && IdiomaDaCultura("en-US") == EIdioma::Ingles);
    CONFERIR(IdiomaDaCultura("ja") == EIdioma::Ingles && IdiomaDaCultura("") == EIdioma::Ingles);
    CONFERIR(IdiomaDaCultura("ptx") == EIdioma::Ingles);
    EIdioma Lido = EIdioma::Portugues;
    CONFERIR(LerIdioma("EN", Lido) && Lido == EIdioma::Ingles && !LerIdioma("fr", Lido) && Lido == EIdioma::Ingles);
    CONFERIR(std::string(PastaDoIdioma(EIdioma::Ingles)) == "en" && std::string(PastaDoIdioma(EIdioma::Portugues)).empty());

    // A tradução troca pelo texto, só nas colunas que ela traz; o que falta fica em português e volta na lista.
    std::vector<std::string> Erros;
    const FTraducao T = LerTraducao("Coluna,Portugues,Traducao\n"
                                    "Texto,\"Long, o chute.\",\"Long, the kick.\"\n"
                                    "Nome,Mestre Wu,Master Wu\n"
                                    "Nome,Sem tradução,\n"
                                    "Nome,Mestre Wu,Outro\n", Erros);
    CONFERIR(Erros.size() == 1 && T.PorColuna.size() == 2);
    std::vector<std::string> Faltas;
    const std::string Tabela = "Cena,Quem,Nome,Texto\n0.1,wu,Mestre Wu,\"Long, o chute.\"\n0.2,wu,Mestre Wu,Outra fala\n";
    const std::string Mesclada = MesclarTraducao(Tabela, T, Faltas);
    std::vector<std::string> Cabecalho;
    std::vector<std::string> ErrosDaLeitura;
    const std::vector<FLinhaCsv> Linhas = LerCsv(Mesclada, Cabecalho, ErrosDaLeitura);
    CONFERIR(ErrosDaLeitura.empty() && Linhas.size() == 2 && Cabecalho.size() == 4);
    CONFERIR(Linhas[0].Campos[2] == "Master Wu" && Linhas[0].Campos[3] == "Long, the kick." && Linhas[0].Campos[1] == "wu");
    CONFERIR(Linhas[1].Campos[3] == "Outra fala" && Faltas.size() == 1 && Faltas[0] == "Texto: Outra fala");
    // Aspas e vírgulas sobrevivem à volta; sem tradução, a tabela passa inteira; tabela com erro passa inteira.
    CONFERIR(CampoDoCsv("a \"b\", c") == "\"a \"\"b\"\", c\"" && CampoDoCsv("simples") == "simples");
    CONFERIR(MesclarTraducao(Tabela, FTraducao{}, Faltas) == Tabela);
    const std::string Torta = "A,Nome\n1,Mestre Wu,extra\n";
    CONFERIR(MesclarTraducao(Torta, T, Faltas) == Torta);
    CONFERIR(LerTraducao("", Erros).PorColuna.empty());
}

// Um tradutor de mentira para os testes: troca três textos e deixa o resto; conta as faltas avisadas.
static int FaltasAvisadasNoTeste = 0;
static std::string TradutorDeTeste(const std::string& Portugues, bool bAvisarSeFaltar)
{
    if (Portugues == "COMBO ×{n}") return "{n}-HIT COMBO";
    if (Portugues == "{n} h {m} min") return "{n} hr {m} min";
    if (Portugues == "Espaço") return "Space";
    if (bAvisarSeFaltar) ++FaltasAvisadasNoTeste;
    return Portugues;
}

static void TextosDaTela()
{
    // Sem tradutor, o núcleo fica em português; a marca não muda nada.
    CONFERIR(std::string(PDS_TX("FINALIZAÇÃO")) == "FINALIZAÇÃO");
    CONFERIR(TextoDaTela("Foco") == "Foco");
    CONFERIR(TrocarNumero("Custa {n} de chi, {n}.", 30) == "Custa 30 de chi, 30.");
    CONFERIR(TrocarMarca("{n} de {total}", "{total}", "9") == "{n} de 9");
    // Com tradutor, os textos montados no núcleo já saem traduzidos, com o número no lugar que a tradução quiser.
    DefinirTradutorDaTela(&TradutorDeTeste);
    CONFERIR(TextoDoCombo(15) == "15-HIT COMBO");
    CONFERIR(TextoDoTempo(3 * 3600 + 5 * 60) == "3 hr 05 min");
    CONFERIR(NomeEscritoDaTecla(EFamiliaDeBotoes::Teclado, "SpaceBar") == "Space");
    // O nome que não é palavra ("LB") passa sem aviso de falta; o texto marcado que faltar avisa.
    const int FaltasAntes = FaltasAvisadasNoTeste;
    CONFERIR(NomeEscritoDaTecla(EFamiliaDeBotoes::Xbox, "Gamepad_LeftShoulder") == "LB");
    CONFERIR(FaltasAvisadasNoTeste == FaltasAntes);
    CONFERIR(TextoDaTela("Foco") == "Foco" && FaltasAvisadasNoTeste == FaltasAntes + 1);
    DefinirTradutorDaTela(nullptr);
    CONFERIR(TextoDoCombo(15) == "COMBO ×15");
}

// Os três sinos do portão (Nucleo/PDSSinos.h): grave, médio e agudo, nesta ordem.
static void TestarSinos()
{
    FPuzzleDosSinos P;
    CONFERIR(BaterNoSino(P, 0) == EEventoDosSinos::Nada);              // dormindo: ninguém chegou ao portão
    AcordarSinos(P);
    FAvancoDosSinos A = AvancarSinos(P, 1.f);
    CONFERIR(A.Nota == 0);                                             // o portão começa a repetir a melodia
    A = AvancarSinos(P, IntervaloDaMelodia);
    CONFERIR(A.Nota == 1);
    A = AvancarSinos(P, IntervaloDaMelodia);
    CONFERIR(A.Nota == 2);
    A = AvancarSinos(P, IntervaloDaMelodia);
    CONFERIR(A.Nota == -1);                                            // e descansa antes de repetir

    CONFERIR(BaterNoSino(P, 0) == EEventoDosSinos::Certo);
    CONFERIR(BaterNoSino(P, 0) == EEventoDosSinos::Nada && P.Passo == 1);   // o segundo soco no mesmo sino não é erro
    CONFERIR(AvancarSinos(P, 0.1f).Nota == -1);                        // o portão se cala enquanto se toca
    CONFERIR(BaterNoSino(P, 2) == EEventoDosSinos::Errado && P.Passo == 0);
    CONFERIR(BaterNoSino(P, 2) == EEventoDosSinos::Nada && P.Erros == 1);   // o resto da sequência de socos não erra de novo
    CONFERIR(BaterNoSino(P, 0) == EEventoDosSinos::Certo);
    CONFERIR(BaterNoSino(P, 1) == EEventoDosSinos::Certo);
    CONFERIR(BaterNoSino(P, 2) == EEventoDosSinos::Resolvido && P.Aberto && P.ComPremio);
    CONFERIR(BaterNoSino(P, 0) == EEventoDosSinos::Nada);
    CONFERIR(BaterNoSino(P, 7) == EEventoDosSinos::Nada);

    // Ninguém fica preso: aos 40 s a dica acende no sino da vez; aos 90 s o portão abre sozinho, sem o prêmio.
    FPuzzleDosSinos Q;
    AcordarSinos(Q);
    CONFERIR(BaterNoSino(Q, 0) == EEventoDosSinos::Certo && SinoDaDica(Q) == -1);
    bool Acendeu = false, Abriu = false;
    float Quando = 0.f;
    for (int i = 0; i < 1000 && !Abriu; ++i)
    {
        A = AvancarSinos(Q, 0.1f);
        Quando += 0.1f;
        Acendeu = Acendeu || A.AcendeuDica;
        CONFERIR(!Acendeu || Quando > TempoDaDica - 0.2f);
        Abriu = A.AbriuSozinho;
    }
    CONFERIR(Acendeu && Abriu && std::fabs(Quando - TempoDeAbrir) < 0.3f);
    CONFERIR(Q.Aberto && !Q.ComPremio && SinoDaDica(Q) == -1);
    FPuzzleDosSinos R;
    AcordarSinos(R);
    BaterNoSino(R, 0);
    AvancarSinos(R, TempoDaDica + 1.f);
    CONFERIR(SinoDaDica(R) == 1);
    // Errar justo no primeiro sino: um toque novo nele, passada a janela, vale como começo.
    BaterNoSino(R, 1);
    CONFERIR(BaterNoSino(R, 0) == EEventoDosSinos::Errado);
    AvancarSinos(R, JanelaDoMesmoToque + 0.1f);
    CONFERIR(BaterNoSino(R, 0) == EEventoDosSinos::Certo);
}

int main()
{
    TestarSinos();
    Traducao();
    TextosDaTela();
    IdsSemCaixa();
    FasesDoGolpe();
    SequenciaSoEmendaQuemAcertou();
    RitmoDaMontagemNoAcerto();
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
    TabelaDeLutadores();
    Ia();
    Agarrao();
    Chefes();
    Fase();
    CaminhoVivo();
    CaminhoDaNevoa();
    BeiraQueCai();
    QuatroComportas();
    QuatroSelos();
    Vidas();
    Progresso();
    Escolha();
    Controles();
    Camera();
    Sangue();
    ReacaoAoGolpe();
    ApertoDoBando();
    AlturaDoTiro();
    Finalizacoes();
    LutaDosChefes();
    GolpeConjunto();
    PoderesEFuria();
    Armadilhas();
    CaminhoDoMonge();
    EsquivaEDirecional();
    TrilhaESom();
    NotaDeEstilo();
    JuntosEMelhor();
    GolpeFinalDosChefes();
    Conquistas();
    Dicas();
    Pausa();
    CenasDaHistoria();
    ResultadoDaFase();
    Sobrevivencia();
    Acessibilidade();
    DesafiosDeCombo();
    ModoAprendiz();
    TempoEMedalhas();
    InimigosDeElite();
    TrocarBotoes();
    TrajesDosMonges();
    PlacarLocal();
    DesafioDoDia();
    ArmasDoCenario();
    Bestiario();
    DesafioDosQuatro();
    Creditos();
    EstatisticasDoMenu();
    EscolherFase();
    AtaqueEmDupla();
    ListaDeGolpes();
    CorrerEInvestida();
    FuriaECouracado();
    PassoDaEsquiva();
    CercoDe360();
    Santuario();
    ArvoreDeHabilidades();
    RastroDeBrasa();
    ParaTrasDoPoder();
    Vasos();
    Anuncios();
    QuemFala();
    ModoFoto();
    Carregamento();
    Provocacao();
    CameraLentaDoFim();
    Continuar();
    Vibracao();
    AvisoDeGolpe();
    Reliquias();
    CaminhoDoMestre();
    LegendasDeSom();
    Aparar();
    Pisao();
    Postura();
    Quique();
    ArmadilhasQueFaltavam();
    DesenhosDeBotao();
    Gravacao();
    ComandoComMarcasDaLista();
    ConfirmarNaPlataforma();
    PerfilDeDesempenho();
    DesenhosNasOpcoes();
    LimitesPadraoSaoOsDoSangue();
    OpcoesDoPortatil();
    LeituraDoSalvo(); ArmadilhasPorFase(); CamadaDoCorpo(); CaminhoDaFase();
    std::printf("%d conferências, %d falhas\n", Conferidos, Falhas);
    return Falhas == 0 ? 0 : 1;
}
