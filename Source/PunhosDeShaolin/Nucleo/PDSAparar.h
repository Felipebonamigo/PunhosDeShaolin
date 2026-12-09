// PUNHOS DE SHAOLIN — aparar: a defesa no tempo certo. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Bíblia, seção 4 e 47: defender segura 80% do golpe; defender NO INSTANTE em que ele chega (até JanelaDoAparar s
// depois de apertar a defesa) é APARAR: não tira nada, enche chi, desequilibra quem bateu e abre a mesma janela de
// contra-ataque da esquiva perfeita (Nucleo/PDSEsquiva.h). Apertar sem parar não apara: a janela só reabre
// IntervaloDoAparar s depois de aberta. Só pela frente; o que fura a defesa (armadilha, a queda do arremesso, o
// Conjunto) não se apara. O projétil aparado some sem contar como acerto: quem atirou está longe. A Fúria não
// impede o chi do aparo, como o da esquiva perfeita.
#pragma once

#include "PDSEsquiva.h"
#include "PDSRegras.h"

namespace PDS
{
namespace Regras
{

constexpr float JanelaDoAparar = 0.15f;         // s depois de apertar a defesa
constexpr float IntervaloDoAparar = 0.6f;       // s entre uma janela e a próxima
constexpr int ChiDoAparar = 12;
constexpr float DesequilibrioDoAparar = 0.9f;   // s que quem bateu fica parado, cambaleando
constexpr float DesequilibrioNoChefe = 0.35f;

struct FAparar
{
    float DesdeAJanela = 99.f;  // s desde que a última janela abriu
};

// O monge acabou de começar a defender. Abre a janela, se já pode (devolve se abriu).
bool ApertouDefesa(FAparar& A);
void AvancarAparar(FAparar& A, float Dt);
// Folga: s a mais na janela (modo Aprendiz, Nucleo/PDSAcessibilidade.h).
bool NaJanelaDoAparar(const FAparar& A, float Folga = 0.f);

// Um golpe chegou em quem está defendendo. Se apara: enche o chi, abre o contra-ataque e devolve true (o golpe não
// tira nada). A janela segue aberta: dois golpes juntos no mesmo instante são aparados os dois.
bool ApararGolpe(const FAparar& A, FEsquiva& E, FCombo& Combo, const FAcertoEntrada& Golpe, bool Defendendo,
                 bool VemDeFrente, float Folga = 0.f);

// Quanto tempo quem bateu fica desequilibrado.
float DesequilibrioDeQuemBateu(bool Chefe);

} // namespace Regras
} // namespace PDS
