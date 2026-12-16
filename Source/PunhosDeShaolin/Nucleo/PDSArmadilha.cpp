// PUNHOS DE SHAOLIN — as armadilhas do cenário. Ver PDSArmadilha.h.
#include "PDSArmadilha.h"
#include "PDSIds.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <sstream>

namespace PDS
{
namespace Regras
{

namespace
{
bool LerNaturezaDaArmadilha(const std::string& Texto, ENatureza& Saida)
{
    if (Texto == "pancada" || Texto.empty()) Saida = ENatureza::Pancada;
    else if (Texto == "corte") Saida = ENatureza::Corte;
    else if (Texto == "fogo") Saida = ENatureza::Fogo;
    else return false;
    return true;
}
} // namespace

FAcertoEntrada GolpeDoCenario(float Dano, ENatureza Natureza)
{
    FAcertoEntrada E;
    E.Dano = Dano;
    E.Recuo = 300.f;
    E.Derruba = true;
    E.IgnoraDefesa = true;
    E.LadoDaOrigem = ELado::Inimigo;    // conta como golpe de inimigo: no monge, a dificuldade escala o dano
    E.Natureza = Natureza;
    return E;
}

std::vector<FArmadilha> LerArmadilhas(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FArmadilha> Todas;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FArmadilha A;
        bool Ok = true;
        std::string Problema;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            float Numero = 0;
            if (Coluna == "Name") A.Id = V;
            else if (Coluna == "Nome") A.Nome = V;
            else if (Coluna == "Natureza") { if (!LerNaturezaDaArmadilha(V, A.Natureza)) { Ok = false; Problema = "natureza desconhecida: " + V; } }
            else if (Coluna == "DanoNoVoo") Ok = LerNumeroDoCsv(V, A.DanoNoVoo) && Ok;
            else if (Coluna == "MataNoVoo") Ok = LerBooleanoDoCsv(V, A.MataNoVoo) && Ok;
            else if (Coluna == "DanoAndando") Ok = LerNumeroDoCsv(V, A.DanoAndando) && Ok;
            else if (Coluna == "PrendeAndando") Ok = LerNumeroDoCsv(V, A.PrendeAndando) && Ok;
            else if (Coluna == "Recarga") Ok = LerNumeroDoCsv(V, A.Recarga) && Ok;
            else if (Coluna == "RaioDoTonto") Ok = LerNumeroDoCsv(V, A.RaioDoTonto) && Ok;
            else if (Coluna == "TontoPor") Ok = LerNumeroDoCsv(V, A.TontoPor) && Ok;
            else if (Coluna == "Ciclo") Ok = LerNumeroDoCsv(V, A.Ciclo) && Ok;
            else if (Coluna == "Aviso") Ok = LerNumeroDoCsv(V, A.Aviso) && Ok;
            else if (Coluna == "DanoDoRaio") Ok = LerNumeroDoCsv(V, A.DanoDoRaio) && Ok;
            else if (Coluna == "PontosDeEstilo") { Ok = LerNumeroDoCsv(V, Numero) && Ok; A.PontosDeEstilo = static_cast<int>(Numero); }
            else if (Coluna == "ChiDeEstilo") { Ok = LerNumeroDoCsv(V, Numero) && Ok; A.ChiDeEstilo = static_cast<int>(Numero); }
            else if (Coluna == "AfetaMonges") Ok = LerBooleanoDoCsv(V, A.AfetaMonges) && Ok;
            else if (Coluna == "PrendeNoVoo") Ok = LerNumeroDoCsv(V, A.PrendeNoVoo) && Ok;
            else if (Coluna == "Desce") Ok = LerNumeroDoCsv(V, A.Desce) && Ok;
            else if (Coluna == "Quebra") Ok = LerBooleanoDoCsv(V, A.Quebra) && Ok;
            else if (Coluna == "Rola") Ok = LerNumeroDoCsv(V, A.Rola) && Ok;
            else if (Coluna == "Fases")
            {
                std::istringstream Partes(V);
                std::string Parte;
                while (Partes >> Parte)
                {
                    char* Fim = nullptr;
                    const long Fase = std::strtol(Parte.c_str(), &Fim, 10);
                    if (!Fim || *Fim != '\0' || Fase < 0 || Fase > 99) { Ok = false; Problema = "fase ilegível: " + Parte; break; }
                    A.Fases.push_back(static_cast<int>(Fase));
                }
            }
        }
        if (Ok && A.Id.empty()) { Ok = false; Problema = "sem id"; }
        if (Ok && A.Recarga <= 0.f) { Ok = false; Problema = "recarga tem de ser positiva"; }
        if (Ok && A.Ciclo > 0.f && (A.Aviso <= 0.f || A.Aviso >= A.Ciclo || A.DanoDoRaio <= 0.f)) { Ok = false; Problema = "raio precisa de aviso menor que o ciclo e dano"; }
        if (Ok && (A.RaioDoTonto > 0.f) != (A.TontoPor > 0.f)) { Ok = false; Problema = "sino precisa de raio e tempo de tonto"; }
        if (Ok && A.Rola < 0.f) { Ok = false; Problema = "rola não pode ser negativo"; }
        if (Ok && A.Rola > 0.f && (A.Ciclo <= 0.f || A.Rola > A.Ciclo - A.Aviso)) { Ok = false; Problema = "tronco precisa de ciclo e chegar antes do próximo aviso"; }
        if (Ok && A.Quebra && A.DanoNoVoo <= 0.f) { Ok = false; Problema = "o que quebra precisa de dano no voo"; }
        if (Ok && (A.PrendeNoVoo < 0.f || A.Desce < 0.f)) { Ok = false; Problema = "prende e desce não podem ser negativos"; }
        if (Ok && A.MataNoVoo && A.DanoNoVoo <= 0.f) { Ok = false; Problema = "quem mata no voo precisa de dano (para chefe e monge)"; }
        if (!Ok)
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + (Problema.empty() ? std::string("número ilegível") : Problema));
            continue;
        }
        Todas.push_back(A);
    }
    return Todas;
}

