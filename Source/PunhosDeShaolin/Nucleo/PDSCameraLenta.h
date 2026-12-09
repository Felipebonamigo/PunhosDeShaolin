// PUNHOS DE SHAOLIN — a câmera lenta do fim da luta. Regras puras, sem Unreal (ver PDSRegras.h).
//
// O golpe que derruba o chefe merece ser visto: o mundo fica lento, a câmera sai do grupo, chega perto do chefe e dá
// uma volta em torno dele, e só então a fase segue (resultado, cena). O último inimigo de uma arena ganha uma câmera
// lenta curta, sem a volta. Tudo entra e sai suave (sem tranco no tempo nem na câmera). Os tempos aqui são de
// relógio (a ponte passa o tempo real do quadro, não o do mundo lento). A opção "câmera lenta" desligada deixa a
// volta da câmera e tira a lentidão.
#pragma once

namespace PDS
{
namespace Regras
{

enum class ECameraLenta { UltimoDaArena, Chefe };

struct FDadosDaCameraLenta
{
    float Duracao = 0;          // s de relógio
    float Ritmo = 1;            // o mundo no meio dela (0,25 = quatro vezes mais devagar)
    float Entrada = 0;          // s até chegar ao ritmo e ao lugar da câmera
    float Saida = 0;            // s para voltar, no fim
    float Volta = 0;            // graus que a câmera gira em torno do alvo
    float Aproximar = 1;        // a distância da câmera do grupo vezes isto
    float Inclinacao = 0;       // graus (negativo olha de cima)
    bool MoveCamera = false;
};

struct FCameraLenta
{
    bool Ativa = false;
    ECameraLenta Tipo = ECameraLenta::UltimoDaArena;
    float Tempo = 0;
};

FDadosDaCameraLenta DadosDaCameraLenta(ECameraLenta Tipo);

// Começa. A do chefe passa por cima de uma do último da arena; a do último não interrompe a do chefe. Devolve se
// começou.
bool ComecarCameraLenta(FCameraLenta& Lenta, ECameraLenta Tipo);
// Anda o relógio. Devolve verdadeiro no quadro em que acabou.
bool AvancarCameraLenta(FCameraLenta& Lenta, float DtReal);

// 0 a 1: quanto ela vale agora (sobe na Entrada, fica, desce na Saida; suave nas pontas). Inativa: 0.
float PesoDaCameraLenta(const FCameraLenta& Lenta);
// A dilatação do tempo do mundo agora (1 fora dela).
float DilatacaoDaCameraLenta(const FCameraLenta& Lenta);
// Os graus que a câmera já girou em torno do alvo (da volta inteira, suave do começo ao fim).
float GiroDaCameraLenta(const FCameraLenta& Lenta);

} // namespace Regras
} // namespace PDS
