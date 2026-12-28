// PUNHOS DE SHAOLIN — regras de combate puras. Ver PDSRegras.h.
#include "PDSRegras.h"
#include "PDSIds.h"
#include "PDSCorpo.h"
#include "PDSQuique.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace PDS
{
namespace Regras
{

// ── Golpe ────────────────────────────────────────────────────────────────────────────────
EFaseDoGolpe FaseNoTempo(const FGolpe& Golpe, float Tempo)
{
    if (Tempo >= Golpe.Total) return EFaseDoGolpe::Terminado;
    if (Tempo < Golpe.Inicio) return EFaseDoGolpe::Preparo;
    if (Tempo <= Golpe.Inicio + Golpe.Ativo) return EFaseDoGolpe::Ativo;
    return EFaseDoGolpe::Recuperacao;
}

bool PodeEmendar(const FGolpe& Golpe, float Tempo, bool Acertou)
{
    return !Golpe.Proximo.empty() && Acertou && FaseNoTempo(Golpe, Tempo) == EFaseDoGolpe::Recuperacao;
}

bool GuardaOSoco(const FGolpe& Golpe, float Tempo)
{
    const EFaseDoGolpe Fase = FaseNoTempo(Golpe, Tempo);
    if (Golpe.Proximo.empty() || (Fase != EFaseDoGolpe::Preparo && Fase != EFaseDoGolpe::Ativo)) return false;
    return Golpe.Inicio + Golpe.Ativo - Tempo <= TempoDoSocoGuardado;
}

float RitmoDaMontagem(const FGolpe& Golpe, float Duracao, float InstanteDoAcerto, bool AntesDoAcerto)
{
    if (Duracao <= 0.f || Golpe.Total <= 0.f) return 1.f;
    const bool TemInstante = InstanteDoAcerto > 0.f && InstanteDoAcerto < 1.f;
    if (!TemInstante || Golpe.Inicio <= 0.f || Golpe.Total <= Golpe.Inicio) return Duracao / Golpe.Total;
    return AntesDoAcerto ? Duracao * InstanteDoAcerto / Golpe.Inicio
                         : Duracao * (1.f - InstanteDoAcerto) / (Golpe.Total - Golpe.Inicio);
}

bool PodeCancelarEmEspecial(const FGolpe& Atual, float Tempo, bool Acertou, int ChiDisponivel, const FGolpe& Especial)
{
    if (Atual.Tipo != ETipoGolpe::Normal) return false;
    if (!Acertou || FaseNoTempo(Atual, Tempo) != EFaseDoGolpe::Recuperacao) return false;
    return ChiDisponivel >= Especial.Chi;
}

// ── Acerto ───────────────────────────────────────────────────────────────────────────────
FAcertoResultado ResolverAcerto(const FAcertoEntrada& Golpe, const FAlvo& Alvo, const FDificuldade& Dificuldade)
{
    FAcertoResultado R;
    const bool InimigoNoJogador = Golpe.LadoDaOrigem == ELado::Inimigo && Alvo.Lado == ELado::Jogador;
    float Dano = std::max(0.f, std::round(Golpe.Dano * (InimigoNoJogador ? Dificuldade.Dano : 1.f)));

    if (Alvo.Defendendo && Alvo.GolpeVemDeFrente && !Golpe.IgnoraDefesa)
    {
        Dano = std::max(1.f, std::round(Dano * 0.2f));
        R.DanoAplicado = Dano;
        R.VidaRestante = std::max(0.f, Alvo.Vida - Dano);
        R.Reacao = R.VidaRestante <= 0.f ? EReacao::Morto : EReacao::Bloqueou;
        R.VelocidadeHorizontal = RecuoBloqueio;
        return R;
    }

    R.DanoAplicado = Dano;
    R.VidaRestante = std::max(0.f, Alvo.Vida - Dano);
    R.Forte = Golpe.Lanca > 0.f || Golpe.Derruba || Dano >= 12.f;

    if (R.VidaRestante <= 0.f)
    {
        R.Reacao = EReacao::Morto;
        return R;
    }
    if (Golpe.SoQueima)
    {
        R.Reacao = EReacao::Aguentou;
        return R;
    }
    if (Alvo.Inabalavel && !Alvo.NoAr)
    {
        R.Reacao = EReacao::Aguentou;
        R.VelocidadeHorizontal = RecuoArmadura;
    }
    else if (Golpe.Lanca > 0.f)
    {
        R.Reacao = EReacao::Lancado;
        R.VelocidadeVertical = Golpe.Lanca;
        R.VelocidadeHorizontal = Golpe.Recuo > 0.f ? Golpe.Recuo : RecuoPadrao;
    }
    else if (Alvo.NoAr && Golpe.Crava)
    {
        // Cravado: o malabarismo para baixo; a ponte faz quicar ao tocar o chão (Nucleo/PDSQuique.h).
        R.Reacao = EReacao::Malabarismo;
        R.VelocidadeVertical = -VelocidadeCravada;
        R.VelocidadeHorizontal = 200.f;
        R.Cravado = true;
        R.Forte = true;
    }
    else if (Alvo.NoAr)
    {
        R.Reacao = EReacao::Malabarismo;
        R.VelocidadeVertical = VelocidadeMalabarismoMin;
        R.VelocidadeHorizontal = (Golpe.Recuo > 0.f ? Golpe.Recuo : RecuoPadrao) * 0.7f;
    }
    else if (Golpe.Derruba)
    {
        R.Reacao = EReacao::Derrubado;
        R.VelocidadeVertical = VelocidadeDerrubada;
        R.VelocidadeHorizontal = Golpe.Recuo > 0.f ? Golpe.Recuo : RecuoDerrubadaPadrao;
    }
    else if ((Alvo.Armadura && Alvo.Atacando) || Alvo.Firme)
    {
        R.Reacao = EReacao::Aguentou;
        R.VelocidadeHorizontal = RecuoArmadura;
    }
    else
    {
        R.Reacao = EReacao::Atingido;
        R.VelocidadeHorizontal = Golpe.Recuo > 0.f ? Golpe.Recuo : RecuoPadrao;
    }
    return R;
}

// ── Combo, pontos e chi ──────────────────────────────────────────────────────────────────
int RegistrarAcerto(FCombo& Combo, float DanoAplicado, bool EncheChi)
{
    Combo.Contagem++;
    Combo.Tempo = JanelaDoCombo;
    const float Multiplicador = 1.f + static_cast<float>(Combo.Contagem / 5) * 0.5f;
    const int Ganho = static_cast<int>(std::lround(DanoAplicado * 10.f * Multiplicador));
    Combo.Pontos += Ganho;
    if (EncheChi) Combo.Chi = std::min(ChiMaximo, Combo.Chi + ChiPorAcerto);
    return Ganho;
}

void AvancarCombo(FCombo& Combo, float Dt)
{
    if (Combo.Contagem == 0) return;
    Combo.Tempo -= Dt;
    if (Combo.Tempo <= 0.f)
    {
        Combo.Contagem = 0;
        Combo.Tempo = 0.f;
    }
}

bool GastarChi(FCombo& Combo, int Custo)
{
    if (Combo.Chi < Custo) return false;
    Combo.Chi -= Custo;
    return true;
}

// ── Finalização ──────────────────────────────────────────────────────────────────────────
bool FicaTontoAoLevantar(float Vida, float VidaMax, bool Chefe)
{
    const float Limite = Chefe ? 0.10f : 0.22f;
    return Vida > 0.f && Vida <= VidaMax * Limite;
}

int Finalizou(FCombo& Combo, int PontosDoInimigo)
{
    const int Pontos = PontosBaseDaFinalizacao + 2 * PontosDoInimigo;
    Combo.Pontos += Pontos;
    Combo.Chi = ChiMaximo;
    return Pontos;
}

// ── Agarrão ──────────────────────────────────────────────────────────────────────────────
EAgarrar DecidirAgarrar(const FAlvoDoAgarrao& Alvo)
{
    if (!Alvo.Existe || !Alvo.NoChao) return EAgarrar::Soco;
    if (Alvo.Tonto) return EAgarrar::Finalizar;
    // Chefe não se agarra; quem tem armadura, só tonto (e tonto já é finalização).
    if (Alvo.Chefe || Alvo.Armadura || !Alvo.EmPe) return EAgarrar::Soco;
    return EAgarrar::Agarrar;
}

bool AMaoAcha(float Agora, float Antes, EAgarrar Decisao)
{
    return Agora >= FrenteDoAgarrao || (Decisao == EAgarrar::Finalizar && Antes >= FrenteDoAgarrao);
}

bool AvancarAgarrao(FAgarrao& Agarrao, float Dt)
{
    Agarrao.Tempo += Dt;
    return Agarrao.Tempo <= SoltaSozinhoEm;
}

EJoelhada PedirJoelhada(FAgarrao& Agarrao)
{
    if (Agarrao.Joelhadas >= MaximoDeJoelhadas) return EJoelhada::Arremesso;
    ++Agarrao.Joelhadas;
    Agarrao.Tempo = std::max(0.f, Agarrao.Tempo - TempoDevolvidoPelaJoelhada);
    return EJoelhada::Joelhada;
}

FAcertoEntrada AcertoDaJoelhada(const FGolpe& Joelhada)
{
    FAcertoEntrada E;
    E.Dano = Joelhada.Dano;
    E.LadoDaOrigem = ELado::Jogador;
    E.Natureza = NaturezaDoGolpe(Joelhada);
    E.ComOPe = true;
    return E;
}

ENatureza NaturezaDoGolpe(const FGolpe& Golpe)
{
    if (Golpe.Projetil == "fogo" || Golpe.Projetil == "caveira" || Golpe.Som == "fogo") return ENatureza::Fogo;
    if (Golpe.Projetil == "flecha" || Golpe.Projetil == "shuriken" || Golpe.Som == "lamina" || Golpe.Som == "flecha")
        return ENatureza::Corte;
    return ENatureza::Pancada;
}

FAcertoEntrada AcertoDoGolpe(const FGolpe& Golpe)
{
    FAcertoEntrada E;
    E.Dano = Golpe.Dano;
    E.Recuo = Golpe.Recuo;
    E.Lanca = Golpe.Lanca;
    E.Derruba = Golpe.Derruba;
    E.Natureza = NaturezaDoGolpe(Golpe);
    E.ComOPe = Golpe.Id.rfind("chute", 0) == 0 || Golpe.Id == "investida" || Golpe.Id == "joelhada" || Golpe.Id == "pisao";
    E.Especial = Golpe.Chi > 0 || Golpe.Id == "especial";
    return E;
}

FAcertoEntrada AcertoDoAtropelo()
{
    FAcertoEntrada E;
    E.Dano = 10.f;
    E.Recuo = 750.f;
    E.Derruba = true;
    E.LadoDaOrigem = ELado::Jogador;
    return E;
}

FAcertoEntrada AcertoDaQuedaDoArremesso()
{
    FAcertoEntrada E;
    E.Dano = 12.f;
    E.IgnoraDefesa = true;
    E.LadoDaOrigem = ELado::Jogador;
    return E;
}

// ── Fichas de ataque ─────────────────────────────────────────────────────────────────────
bool FFichasDeAtaque::Pedir(int IdInimigo)
{
    if (Tem(IdInimigo)) return true;
    if (static_cast<int>(Donos.size()) >= Maximo) return false;
    Donos.push_back(IdInimigo);
    return true;
}

void FFichasDeAtaque::Devolver(int IdInimigo)
{
    Donos.erase(std::remove(Donos.begin(), Donos.end(), IdInimigo), Donos.end());
}

bool FFichasDeAtaque::Tem(int IdInimigo) const
{
    return std::find(Donos.begin(), Donos.end(), IdInimigo) != Donos.end();
}

// ── Projétil ─────────────────────────────────────────────────────────────────────────────
float SubidaDoTiro(float AlturaDaSaida, float AlturaDoAlvo, float Distancia)
{
    const float Subida = (AlturaDoAlvo - AlturaDaSaida) / std::max(1.f, Distancia);
    return std::max(-SubidaDoTiroNoMaximo, std::min(SubidaDoTiroNoMaximo, Subida));
}

FProjetil CriarProjetil(const FGolpe& Golpe, ELado Lado)
{
    FProjetil P;
    P.Dano = Golpe.Dano;
    P.Recuo = Golpe.Recuo;
    P.Derruba = Golpe.Derruba;
    P.Velocidade = Golpe.Velocidade;
    P.Vida = VidaDoProjetil;
    // O que volta vira no alcance da tabela; os outros (e ele, sem alcance escrito) voam o prazo inteiro.
    P.AlcanceMaximo = Golpe.Volta && Golpe.Alcance > 0.f ? 2.f * Golpe.Alcance : Golpe.Velocidade * VidaDoProjetil;
    P.Congela = CongelamentoDoProjetil;
    P.Lado = Lado;
    P.Natureza = NaturezaDoGolpe(Golpe);
    P.Especial = Golpe.Chi > 0;
    P.Atravessa = Golpe.Atravessa || Golpe.Volta;
    P.Volta = Golpe.Volta;
    return P;
}

bool AvancarProjetil(FProjetil& Projetil, float Dt)
{
    if (Projetil.Voltando)
    {
        Projetil.VirouAgora = false;
        Projetil.TempoVoltando += Dt;
        return Projetil.TempoVoltando < VoltaMaximaDoProjetil;
    }
    Projetil.Vida -= Dt;
    Projetil.Percorrido += Projetil.Velocidade * Dt;
    // O que volta vira na metade do caminho (a ida e a volta somam o alcance inteiro).
    Projetil.VirouAgora = Projetil.Volta && !Projetil.Voltando && Projetil.Percorrido >= Projetil.AlcanceMaximo * 0.5f;
    if (Projetil.VirouAgora)
    {
        Projetil.Voltando = true;
    }
    return Projetil.Vida > 0.f && Projetil.Percorrido < Projetil.AlcanceMaximo;
}

FAcertoEntrada AcertoDoProjetil(const FProjetil& Projetil)
{
    FAcertoEntrada Entrada;
    Entrada.Dano = Projetil.Dano;
    Entrada.Recuo = Projetil.Recuo;
    Entrada.Derruba = Projetil.Derruba;
    Entrada.LadoDaOrigem = Projetil.Lado;
    Entrada.Natureza = Projetil.Natureza;
    Entrada.Especial = Projetil.Especial;
    return Entrada;
}

// ── Tabela de golpes ─────────────────────────────────────────────────────────────────────
namespace
{
// Separa uma linha de CSV respeitando aspas ("a,b" e "" dentro de aspas).
std::vector<std::string> SepararLinha(const std::string& Linha)
{
    std::vector<std::string> Campos;
    std::string Atual;
    bool EntreAspas = false;
    for (size_t i = 0; i < Linha.size(); ++i)
    {
        const char C = Linha[i];
        if (EntreAspas)
        {
            if (C == '"' && i + 1 < Linha.size() && Linha[i + 1] == '"') { Atual += '"'; ++i; }
            else if (C == '"') EntreAspas = false;
            else Atual += C;
        }
        else if (C == '"') EntreAspas = true;
        else if (C == ',') { Campos.push_back(Atual); Atual.clear(); }
        else if (C != '\r') Atual += C;
    }
    Campos.push_back(Atual);
    return Campos;
}

bool LerNumero(const std::string& Texto, float& Saida)
{
    if (Texto.empty()) { Saida = 0.f; return true; }
    char* Fim = nullptr;
    const double Valor = std::strtod(Texto.c_str(), &Fim);
    if (Fim == Texto.c_str() || *Fim != '\0') return false;
    Saida = static_cast<float>(Valor);
    return true;
}

bool LerBooleano(const std::string& Texto, bool& Saida)
{
    if (Texto == "True" || Texto == "true" || Texto == "1") { Saida = true; return true; }
    if (Texto.empty() || Texto == "False" || Texto == "false" || Texto == "0") { Saida = false; return true; }
    return false;
}
} // namespace

std::vector<FLinhaCsv> LerCsv(const std::string& Csv, std::vector<std::string>& Cabecalho, std::vector<std::string>& Erros)
{
    std::vector<FLinhaCsv> Linhas;
    Cabecalho.clear();
    size_t Inicio = 0;
    int NumeroDaLinha = 0;
    while (Inicio < Csv.size())
    {
        size_t Fim = Csv.find('\n', Inicio);
        if (Fim == std::string::npos) Fim = Csv.size();
        const std::string Linha = Csv.substr(Inicio, Fim - Inicio);
        Inicio = Fim + 1;
        ++NumeroDaLinha;
        if (Linha.empty() || Linha == "\r") continue;

        FLinhaCsv L;
        L.Numero = NumeroDaLinha;
        L.Campos = SepararLinha(Linha);
        if (Cabecalho.empty()) { Cabecalho = L.Campos; continue; }
        if (L.Campos.size() != Cabecalho.size())
        {
            Erros.push_back("linha " + std::to_string(NumeroDaLinha) + ": " + std::to_string(L.Campos.size()) +
                            " colunas, o cabeçalho tem " + std::to_string(Cabecalho.size()));
            continue;
        }
        Linhas.push_back(L);
    }
    return Linhas;
}

bool LerNumeroDoCsv(const std::string& Texto, float& Saida) { return LerNumero(Texto, Saida); }
bool LerBooleanoDoCsv(const std::string& Texto, bool& Saida) { return LerBooleano(Texto, Saida); }

std::vector<FGolpe> LerGolpes(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<FGolpe> Golpes;
    std::vector<std::string> Cabecalho;
    size_t Inicio = 0;
    int NumeroDaLinha = 0;
    while (Inicio < Csv.size())
    {
        size_t Fim = Csv.find('\n', Inicio);
        if (Fim == std::string::npos) Fim = Csv.size();
        const std::string Linha = Csv.substr(Inicio, Fim - Inicio);
        Inicio = Fim + 1;
        ++NumeroDaLinha;
        if (Linha.empty() || Linha == "\r") continue;

        const std::vector<std::string> Campos = SepararLinha(Linha);
        if (Cabecalho.empty()) { Cabecalho = Campos; continue; }
        if (Campos.size() != Cabecalho.size())
        {
            Erros.push_back("linha " + std::to_string(NumeroDaLinha) + ": " + std::to_string(Campos.size()) +
                            " colunas, o cabeçalho tem " + std::to_string(Cabecalho.size()));
            continue;
        }

        FGolpe G;
        bool Ok = true;
        std::string Problema;
        for (size_t c = 0; c < Campos.size() && Ok; ++c)
        {
            const std::string& Nome = Cabecalho[c];
            const std::string& V = Campos[c];
            float Numero = 0.f;
            auto Num = [&](float& Destino) { if (!LerNumero(V, Destino)) { Ok = false; Problema = Nome + "='" + V + "'"; } };
            auto Bool = [&](bool& Destino) { if (!LerBooleano(V, Destino)) { Ok = false; Problema = Nome + "='" + V + "'"; } };

            if (Nome == "Name") G.Chave = V;
            else if (Nome == "Lutador") G.Lutador = V;
            else if (Nome == "Golpe") G.Id = V;
            else if (Nome == "Nome") G.Nome = V;
            else if (Nome == "Tipo")
            {
                if (V == "normal" || V.empty()) G.Tipo = ETipoGolpe::Normal;
                else if (V == "projetil") G.Tipo = ETipoGolpe::Projetil;
                else if (V == "giro") G.Tipo = ETipoGolpe::Giro;
                else { Ok = false; Problema = "Tipo='" + V + "'"; }
            }
            else if (Nome == "Projetil") G.Projetil = V;
            else if (Nome == "Dano") Num(G.Dano);
            else if (Nome == "Chi") { Num(Numero); G.Chi = static_cast<int>(Numero); }
            else if (Nome == "Inicio") Num(G.Inicio);
            else if (Nome == "Ativo") Num(G.Ativo);
            else if (Nome == "Total") Num(G.Total);
            else if (Nome == "Alcance") Num(G.Alcance);
            else if (Nome == "Altura") Num(G.Altura);
            else if (Nome == "Recuo") Num(G.Recuo);
            else if (Nome == "Lanca") Num(G.Lanca);
            else if (Nome == "Avanco") Num(G.Avanco);
            else if (Nome == "Velocidade") Num(G.Velocidade);
            else if (Nome == "Repete") Num(G.Repete);
            else if (Nome == "Congela") Num(G.Congela);
            else if (Nome == "Tremor") Num(G.Tremor);
            else if (Nome == "Derruba") Bool(G.Derruba);
            else if (Nome == "DerrubaNoFim") Bool(G.DerrubaNoFim);
            else if (Nome == "DosDoisLados") Bool(G.DosDoisLados);
            else if (Nome == "Proximo") G.Proximo = V;
            else if (Nome == "Texto") G.Texto = V;
            else if (Nome == "Som") G.Som = V;
            else if (Nome == "IaPeso") Num(G.PesoIa);
            else if (Nome == "Atravessa") Bool(G.Atravessa);
            else if (Nome == "Volta") Bool(G.Volta);
            else if (Nome == "Parte")
            {
                G.Parte = V;
                if (!ParteValida(V))
                {
                    Ok = false;
                    Problema = "Parte='" + V + "'";
                }
            }
        }
        if (!Ok)
        {
            Erros.push_back("linha " + std::to_string(NumeroDaLinha) + ": valor inválido em " + Problema);
            continue;
        }
        Golpes.push_back(G);
    }
    return Golpes;
}

const FGolpe* AcharGolpe(const std::vector<FGolpe>& Golpes, const std::string& Chave)
{
    for (const FGolpe& G : Golpes)
        if (MesmoId(G.Chave, Chave)) return &G;
    return nullptr;
}

std::vector<FLutador> LerLutadores(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<FLutador> Lutadores;
    std::vector<std::string> Cabecalho;
    size_t Inicio = 0;
    int NumeroDaLinha = 0;
    while (Inicio < Csv.size())
    {
        size_t Fim = Csv.find('\n', Inicio);
        if (Fim == std::string::npos) Fim = Csv.size();
        const std::string Linha = Csv.substr(Inicio, Fim - Inicio);
        Inicio = Fim + 1;
        ++NumeroDaLinha;
        if (Linha.empty() || Linha == "\r") continue;

        const std::vector<std::string> Campos = SepararLinha(Linha);
        if (Cabecalho.empty()) { Cabecalho = Campos; continue; }
        if (Campos.size() != Cabecalho.size())
        {
            Erros.push_back("linha " + std::to_string(NumeroDaLinha) + ": " + std::to_string(Campos.size()) +
                            " colunas, o cabeçalho tem " + std::to_string(Cabecalho.size()));
            continue;
        }

        FLutador L;
        bool Ok = true;
        std::string Problema;
        for (size_t c = 0; c < Campos.size() && Ok; ++c)
        {
            const std::string& Nome = Cabecalho[c];
            const std::string& V = Campos[c];
            float Numero = 0.f;
            auto Num = [&](float& Destino) { if (!LerNumero(V, Destino)) { Ok = false; Problema = Nome + "='" + V + "'"; } };
            auto Bool = [&](bool& Destino) { if (!LerBooleano(V, Destino)) { Ok = false; Problema = Nome + "='" + V + "'"; } };

            if (Nome == "Name") L.Id = V;
            else if (Nome == "Nome") L.Nome = V;
            else if (Nome == "Titulo") L.Titulo = V;
            else if (Nome == "Lado")
            {
                if (V == "jogador") L.Lado = ELado::Jogador;
                else if (V == "inimigo") L.Lado = ELado::Inimigo;
                else { Ok = false; Problema = "Lado='" + V + "'"; }
            }
            else if (Nome == "Vida") Num(L.Vida);
            else if (Nome == "Velocidade") Num(L.Velocidade);
            else if (Nome == "Corrida") Num(L.Corrida);
            else if (Nome == "Escala") Num(L.Escala);
            else if (Nome == "Pontos") { Num(Numero); L.Pontos = static_cast<int>(Numero); }
            else if (Nome == "Chefe") Bool(L.Chefe);
            else if (Nome == "Armadura") Bool(L.Armadura);
            else if (Nome == "Teleporta") { Num(Numero); L.Teleporta = static_cast<int>(Numero); }
            else if (Nome == "Invoca") Bool(L.Invoca);
            else if (Nome == "Arma") L.Arma = V;
            else if (Nome == "IaAlcance") Num(L.Ia.Alcance);
            else if (Nome == "IaAgressividade") Num(L.Ia.Agressividade);
            else if (Nome == "IaDefende") Num(L.Ia.Defende);
            else if (Nome == "IaPausaMin") Num(L.Ia.PausaMin);
            else if (Nome == "IaPausaMax") Num(L.Ia.PausaMax);
            else if (Nome == "IaInveste") Num(L.Ia.Investe);
            else if (Nome == "IaArremessa") Num(L.Ia.Arremessa);
            else if (Nome == "IaDistanciaMin") Num(L.Ia.DistanciaMin);
            else if (Nome == "IaDistanciaMax") Num(L.Ia.DistanciaMax);
            else if (Nome == "IaEspera") Num(L.Ia.Espera);
        }
        if (!Ok)
        {
            Erros.push_back("linha " + std::to_string(NumeroDaLinha) + ": valor inválido em " + Problema);
            continue;
        }
        if (L.Escala <= 0.f) L.Escala = 1.f;
        L.Ia.Teleporta = L.Teleporta;
        L.Ia.Invoca = L.Invoca;
        L.Ia.Escala = L.Escala;
        L.Ia.Alcance *= L.Escala;
        L.Ia.DistanciaMin *= L.Escala;
        L.Ia.DistanciaMax *= L.Escala;
        L.Ia.Espera *= L.Escala;
        Lutadores.push_back(L);
    }
    return Lutadores;
}

const FLutador* AcharLutador(const std::vector<FLutador>& Lutadores, const std::string& Id)
{
    for (const FLutador& L : Lutadores)
    {
        if (MesmoId(L.Id, Id)) return &L;
    }
    return nullptr;
}

std::vector<std::string> ConferirGolpes(const std::vector<FGolpe>& Golpes)
{
    std::vector<std::string> Problemas;
    for (size_t i = 0; i < Golpes.size(); ++i)
    {
        const FGolpe& G = Golpes[i];
        const std::string Quem = G.Chave.empty() ? "(sem chave)" : G.Chave;
        if (G.Chave != G.Lutador + "." + G.Id) Problemas.push_back(Quem + ": a chave não é <Lutador>.<Golpe>");
        for (size_t j = 0; j < i; ++j)
            if (Golpes[j].Chave == G.Chave) Problemas.push_back(Quem + ": chave repetida");
        if (G.Total <= 0.f) Problemas.push_back(Quem + ": Total precisa ser maior que zero");
        if (G.Dano <= 0.f) Problemas.push_back(Quem + ": golpe sem dano");
        if (G.Tipo == ETipoGolpe::Projetil)
        {
            if (G.Velocidade <= 0.f) Problemas.push_back(Quem + ": projétil sem velocidade");
            if (G.Inicio >= G.Total) Problemas.push_back(Quem + ": o projétil sai depois do fim do golpe");
        }
        else
        {
            if (G.Ativo <= 0.f) Problemas.push_back(Quem + ": golpe sem tempo ativo");
            if (G.Inicio + G.Ativo > G.Total + 1e-4f) Problemas.push_back(Quem + ": Inicio + Ativo passa do Total");
            if (G.Alcance <= 0.f) Problemas.push_back(Quem + ": golpe sem alcance");
        }
        if (G.Tipo == ETipoGolpe::Giro && G.Repete <= 0.f) Problemas.push_back(Quem + ": giro sem intervalo de repetição");
        if (G.Id == "especial" && G.Chi <= 0) Problemas.push_back(Quem + ": especial sem custo de chi");
        if (!G.Proximo.empty())
        {
            const FGolpe* P = AcharGolpe(Golpes, G.Proximo);
            if (!P) Problemas.push_back(Quem + ": Proximo '" + G.Proximo + "' não existe");
            else if (P->Lutador != G.Lutador) Problemas.push_back(Quem + ": a sequência pula para outro lutador");
        }
    }
    return Problemas;
}

} // namespace Regras
} // namespace PDS
