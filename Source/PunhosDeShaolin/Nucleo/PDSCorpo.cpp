// PUNHOS DE SHAOLIN — a camada do corpo. Ver PDSCorpo.h.
#include "PDSCorpo.h"

#include <algorithm>
#include <cmath>

namespace PDS
{
namespace Regras
{

namespace
{

constexpr float Pi = 3.14159265f;

float Tamanho(FPlano P)
{
    return std::sqrt(P.X * P.X + P.Y * P.Y);
}

bool Comeca(const std::string& Texto, const char* Prefixo)
{
    return Texto.rfind(Prefixo, 0) == 0;
}

} // namespace

FAjusteDoGolpe AjustarGolpe(const FGolpe& Golpe, const std::vector<FPlano>& Alvos, FPlano Frente)
{
    FAjusteDoGolpe Ajuste;
    if (Golpe.DosDoisLados || Tamanho(Frente) <= 1e-4f)
    {
        return Ajuste;
    }
    const bool SoGira = Golpe.Tipo == ETipoGolpe::Projetil || Golpe.Avanco > 0.f;
    float Busca = 0.f;
    if (Golpe.Tipo == ETipoGolpe::Projetil)
    {
        Busca = AlcanceDaMira;
    }
    else if (Golpe.Avanco > 0.f)
    {
        // A investida já anda: o alcance dela é o golpe mais o caminho na fase ativa.
        Busca = Golpe.Alcance + Golpe.Avanco * Golpe.Ativo + AjusteMaximo;
    }
    else if (Golpe.Alcance > 0.f)
    {
        Busca = Golpe.Alcance + AjusteMaximo;
    }
    if (Busca <= 0.f)
    {
        return Ajuste;
    }
    const int Escolhido = EscolherAlvoNaDirecao(Alvos, Frente, Busca, MeioConeDoAjuste);
    if (Escolhido < 0)
    {
        return Ajuste;
    }
    const FPlano Alvo = Alvos[static_cast<size_t>(Escolhido)];
    const float Distancia = Tamanho(Alvo);
    const FPlano Rumo = Distancia > 1e-4f ? FPlano{ Alvo.X / Distancia, Alvo.Y / Distancia }
                                          : FPlano{ Frente.X / Tamanho(Frente), Frente.Y / Tamanho(Frente) };
    Ajuste.TemAlvo = true;
    Ajuste.Alvo = Escolhido;
    Ajuste.Rumo = std::atan2(Rumo.Y, Rumo.X) * 180.f / Pi;
    if (!SoGira)
    {
        const float Ideal = std::max(DistanciaMinima, Golpe.Alcance * FracaoDoAlcance);
        Ajuste.Anda = std::min(std::max(0.f, Distancia - Ideal), AjusteMaximo);
        Ajuste.Destino = FPlano{ Rumo.X * Ajuste.Anda, Rumo.Y * Ajuste.Anda };
    }
    return Ajuste;
}

EParteDoCorpo ParteDoGolpe(const FGolpe& Golpe)
{
    if (Golpe.Parte == "cabeca") return EParteDoCorpo::Cabeca;
    if (Golpe.Parte == "peito") return EParteDoCorpo::Peito;
    if (Golpe.Parte == "barriga") return EParteDoCorpo::Barriga;
    if (Golpe.Parte == "pernas") return EParteDoCorpo::Pernas;
    const std::string& Id = Golpe.Id;
    if (Id == "soco3" || Id == "colunaDeBrasa" || Id == "pancada") return EParteDoCorpo::Cabeca;
    if (Id == "rasteira" || Id == "pisao" || Id == "pisada" || Id == "rachaMontanha") return EParteDoCorpo::Pernas;
    if (Comeca(Id, "chute") && Id != "chuteAereo") return EParteDoCorpo::Barriga;
    if (Id == "joelhada" || Id == "investida" || Id == "garraFlamejante") return EParteDoCorpo::Barriga;
    return EParteDoCorpo::Peito;
}

bool ParteValida(const std::string& Texto)
{
    return Texto.empty() || Texto == "cabeca" || Texto == "peito" || Texto == "barriga" || Texto == "pernas";
}

FReacaoDoCorpo ReagirNoCorpo(const FPancada& Pancada)
{
    FReacaoDoCorpo R;
    R.Parte = Pancada.Parte;
    // De que lado veio: a direita de quem olha para Frente é (-Frente.Y, Frente.X) nos eixos da Unreal.
    const FPlano Direita{ -Pancada.Frente.Y, Pancada.Frente.X };
    R.PelaDireita = Pancada.DeOnde.X * Direita.X + Pancada.DeOnde.Y * Direita.Y > 0.f;
    R.PelasCostas = Pancada.DeOnde.X * Pancada.Frente.X + Pancada.DeOnde.Y * Pancada.Frente.Y < 0.f;
    const float Distancia = Tamanho(Pancada.DeOnde);
    // Para longe de quem bateu; sem direção (no mesmo lugar), para trás de quem apanhou.
    const FPlano Longe = Distancia > 1e-4f ? FPlano{ -Pancada.DeOnde.X / Distancia, -Pancada.DeOnde.Y / Distancia }
                                           : FPlano{ -Pancada.Frente.X, -Pancada.Frente.Y };
    const float Dano = std::max(0.f, Pancada.Dano);
    switch (Pancada.Reacao)
    {
    case EReacao::Lancado:
    case EReacao::Malabarismo:
    case EReacao::Derrubado:
        return R;
    case EReacao::Morto:
    {
        R.BonecoDePano = true;
        if (Pancada.NoVao)
        {
            R.CaiReto = true;
            return R;
        }
        // Pisado no chão: o corpo já está deitado e fica onde está (o combate também não o lança).
        if (Pancada.NoChao)
        {
            return R;
        }
        const float Forca = std::min(std::max(Dano * ImpulsoDaMortePorDano, ImpulsoDaMorteMinimo), ImpulsoDaMorteMaximo);
        R.Impulso = FPlano{ Longe.X * Forca, Longe.Y * Forca };
        R.Subida = Forca * SubidaDaMorte;
        return R;
    }
    case EReacao::Bloqueou:
        // Defendeu: os braços seguram o golpe, o peito balança pouco.
        R.Fisica = true;
        R.Parte = EParteDoCorpo::Peito;
        R.Peso = PesoDoBloqueio;
        R.Duracao = DuracaoMinima;
        break;
    case EReacao::Aguentou:
        R.Fisica = true;
        R.Peso = PesoDaArmadura;
        R.Duracao = DuracaoMinima;
        break;
    case EReacao::Atingido:
    {
        R.Fisica = true;
        const float Forca = std::min(Dano / DanoDoPesoMaximo, 1.f);
        R.Peso = PesoMinimo + (PesoMaximo - PesoMinimo) * Forca;
        R.Duracao = DuracaoMinima + (DuracaoMaxima - DuracaoMinima) * Forca;
        break;
    }
    }
    const float Impulso = std::min(Dano * ImpulsoDoCorpoPorDano, ImpulsoDoCorpoMaximo);
    R.Impulso = FPlano{ Longe.X * Impulso, Longe.Y * Impulso };
    return R;
}

std::vector<EDestinoDoMorto> DestinoDosMortos(const std::vector<FMortoNoChao>& Mortos, int Maximo)
{
    std::vector<EDestinoDoMorto> Destinos(Mortos.size(), EDestinoDoMorto::Fica);
    int Ficam = 0;
    for (size_t i = 0; i < Mortos.size(); ++i)
    {
        if (Mortos[i].ForaDaTela >= ForaDaTelaParaSumir)
        {
            Destinos[i] = EDestinoDoMorto::Some;
        }
        else if (!Mortos[i].Desfazendo)
        {
            ++Ficam;
        }
    }
    // Passou do limite na tela: os mais velhos se desfazem.
    int Sobram = Ficam - std::max(Maximo, 0);
    for (size_t i = 0; i < Mortos.size() && Sobram > 0; ++i)
    {
        if (Destinos[i] == EDestinoDoMorto::Fica && !Mortos[i].Desfazendo)
        {
            Destinos[i] = EDestinoDoMorto::Desfaz;
            --Sobram;
        }
    }
    return Destinos;
}

} // namespace Regras
} // namespace PDS