bool ArmadilhaNaFase(const FArmadilha& Armadilha, int Fase)
{
    return std::find(Armadilha.Fases.begin(), Armadilha.Fases.end(), Fase) != Armadilha.Fases.end();
}

const FArmadilha* AcharArmadilha(const std::vector<FArmadilha>& Todas, const std::string& Id)
{
    for (const FArmadilha& A : Todas)
    {
        if (MesmoId(A.Id, Id)) return &A;
    }
    return nullptr;
}

FEfeitoDaArmadilha TocarArmadilha(const FArmadilha& Armadilha, const FContato& Contato)
{
    FEfeitoDaArmadilha Efeito;
    if (Contato.Lado == ELado::Jogador && !Armadilha.AfetaMonges)
    {
        return Efeito;
    }
    // Caído só conta na escadaria (rola até o pé); nas outras, caído no chão ninguém apanha (bíblia, seção 48).
    const bool Rolando = Armadilha.Desce > 0.f && Contato.Como == EComoChegou::Caido;
    if (Armadilha.Desce > 0.f && (Contato.Como != EComoChegou::Andando) && Contato.Degraus >= MaximoDeDegrausPorQueda)
    {
        return Efeito;
    }
    const bool NoVoo = Contato.Como == EComoChegou::Arremessado || Contato.Como == EComoChegou::Lancado || Rolando;
    // A mesma armadilha não pega o mesmo lutador de novo logo em seguida (nem quem quicou nela). O voo tem a recarga
    // dele: quem queimava parado nos espetos e é lançado neles leva o golpe do voo na hora.
    if ((NoVoo ? Contato.DesdeOUltimoVoo : Contato.DesdeOUltimo) < Armadilha.Recarga)
    {
        return Efeito;
    }
    if (NoVoo && (Armadilha.DanoNoVoo > 0.f || Armadilha.PrendeNoVoo > 0.f || Armadilha.Desce > 0.f))
    {
        Efeito.Nada = false;
        Efeito.DoVoo = true;
        Efeito.Acerto = GolpeDoCenario(Armadilha.DanoNoVoo, Armadilha.Natureza);
        Efeito.Mata = Armadilha.MataNoVoo && Contato.Lado == ELado::Inimigo && !Contato.Chefe;
        Efeito.Badalou = Armadilha.RaioDoTonto > 0.f;
        // O chefe se solta na metade do tempo.
        Efeito.Preso = Contato.Chefe ? Armadilha.PrendeNoVoo * 0.5f : Armadilha.PrendeNoVoo;
        Efeito.Enroscou = Efeito.Preso > 0.f;
        Efeito.Desce = Armadilha.Desce;
        Efeito.Quebrou = Armadilha.Quebra;
        // Enroscado nas correntes não cai (a ponte para o voo e zera o lançamento).
        if (Efeito.Enroscou)
        {
            Efeito.Acerto.Derruba = false;
        }
        // Na escadaria, só o primeiro degrau tem quem jogou (a ponte esquece o lançador depois do golpe do cenário).
        Efeito.DaEstilo = Contato.Lado == ELado::Inimigo;
        return Efeito;
    }
    // O que é de andar só pega quem está de pé e solto: nem quem voa por cima (as raízes não seguram no ar), nem quem
    // está no chão ou levantando, nem quem está no agarrão (o fogo não desfaz o agarrão na beira do braseiro).
    if (Contato.Como != EComoChegou::Andando || Contato.Levantando || Contato.NoAgarrao)
    {
        return Efeito;
    }
    if (Armadilha.DanoAndando > 0.f)
    {
        Efeito.Nada = false;
        Efeito.Acerto = GolpeDoCenario(Armadilha.DanoAndando, Armadilha.Natureza);
        Efeito.Acerto.Derruba = false;
        Efeito.Acerto.Recuo = 150.f;
    }
    if (Armadilha.PrendeAndando > 0.f)
    {
        Efeito.Nada = false;
        Efeito.Preso = Armadilha.PrendeAndando;
    }
    return Efeito;
}

