// PUNHOS DE SHAOLIN — os três poderes de chi de cada monge e a Fúria. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Poderes (bíblia, seção 5): RT solta um poder de chi; a direção escolhe qual dos três (parado, para a frente, para
// trás, em relação a para onde o monge olha). Cada poder libera num capítulo (Data/Poderes.csv); pedido de um poder
// ainda trancado sai o primeiro (o de sempre). Na sala de treino (fase 0), todos valem.
//
// Fúria (LT + RT, chi cheio): o monge gasta todo o chi e, por alguns segundos, bate mais forte, anda mais rápido e
// aguenta golpe sem parar o seu (como a armadura do Bruto). Na Fúria o chi não enche.
#pragma once

#include "PDSRegras.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

enum class EComandoDoPoder { Parado, Frente, Tras };

struct FPoder
{
    std::string Chave;          // "<lutador>.<golpe>"
    std::string Lutador;
    std::string Golpe;          // coluna Golpe da tabela de golpes
    EComandoDoPoder Comando = EComandoDoPoder::Parado;
    int Capitulo = 1;           // a partir de qual capítulo (fase) vale
};

// Lê Data/Poderes.csv. Linha com erro não entra.
std::vector<FPoder> LerPoderes(const std::string& Csv, std::vector<std::string>& Erros);

// O comando pela mira em relação a para onde o monge olha (cosseno) e a força da mira (0 a 1). Mesmos limites da
// finalização: mira fraca é parado; até 60° da frente é frente; até 60° de trás é trás.
EComandoDoPoder ComandoDoPoder(float MiraParaAFrente, float ForcaDaMira);

// O "para trás" (e o "para a frente") é em relação a para onde o monge olhava quando o analógico foi para lá: o monge
// vira para a mira em menos de um quinto de segundo, e sem esta memória o "trás + RT" quase sempre sairia "frente".
// Vale por JanelaDoOlharAntigo depois que a mira parou de girar; segurando parado mais que isso, vale o olhar de
// agora. Girar o analógico devagar (por baixo, da direita até a esquerda) não troca o olhar guardado: conta o de
// antes do giro. Um salto grande da mira (mais de 60° de um quadro para o outro) guarda o olhar daquele instante.
constexpr float JanelaDoOlharAntigo = 0.4f;
constexpr float CossenoDaMiraParada = 0.9976f;     // até 4° por quadro é a mira parada (o ruído do analógico)

struct FOlharAntesDaMira
{
    float X = 1.f, Y = 0.f;     // para onde o monge olhava quando a mira começou (normalizado)
    float MiraX = 0.f, MiraY = 0.f;
    float Idade = 0.f;          // segundos com a mira parada
    bool ComMira = false;
    float UltimoX = 0.f, UltimoY = 0.f;     // o olhar do quadro anterior (zero: ainda não houve)
};

// A cada quadro, com a mira do analógico e o olhar do monge (no chão, não precisam vir normalizados).
void AnotarOlharDaMira(FOlharAntesDaMira& Memoria, float MiraX, float MiraY, float OlharX, float OlharY, float Dt);

// O olhar que vale para escolher o comando: o de antes de virar, dentro da janela; senão o de agora.
void OlharParaOComando(const FOlharAntesDaMira& Memoria, float OlharX, float OlharY, float& SaidaX, float& SaidaY);

bool PoderLiberado(const FPoder& Poder, int Fase);

// A fase que libera os poderes (a que vai para PoderLiberado). Na história, a maior entre a jogada e a alcançada: quem
// chegou ao capítulo 3 não perde o poder ao rejogar a fase 1. Nas arenas (sobrevivência, desafios: fase além da
// última da história), a alcançada. Fase 0 (sala de treino): todos.
int FaseQueLiberaPoderes(int FaseJogada, int FaseAlcancada);

// O golpe (coluna Golpe) que sai. Trancado ou sem poder nesse comando: o parado. Vazio se o lutador não tem poder.
std::string EscolherPoder(const std::vector<FPoder>& Poderes, const std::string& Lutador, EComandoDoPoder Comando, int Fase);

// Os golpes dos poderes que valem nesta fase, na ordem parado, frente, trás (para a interface mostrar).
std::vector<std::string> PoderesLiberados(const std::vector<FPoder>& Poderes, const std::string& Lutador, int Fase);

// ── Fúria ────────────────────────────────────────────────────────────────────────────────
constexpr float DuracaoDaFuria = 8.f;           // s
constexpr float DanoNaFuria = 1.5f;             // multiplica o dano dos golpes de perto
constexpr float RapidezNaFuria = 1.15f;         // multiplica a velocidade de andar e correr

struct FFuria
{
    float Resta = 0;            // s que ainda restam (0 = fora da Fúria)
    float Duracao = 0;          // s que ela tinha ao começar, já com a melhoria (para a barra esvaziar de 1 a 0)
    int ChiParado = 0;          // o chi não enche na Fúria: fica neste valor (ou abaixo, se gastar) até ela acabar
};

// Começa com o chi cheio (ou chi infinito, para ensaiar): gasta todo o chi. Extra são os s da melhoria
// "Fúria mais longa". Falso se não deu.
bool ComecarFuria(FFuria& Furia, FCombo& Combo, bool ChiInfinito, float Extra = 0.f);
// Devolve true no quadro em que a Fúria acaba.
bool AvancarFuria(FFuria& Furia, float Dt);
bool EstaNaFuria(const FFuria& Furia);
// O chi não enche na Fúria, venha de onde vier (esquiva, aparar, finalização, pergaminho, armadilha, provocação):
// devolve o chi ao valor parado. Chamar a cada quadro e antes de mostrar o chi.
void SegurarChiNaFuria(FCombo& Combo, FFuria& Furia);
// De 1 (acabou de começar) a 0 (fora da Fúria), para a barra.
float FracaoDaFuria(const FFuria& Furia);
// Acaba com a Fúria na hora (morte, finalizado, renascer). Devolve true se ela estava valendo.
bool EncerrarFuria(FFuria& Furia);
// O golpe de perto na Fúria: mais dano.
FAcertoEntrada GolpeNaFuria(FAcertoEntrada Entrada, const FFuria& Furia);

} // namespace Regras
} // namespace PDS
