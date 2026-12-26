// PUNHOS DE SHAOLIN — o caminho do monge. Ver PDSCaminho.h.
#include "PDSCaminho.h"
#include "PDSFase.h"
#include "PDSIds.h"
#include "PDSTextosDaTela.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace PDS
{
namespace Regras
{

EDestino DestinoDoInimigo(bool FicouTonto, bool FoiFinalizado)
{
    if (FoiFinalizado) return EDestino::Finalizado;
    if (FicouTonto) return EDestino::Poupado;
    return EDestino::NaoConta;
}

namespace
{
bool LerEfeito(const std::string& Texto, EEfeitoDaMelhoria& Saida)
{
    if (Texto == "vida") Saida = EEfeitoDaMelhoria::Vida;
    else if (Texto == "chi") Saida = EEfeitoDaMelhoria::Chi;
    else if (Texto == "furia") Saida = EEfeitoDaMelhoria::Furia;
    else if (Texto == "forca") Saida = EEfeitoDaMelhoria::Forca;
    else return false;
    return true;
}

bool LerContagem(const std::string& Texto, long long& Saida)
{
    if (Texto.empty()) return false;
    char* Fim = nullptr;
    const long long Valor = std::strtoll(Texto.c_str(), &Fim, 10);
    if (*Fim != '\0' || Valor < 0) return false;
    Saida = Valor;
    return true;
}
} // namespace

std::vector<FMelhoria> LerMelhorias(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FMelhoria> Todas;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FMelhoria M;
        bool Ok = true;
        std::string Problema;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            const std::string& V = Linha.Campos[c];
            const std::string& Coluna = Cabecalho[c];
            float Numero = 0;
            if (Coluna == "Name") M.Id = V;
            else if (Coluna == "Nome") M.Nome = V;
            else if (Coluna == "Efeito") { if (!LerEfeito(V, M.Efeito)) { Ok = false; Problema = "efeito desconhecido: " + V; } }
            else if (Coluna == "PorNivel") Ok = LerNumeroDoCsv(V, M.PorNivel) && Ok;
            else if (Coluna == "Niveis") { Ok = LerNumeroDoCsv(V, Numero) && Ok; M.Niveis = static_cast<int>(Numero); }
            else if (Coluna == "Custo") { Ok = LerNumeroDoCsv(V, Numero) && Ok; M.Custo = static_cast<int>(Numero); }
        }
        if (Ok && M.Id.empty()) { Ok = false; Problema = "sem id"; }
        if (Ok && M.Id.find('.') != std::string::npos) { Ok = false; Problema = "id com ponto (o progresso usa o ponto)"; }
        if (Ok && (M.Niveis < 1 || M.Custo < 1 || M.PorNivel <= 0.f)) { Ok = false; Problema = "níveis, custo e efeito por nível têm de ser positivos"; }
        if (Ok && AcharMelhoria(Todas, M.Id)) { Ok = false; Problema = "id repetido: " + M.Id; }
        if (!Ok)
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + (Problema.empty() ? std::string("número ilegível") : Problema));
            continue;
        }
        Todas.push_back(M);
    }
    return Todas;
}

const FMelhoria* AcharMelhoria(const std::vector<FMelhoria>& Todas, const std::string& Id)
{
    for (const FMelhoria& M : Todas)
    {
        if (MesmoId(M.Id, Id)) return &M;
    }
    return nullptr;
}

void RegistrarDestino(FCaminho& Caminho, EDestino Destino)
{
    if (Destino == EDestino::Finalizado) ++Caminho.Finalizados;
    else if (Destino == EDestino::Poupado) ++Caminho.Poupados;
}

EFinal FinalDaHistoria(const FCaminho& Caminho)
{
    return Caminho.Finalizados > Caminho.Poupados ? EFinal::Raiva : EFinal::Disciplina;
}