int EstiloDaArmadilha(FCombo& Combo, const FArmadilha& Armadilha)
{
    const float Multiplicador = 1.f + static_cast<float>(Combo.Contagem / 5) * 0.5f;
    const int Ganho = static_cast<int>(std::lround(static_cast<float>(Armadilha.PontosDeEstilo) * Multiplicador));
    Combo.Pontos += Ganho;
    Combo.Chi = std::min(ChiMaximo, Combo.Chi + Armadilha.ChiDeEstilo);
    return Ganho;
}

bool EmpurraoAindaConta(float DesdeOEmpurrao)
{
    return DesdeOEmpurrao >= 0.f && DesdeOEmpurrao <= JanelaDoEmpurrao;
}

FRelogioDoRaio ComecarRaio(const FArmadilha& Armadilha, float Desfase)
{
    FRelogioDoRaio R;
    const float D = Desfase < 0.f ? 0.f : (Desfase > 1.f ? 1.f : Desfase);
    R.Tempo = std::min(Armadilha.Ciclo * D, std::max(0.f, Armadilha.Ciclo - Armadilha.Aviso));
    R.MarcaAcesa = false;
    return R;
}

EEventoDoRaio AvancarRaio(const FArmadilha& Armadilha, FRelogioDoRaio& Relogio, float Dt)
{
    if (Armadilha.Ciclo <= 0.f)
    {
        return EEventoDoRaio::Nada;
    }
    Relogio.Tempo += Dt;
    if (Relogio.Tempo >= Armadilha.Ciclo)
    {
        Relogio.Tempo -= Armadilha.Ciclo;
        Relogio.MarcaAcesa = false;
        return EEventoDoRaio::Cair;
    }
    if (!Relogio.MarcaAcesa && Relogio.Tempo >= Armadilha.Ciclo - Armadilha.Aviso)
    {
        Relogio.MarcaAcesa = true;
        return EEventoDoRaio::AcenderMarca;
    }
    return EEventoDoRaio::Nada;
}

FAcertoEntrada AcertoDoRaio(const FArmadilha& Armadilha)
{
    FAcertoEntrada E = GolpeDoCenario(Armadilha.DanoDoRaio, Armadilha.Natureza);
    E.Lanca = 600.f;
    return E;
}

float FracaoDoTronco(const FArmadilha& Armadilha, float DesdeQueSoltou)
{
    if (Armadilha.Rola <= 0.f)
    {
        return 1.f;
    }
    return std::max(0.f, DesdeQueSoltou) / Armadilha.Rola;
}

bool TroncoRolando(const FArmadilha& Armadilha, float DesdeQueSoltou)
{
    return Armadilha.Rola > 0.f && DesdeQueSoltou >= 0.f && DesdeQueSoltou < Armadilha.Rola;
}

} // namespace Regras
} // namespace PDS
