// PUNHOS DE SHAOLIN — o modo foto (ver PDSModoFoto.h).
#include "PDSModoFoto.h"

#include "PDSTextosDaTela.h"

#include <cmath>
#include <cstdio>

namespace PDS
{
namespace Regras
{

namespace
{
constexpr float GrausParaRadianos = 3.14159265f / 180.f;

float Prender(float Valor, float Minimo, float Maximo)
{
    return Valor < Minimo ? Minimo : (Valor > Maximo ? Maximo : Valor);
}

float Distancia(const FPonto3& A, const FPonto3& B)
{
    const float X = A.X - B.X, Y = A.Y - B.Y, Z = A.Z - B.Z;
    return std::sqrt(X * X + Y * Y + Z * Z);
}

// A guinada fica em (-180, 180].
float AcertarGuinada(float Graus)
{
    while (Graus > 180.f) Graus -= 360.f;
    while (Graus <= -180.f) Graus += 360.f;
    return Graus;
}

bool EDoDono(const FModoFoto& Foto, int Jogador)
{
    return Foto.Aberto && Jogador >= 0 && Foto.Dono == Jogador;
}

std::string Formatar(const char* Formato, float Valor)
{
    char Texto[32];
    std::snprintf(Texto, sizeof(Texto), Formato, static_cast<double>(Valor));
    return Texto;
}
} // namespace

void AbrirModoFoto(FModoFoto& Foto, int Dono, const FPonto3& Centro, float Chao, const FPonto3& Posicao,
                   float Guinada, float Inclinacao, float Campo)
{
    Foto = FModoFoto();
    Foto.Aberto = true;
    Foto.Dono = Dono;
    Foto.Centro = Centro;
    Foto.Chao = Chao;
    Foto.PosicaoInicial = Posicao;
    Foto.GuinadaInicial = AcertarGuinada(Guinada);
    Foto.InclinacaoInicial = Prender(Inclinacao, -InclinacaoMaximaDaFoto, InclinacaoMaximaDaFoto);
    Foto.CampoInicial = Prender(Campo, CampoMinimoDaFoto, CampoMaximoDaFoto);
    Foto.Posicao = Posicao;
    Foto.Guinada = Foto.GuinadaInicial;
    Foto.Inclinacao = Foto.InclinacaoInicial;
    Foto.CampoDeVisao = Foto.CampoInicial;
}

void FecharModoFoto(FModoFoto& Foto)
{
    Foto = FModoFoto();
}

float RaioDestaFoto(const FModoFoto& Foto)
{
    const float Inicial = Distancia(Foto.PosicaoInicial, Foto.Centro);
    return Inicial > RaioDaFoto ? Inicial : RaioDaFoto;
}

void RestringirFoto(FModoFoto& Foto)
{
    const float Raio = RaioDestaFoto(Foto);
    const float Longe = Distancia(Foto.Posicao, Foto.Centro);
    if (Longe > Raio)
    {
        const float Fator = Raio / Longe;
        Foto.Posicao.X = Foto.Centro.X + (Foto.Posicao.X - Foto.Centro.X) * Fator;
        Foto.Posicao.Y = Foto.Centro.Y + (Foto.Posicao.Y - Foto.Centro.Y) * Fator;
        Foto.Posicao.Z = Foto.Centro.Z + (Foto.Posicao.Z - Foto.Centro.Z) * Fator;
    }
    const float Piso = Foto.Chao + AcimaDoChaoNaFoto;
    if (Foto.Posicao.Z < Piso) Foto.Posicao.Z = Piso;
}

bool MoverFoto(FModoFoto& Foto, int Jogador, float Frente, float Direita, float Subir, float Dt)
{
    if (!EDoDono(Foto, Jogador) || Dt <= 0) return false;
    Frente = Prender(Frente, -1, 1);
    Direita = Prender(Direita, -1, 1);
    Subir = Prender(Subir, -1, 1);
    if (Frente == 0 && Direita == 0 && Subir == 0) return false;
    const float Radianos = Foto.Guinada * GrausParaRadianos;
    const float Cos = std::cos(Radianos), Sen = std::sin(Radianos);
    const float Passo = VelocidadeDaFoto * Dt;
    // Frente é (cos, sen) e direita é (-sen, cos), como o FRotator da Unreal.
    Foto.Posicao.X += (Frente * Cos - Direita * Sen) * Passo;
    Foto.Posicao.Y += (Frente * Sen + Direita * Cos) * Passo;
    Foto.Posicao.Z += Subir * Passo;
    RestringirFoto(Foto);
    return true;
}

bool GirarFoto(FModoFoto& Foto, int Jogador, float Guinada, float Inclinacao, float Dt)
{
    if (!EDoDono(Foto, Jogador) || Dt <= 0) return false;
    Guinada = Prender(Guinada, -1, 1);
    Inclinacao = Prender(Inclinacao, -1, 1);
    if (Guinada == 0 && Inclinacao == 0) return false;
    Foto.Guinada = AcertarGuinada(Foto.Guinada + Guinada * GiroDaFoto * Dt);
    Foto.Inclinacao = Prender(Foto.Inclinacao + Inclinacao * GiroDaFoto * Dt, -InclinacaoMaximaDaFoto, InclinacaoMaximaDaFoto);
    return true;
}

bool MoverNoPainelDaFoto(FModoFoto& Foto, int Jogador, int Passo)
{
    if (!EDoDono(Foto, Jogador) || Passo == 0) return false;
    const int N = QuantosAjustesDaFoto;
    Foto.Ajuste = ((Foto.Ajuste + (Passo > 0 ? 1 : -1)) % N + N) % N;
    return true;
}

EAjusteDaFoto AjusteMarcado(const FModoFoto& Foto)
{
    const int I = Foto.Ajuste < 0 ? 0 : (Foto.Ajuste >= QuantosAjustesDaFoto ? QuantosAjustesDaFoto - 1 : Foto.Ajuste);
    return static_cast<EAjusteDaFoto>(I);
}

bool AjustarFoto(FModoFoto& Foto, int Jogador, int Passo)
{
    if (!EDoDono(Foto, Jogador) || Passo == 0) return false;
    const float Lado = Passo > 0 ? 1.f : -1.f;
    switch (AjusteMarcado(Foto))
    {
    case EAjusteDaFoto::CampoDeVisao:
        Foto.CampoDeVisao = Prender(Foto.CampoDeVisao + Lado * PassoDoCampoDaFoto, CampoMinimoDaFoto, CampoMaximoDaFoto);
        return true;
    case EAjusteDaFoto::Desfoque:
        // Arredonda para o décimo, para o passo não acumular erro (0.1 + 0.2 ≠ 0.3).
        Foto.Desfoque = Prender(std::round((Foto.Desfoque + Lado * PassoDoDesfoque) * 10.f) / 10.f, 0, 1);
        return true;
    case EAjusteDaFoto::Foco:
        Foto.Foco = Prender(Foto.Foco + Lado * PassoDoFoco, 0, FocoMaximoDaFoto);
        return true;
    case EAjusteDaFoto::Filtro:
    {
        const int N = QuantosFiltrosDaFoto;
        Foto.Filtro = static_cast<EFiltroDaFoto>(((static_cast<int>(Foto.Filtro) + (Passo > 0 ? 1 : -1)) % N + N) % N);
        return true;
    }
    case EAjusteDaFoto::Vinheta:
        Foto.Vinheta = Prender(std::round((Foto.Vinheta + Lado * PassoDoDesfoque) * 10.f) / 10.f, 0, 1);
        return true;
    case EAjusteDaFoto::Rolagem:
        Foto.Rolagem = Prender(Foto.Rolagem + Lado * PassoDaRolagem, -RolagemMaximaDaFoto, RolagemMaximaDaFoto);
        return true;
    case EAjusteDaFoto::Recentrar:
        Foto.Posicao = Foto.PosicaoInicial;
        Foto.Guinada = Foto.GuinadaInicial;
        Foto.Inclinacao = Foto.InclinacaoInicial;
        Foto.CampoDeVisao = Foto.CampoInicial;
        Foto.Rolagem = 0;
        return true;
    }
    return false;
}

bool AlternarPainelDaFoto(FModoFoto& Foto, int Jogador)
{
    if (!EDoDono(Foto, Jogador)) return false;
    Foto.PainelEscondido = !Foto.PainelEscondido;
    return true;
}

float AberturaDaFoto(float Desfoque)
{
    const float T = Prender(Desfoque, 0, 1);
    return AberturaSemDesfoque * std::pow(AberturaComDesfoque / AberturaSemDesfoque, T);
}

float DistanciaDoFoco(const FModoFoto& Foto)
{
    return Foto.Foco > 0 ? Foto.Foco : Distancia(Foto.Posicao, Foto.Centro);
}

FCorDoFiltro DadosDoFiltro(EFiltroDaFoto Filtro)
{
    FCorDoFiltro Cor;
    switch (Filtro)
    {
    case EFiltroDaFoto::Natural:
        break;
    case EFiltroDaFoto::PretoEBranco:
        Cor.Saturacao = 0; Cor.Contraste = 1.1f;
        break;
    case EFiltroDaFoto::Sepia:
        Cor.Saturacao = 0; Cor.R = 1.12f; Cor.G = 1.0f; Cor.B = 0.78f; Cor.Contraste = 1.05f;
        break;
    case EFiltroDaFoto::Nanquim:
        // A pintura a tinta: preto e branco de contraste duro.
        Cor.Saturacao = 0; Cor.Contraste = 1.6f;
        break;
    case EFiltroDaFoto::Entardecer:
        Cor.Saturacao = 1.1f; Cor.R = 1.15f; Cor.G = 1.0f; Cor.B = 0.85f;
        break;
    case EFiltroDaFoto::Inverno:
        Cor.Saturacao = 0.8f; Cor.R = 0.9f; Cor.G = 1.0f; Cor.B = 1.15f;
        break;
    }
    return Cor;
}

std::string NomeDoAjusteDaFoto(EAjusteDaFoto Ajuste)
{
    switch (Ajuste)
    {
    case EAjusteDaFoto::CampoDeVisao: return PDS_TX("Campo de visão");
    case EAjusteDaFoto::Desfoque: return PDS_TX("Desfoque");
    case EAjusteDaFoto::Foco: return PDS_TX("Foco");
    case EAjusteDaFoto::Filtro: return PDS_TX("Filtro");
    case EAjusteDaFoto::Vinheta: return PDS_TX("Vinheta");
    case EAjusteDaFoto::Rolagem: return PDS_TX("Inclinar");
    case EAjusteDaFoto::Recentrar: return PDS_TX("Recentrar a câmera");
    }
    return "";
}

std::string NomeDoFiltroDaFoto(EFiltroDaFoto Filtro)
{
    switch (Filtro)
    {
    case EFiltroDaFoto::Natural: return PDS_TX("Natural");
    case EFiltroDaFoto::PretoEBranco: return PDS_TX("Preto e branco");
    case EFiltroDaFoto::Sepia: return PDS_TX("Sépia");
    case EFiltroDaFoto::Nanquim: return PDS_TX("Nanquim");
    case EFiltroDaFoto::Entardecer: return PDS_TX("Entardecer");
    case EFiltroDaFoto::Inverno: return PDS_TX("Inverno");
    }
    return "";
}

std::string ValorDoAjusteDaFoto(const FModoFoto& Foto, EAjusteDaFoto Ajuste)
{
    switch (Ajuste)
    {
    case EAjusteDaFoto::CampoDeVisao: return Formatar("%.0f°", Foto.CampoDeVisao);
    case EAjusteDaFoto::Desfoque: return Formatar("%.0f%%", Foto.Desfoque * 100.f);
    case EAjusteDaFoto::Foco: return Foto.Foco > 0 ? Formatar("%.1f m", Foto.Foco / 100.f) : TextoDaTela(PDS_TX("Automático"));
    case EAjusteDaFoto::Filtro: return TextoDaTela(NomeDoFiltroDaFoto(Foto.Filtro));
    case EAjusteDaFoto::Vinheta: return Formatar("%.0f%%", Foto.Vinheta * 100.f);
    case EAjusteDaFoto::Rolagem: return Formatar("%.0f°", Foto.Rolagem);
    case EAjusteDaFoto::Recentrar: return "";
    }
    return "";
}

} // namespace Regras
} // namespace PDS