long long GanharExperiencia(FCaminho& Caminho, long long PontosNaFase)
{
    const long long Ganho = std::max(0LL, PontosNaFase) / PontosPorExperiencia;
    Caminho.Experiencia += Ganho;
    return Ganho;
}

int NivelDaMelhoria(const FCaminho& Caminho, const std::string& Monge, const std::string& Melhoria)
{
    for (const FNivelComprado& N : Caminho.Niveis)
    {
        if (MesmoId(N.Monge, Monge) && MesmoId(N.Melhoria, Melhoria)) return N.Nivel;
    }
    return 0;
}

int CustoDoProximoNivel(const FMelhoria& Melhoria, int NivelAtual)
{
    if (NivelAtual >= Melhoria.Niveis) return -1;
    return (std::max(0, NivelAtual) + 1) * Melhoria.Custo;
}

bool ComprarMelhoria(FCaminho& Caminho, const std::vector<FMelhoria>& Todas, const std::string& Monge, const std::string& Id)
{
    const FMelhoria* M = AcharMelhoria(Todas, Id);
    if (!M || Monge.empty() || Monge.find('.') != std::string::npos) return false;
    const int Atual = NivelDaMelhoria(Caminho, Monge, Id);
    const int Custo = CustoDoProximoNivel(*M, Atual);
    if (Custo < 0 || Caminho.Experiencia < Custo) return false;
    Caminho.Experiencia -= Custo;
    for (FNivelComprado& N : Caminho.Niveis)
    {
        if (MesmoId(N.Monge, Monge) && MesmoId(N.Melhoria, Id))
        {
            ++N.Nivel;
            return true;
        }
    }
    FNivelComprado Novo;
    Novo.Monge = Monge;
    Novo.Melhoria = Id;
    Novo.Nivel = 1;
    Caminho.Niveis.push_back(Novo);
    return true;
}

FBonusDoMonge BonusDoMonge(const FCaminho& Caminho, const std::vector<FMelhoria>& Todas, const std::string& Monge)
{
    FBonusDoMonge B;
    for (const FMelhoria& M : Todas)
    {
        const int Nivel = std::min(M.Niveis, NivelDaMelhoria(Caminho, Monge, M.Id));
        const float Total = M.PorNivel * static_cast<float>(Nivel);
        switch (M.Efeito)
        {
        case EEfeitoDaMelhoria::Vida: B.VidaExtra += Total; break;
        case EEfeitoDaMelhoria::Chi: B.ChiExtraPorAcerto += static_cast<int>(Total + 0.5f); break;
        case EEfeitoDaMelhoria::Furia: B.FuriaExtra += Total; break;
        case EEfeitoDaMelhoria::Forca: B.MultiplicadorDeDano += Total; break;
        }
    }
    return B;
}

void GuardarHabilidade(FCaminho& Caminho, const FHabilidadeEscolhida& Escolha)
{
    for (FHabilidadeEscolhida& E : Caminho.Habilidades)
    {
        if (E.Jogador == Escolha.Jogador && E.Santuario == Escolha.Santuario && MesmoId(E.Monge, Escolha.Monge))
        {
            E.Habilidade = Escolha.Habilidade;
            return;
        }
    }
    Caminho.Habilidades.push_back(Escolha);
}

