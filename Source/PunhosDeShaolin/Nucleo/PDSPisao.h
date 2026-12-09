// PUNHOS DE SHAOLIN — o pisão: o golpe no inimigo caído. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Bíblia, seção 48: caído no chão ninguém apanha, menos do pisão. De pé, parado e com um inimigo caído à frente
// (até AlcanceDoPisao cm, MeioConeDoPisao graus e LarguraDoPisao cm para cada lado), o chute vira o pisão ("<lutador>.pisao" em
// Data/Golpes.csv): só pega quem está caído (não quem já levanta), tira o dano dele sem levantar nem empurrar e,
// se mata, o corpo fica no chão. Cada queda aguenta no máximo MaximoDePisoesPorQueda pisões (de todos os monges
// juntos): o caído não vira saco de pancada, e quem quer mais tem de lançar de novo.
#pragma once

#include "PDSEsquiva.h"
#include "PDSRegras.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

constexpr float AlcanceDoPisao = 170.f;         // cm, do centro do monge ao do caído
constexpr float MeioConeDoPisao = 35.f;         // graus
constexpr float LarguraDoPisao = 90.f;          // cm para o lado, no máximo: a caixa do acerto não pega mais longe
constexpr int MaximoDePisoesPorQueda = 2;
const char* const IdDoPisao = "pisao";

// O chute de quem está de pé e parado vira pisão se há um caído à frente que ainda aguenta pisão.
// Caidos: os caídos que ainda aguentam pisão, relativos ao monge; Frente: para onde o monge olha.
bool ChuteViraPisao(bool NoAr, bool Correndo, const std::vector<FPlano>& Caidos, FPlano Frente);
std::string GolpeDoChuteOuPisao(bool NoAr, bool Correndo, const std::vector<FPlano>& Caidos, FPlano Frente);

bool AguentaPisao(int PisoesNestaQueda);

// O acerto do pisão no caído: o dano do golpe; não levanta, não empurra, não lança. Morre ou "aguenta" no chão.
FAcertoResultado ResolverPisao(const FAcertoEntrada& Golpe, const FAlvo& Alvo);

} // namespace Regras
} // namespace PDS
