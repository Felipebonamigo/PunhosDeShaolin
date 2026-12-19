// PUNHOS DE SHAOLIN — o modo foto, aberto pela pausa. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Bíblia, seção 36: o jogo é para ser bonito de ver, e o jogador vai querer guardar o golpe. Na pausa, o item "Modo
// foto" solta a câmera do grupo: quem pausou (o dono) a leva para onde quiser dentro de um raio em volta do ponto que
// a câmera olhava (não dá para atravessar o mapa nem ver por trás do cenário), gira, aproxima e escolhe filtro,
// desfoque e vinheta num painel. Confirmar esconde o painel para a foto (a captura é a da Steam, F12, ou a do
// sistema); Voltar fecha e devolve a câmera ao grupo, de volta ao menu da pausa. O jogo continua parado o tempo todo.
//
// Unidades: cm, s e graus, no eixo do mundo da Unreal (X para a frente, Y para a direita, Z para cima; a guinada gira
// de X para Y). Inclinação positiva olha para cima.
#pragma once

#include <string>

namespace PDS
{
namespace Regras
{

struct FPonto3
{
    float X = 0;
    float Y = 0;
    float Z = 0;
};

enum class EFiltroDaFoto { Natural, PretoEBranco, Sepia, Nanquim, Entardecer, Inverno };
constexpr int QuantosFiltrosDaFoto = 6;

// Os itens do painel, de cima para baixo.
enum class EAjusteDaFoto { CampoDeVisao, Desfoque, Foco, Filtro, Vinheta, Rolagem, Recentrar };
constexpr int QuantosAjustesDaFoto = 7;

constexpr float RaioDaFoto = 1500.f;            // a câmera não se afasta mais que isto do ponto olhado
constexpr float AcimaDoChaoNaFoto = 15.f;       // e não desce abaixo do chão do grupo mais que isto
constexpr float VelocidadeDaFoto = 500.f;       // cm/s com o analógico no fim
constexpr float GiroDaFoto = 90.f;              // graus/s
constexpr float InclinacaoMaximaDaFoto = 85.f;
constexpr float CampoMinimoDaFoto = 20.f;
constexpr float CampoMaximoDaFoto = 100.f;
constexpr float PassoDoCampoDaFoto = 5.f;
constexpr float PassoDoDesfoque = 0.1f;          // o desfoque e a vinheta vão de 0 a 1
constexpr float PassoDoFoco = 50.f;              // cm; 0 é o foco automático (no ponto olhado)
constexpr float FocoMaximoDaFoto = 5000.f;
constexpr float PassoDaRolagem = 5.f;
constexpr float RolagemMaximaDaFoto = 45.f;
constexpr float VinhetaDaFoto = 0.4f;            // a vinheta ao abrir
constexpr float AberturaSemDesfoque = 32.f;      // f/32: quase tudo em foco
constexpr float AberturaComDesfoque = 1.2f;      // f/1.2: o fundo some

struct FModoFoto
{
    bool Aberto = false;
    int Dono = -1;                  // 0 a 3: o dono da pausa
    FPonto3 Centro;                 // o ponto que a câmera do grupo olhava
    float Chao = 0;                 // Z do chão embaixo dele
    // Como a câmera estava ao abrir (Recentrar volta para cá).
    FPonto3 PosicaoInicial;
    float GuinadaInicial = 0;
    float InclinacaoInicial = 0;
    float CampoInicial = 55;
    // Como está.
    FPonto3 Posicao;
    float Guinada = 0;
    float Inclinacao = 0;
    float Rolagem = 0;
    float CampoDeVisao = 55;
    float Desfoque = 0;
    float Foco = 0;                 // cm; 0 = automático
    EFiltroDaFoto Filtro = EFiltroDaFoto::Natural;
    float Vinheta = VinhetaDaFoto;
    int Ajuste = 0;                 // o item marcado no painel
    bool PainelEscondido = false;
};

// A cor de um filtro, para a pós-produção da câmera.
struct FCorDoFiltro
{
    float Saturacao = 1;
    float R = 1;                    // o ganho de cada canal
    float G = 1;
    float B = 1;
    float Contraste = 1;
};

// Abre com a câmera onde está. Centro é o ponto que ela olhava; Chao, a altura do chão do grupo. Se a posição da
// câmera já está fora do raio (uma câmera muito afastada), o raio cresce até ela, para não dar um pulo ao abrir.
void AbrirModoFoto(FModoFoto& Foto, int Dono, const FPonto3& Centro, float Chao, const FPonto3& Posicao,
                   float Guinada, float Inclinacao, float Campo);
void FecharModoFoto(FModoFoto& Foto);

// O raio que vale nesta foto (RaioDaFoto ou a distância inicial, o maior).
float RaioDestaFoto(const FModoFoto& Foto);

// Os comandos, só do dono (de outro, ou com o modo fechado, nada; devolvem se algo mudou).
// Frente e Direita (de -1 a 1) andam no plano, na direção da guinada; Subir, na vertical.
bool MoverFoto(FModoFoto& Foto, int Jogador, float Frente, float Direita, float Subir, float Dt);
// Guinada e Inclinacao de -1 a 1 (o analógico direito).
bool GirarFoto(FModoFoto& Foto, int Jogador, float Guinada, float Inclinacao, float Dt);
// Cima e baixo no painel (Passo -1 ou +1, dando a volta).
bool MoverNoPainelDaFoto(FModoFoto& Foto, int Jogador, int Passo);
// Esquerda e direita: muda o item marcado. Em Recentrar, qualquer lado põe a câmera de volta (sem mexer nos filtros).
bool AjustarFoto(FModoFoto& Foto, int Jogador, int Passo);
// Confirmar: esconde ou mostra o painel.
bool AlternarPainelDaFoto(FModoFoto& Foto, int Jogador);

// Põe a posição de volta no raio e acima do chão.
void RestringirFoto(FModoFoto& Foto);

EAjusteDaFoto AjusteMarcado(const FModoFoto& Foto);
// O f-stop do desfoque: de AberturaSemDesfoque (0) a AberturaComDesfoque (1), em escala de razão.
float AberturaDaFoto(float Desfoque);
// Onde fica o foco: o Foco escolhido, ou a distância até o ponto olhado.
float DistanciaDoFoco(const FModoFoto& Foto);
FCorDoFiltro DadosDoFiltro(EFiltroDaFoto Filtro);

// Os textos do painel ("Campo de visão", "55°", "Automático", "Sépia"). Os nomes saem em português (a ponte traduz);
// o valor é montado e já sai no idioma do jogo (PDSTextosDaTela.h).
std::string NomeDoAjusteDaFoto(EAjusteDaFoto Ajuste);
std::string NomeDoFiltroDaFoto(EFiltroDaFoto Filtro);
std::string ValorDoAjusteDaFoto(const FModoFoto& Foto, EAjusteDaFoto Ajuste);

} // namespace Regras
} // namespace PDS