bool LerLinhaDoCaminho(FCaminho& Caminho, const std::string& Chave, const std::string& Valor)
{
    long long Numero = 0;
    if (Chave == "finalizados") { if (LerContagem(Valor, Numero)) Caminho.Finalizados = Numero; return true; }
    if (Chave == "poupados") { if (LerContagem(Valor, Numero)) Caminho.Poupados = Numero; return true; }
    if (Chave == "experiencia") { if (LerContagem(Valor, Numero)) Caminho.Experiencia = Numero; return true; }
    const std::string DaHabilidade = "habilidade.";
    if (Chave.compare(0, DaHabilidade.size(), DaHabilidade) == 0)
    {
        // Torta (jogador ou santuário que não existe, sem monge, sem id): é do caminho, mas fica de fora.
        const size_t Primeiro = Chave.find('.', DaHabilidade.size());
        const size_t Ultimo = Chave.rfind('.');
        if (Primeiro == std::string::npos || Ultimo <= Primeiro + 1 || Valor.empty()) return true;
        long long Jogador = 0, Santuario = 0;
        if (!LerContagem(Chave.substr(DaHabilidade.size(), Primeiro - DaHabilidade.size()), Jogador)
            || !LerContagem(Chave.substr(Ultimo + 1), Santuario)) return true;
        if (Jogador < 1 || Jogador > MaximoDeJogadores || Santuario < 1 || Santuario > NumeroDeSantuarios) return true;
        FHabilidadeEscolhida E;
        E.Jogador = static_cast<int>(Jogador);
        E.Monge = Chave.substr(Primeiro + 1, Ultimo - Primeiro - 1);
        E.Santuario = static_cast<int>(Santuario);
        E.Habilidade = Valor;
        GuardarHabilidade(Caminho, E);
        return true;
    }
    const std::string Prefixo = "melhoria.";
    if (Chave.compare(0, Prefixo.size(), Prefixo) != 0) return false;
    const std::string Resto = Chave.substr(Prefixo.size());
    const size_t Ponto = Resto.find('.');
    if (Ponto == std::string::npos || Ponto == 0 || Ponto + 1 >= Resto.size()) return true;    // do caminho, mas torta: ignora
    if (!LerContagem(Valor, Numero) || Numero <= 0) return true;
    FNivelComprado N;
    N.Monge = Resto.substr(0, Ponto);
    N.Melhoria = Resto.substr(Ponto + 1);
    N.Nivel = static_cast<int>(std::min<long long>(Numero, 99));
    for (FNivelComprado& Existente : Caminho.Niveis)
    {
        if (MesmoId(Existente.Monge, N.Monge) && MesmoId(Existente.Melhoria, N.Melhoria))
        {
            Existente.Nivel = N.Nivel;
            return true;
        }
    }
    Caminho.Niveis.push_back(N);
    return true;
}

std::string EscreverCaminho(const FCaminho& Caminho)
{
    std::string T;
    T += "finalizados=" + std::to_string(Caminho.Finalizados) + "\n";
    T += "poupados=" + std::to_string(Caminho.Poupados) + "\n";
    T += "experiencia=" + std::to_string(Caminho.Experiencia) + "\n";
    for (const FNivelComprado& N : Caminho.Niveis)
    {
        if (N.Nivel > 0) T += "melhoria." + N.Monge + "." + N.Melhoria + "=" + std::to_string(N.Nivel) + "\n";
    }
    for (const FHabilidadeEscolhida& E : Caminho.Habilidades)
    {
        T += "habilidade." + std::to_string(E.Jogador) + "." + E.Monge + "." + std::to_string(E.Santuario) + "=" + E.Habilidade + "\n";
    }
    return T;
}

std::string TextoDaMelhoria(const FMelhoria& Melhoria)
{
    const int Numero = static_cast<int>(std::lround(Melhoria.PorNivel));
    switch (Melhoria.Efeito)
    {
    case EEfeitoDaMelhoria::Vida: return TrocarNumero(TextoDaTela(PDS_TX("+{n} de vida")), Numero);
    case EEfeitoDaMelhoria::Chi: return TrocarNumero(TextoDaTela(PDS_TX("+{n} de chi por acerto")), Numero);
    case EEfeitoDaMelhoria::Furia: return TrocarNumero(TextoDaTela(PDS_TX("+{n} s de Fúria")), Numero);
    case EEfeitoDaMelhoria::Forca:
        return TrocarNumero(TextoDaTela(PDS_TX("+{n}% de força nos golpes")), static_cast<int>(std::lround(Melhoria.PorNivel * 100.f)));
    }
    return "";
}

} // namespace Regras
} // namespace PDS
