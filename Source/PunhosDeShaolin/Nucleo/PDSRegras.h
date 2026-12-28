// PUNHOS DE SHAOLIN — regras de combate puras.
//
// Nada aqui inclui a Unreal: é C++17 com a biblioteca padrão, compilado sem exceções e sem RTTI
// (como a Unreal compila). Assim as regras rodam e são testadas na nuvem
// (Tools/testar-nucleo.sh) e o jogo usa o mesmo código. Porta das regras do protótipo web
// (web/js/motor.js, função aplicarDano e vizinhas), com as mesmas decisões de design.
//
// Unidades: centímetros, segundos. Tabelas em Data/*.csv.
#pragma once

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

// ── Golpe ────────────────────────────────────────────────────────────────────────────────
enum class ETipoGolpe { Normal, Projetil, Giro };

struct FGolpe
{
    std::string Chave;          // "<lutador>.<golpe>", a chave da linha em Data/Golpes.csv
    std::string Lutador;
    std::string Id;
    std::string Nome;           // nome do poder, quando é especial ("Sopro do Dragão")
    ETipoGolpe Tipo = ETipoGolpe::Normal;
    std::string Projetil;
    float Dano = 0;
    int Chi = 0;                // custo em chi (só especiais)
    float Inicio = 0;           // s até o acerto ligar
    float Ativo = 0;            // s com o acerto ligado
    float Total = 0;            // duração do golpe
    float Alcance = 0;          // cm
    float Altura = 0;           // cm
    float Recuo = 0;            // cm/s de empurrão
    float Lanca = 0;            // cm/s para cima (0 = não lança)
    float Avanco = 0;           // cm/s de avanço do atacante
    float Velocidade = 0;       // cm/s do projétil
    float Repete = 0;           // s entre tiques (golpe giratório)
    float Congela = 0;          // s de congelamento de acerto (hit stop)
    float Tremor = 0;           // força do tremor de câmera
    bool Derruba = false;
    bool DerrubaNoFim = false;
    bool DosDoisLados = false;
    std::string Proximo;        // chave do próximo golpe da sequência
    std::string Texto;
    std::string Som;
    float PesoIa = 0;           // chance relativa de a IA escolher este golpe de perto (0 = não usa)
    bool Atravessa = false;     // passa pelo grupo: o lutador (avanço) ou o projétil não param no primeiro acertado
    bool Volta = false;         // projétil que vai até a metade do alcance e volta para quem jogou (Bastão Eco)
    std::string Parte;          // onde o golpe pega o corpo: "cabeca", "peito", "barriga", "pernas" ou vazio (PDSCorpo.h)
};

enum class EFaseDoGolpe { Preparo, Ativo, Recuperacao, Terminado };

// Em que fase o golpe está, `Tempo` segundos depois de começar.
EFaseDoGolpe FaseNoTempo(const FGolpe& Golpe, float Tempo);

// Emendar a sequência: só na recuperação de um golpe que ACERTOU. Errar não encadeia:
// é o que faz o combo ser recompensa, não botão apertado.
bool PodeEmendar(const FGolpe& Golpe, float Tempo, bool Acertou);

// O soco apertado um pouco cedo fica guardado e emenda quando a recuperação chega, se o golpe acertou. O tempo é o do
// golpe, que quase para no congelamento de acerto: é ali que o jogador aperta, e o aperto se perdia (PC-03).
constexpr float TempoDoSocoGuardado = 0.15f;   // s antes da recuperação
bool GuardaOSoco(const FGolpe& Golpe, float Tempo);

// O ritmo da montagem do golpe, para o punho chegar quando o dano entra. `InstanteDoAcerto` é a fração (0 a 1) da
// montagem em que o punho está esticado: até ali ela cabe no Inicio da tabela; dali em diante, no resto do Total.
// Fora de (0, 1), ou num golpe sem preparo, o ritmo é um só. `Duracao` é a da montagem, em segundos.
float RitmoDaMontagem(const FGolpe& Golpe, float Duracao, float InstanteDoAcerto, bool AntesDoAcerto);

// Cancelar a recuperação de um golpe que acertou num especial, se houver chi.
// Projétil e giro não se cancelam em especial.
bool PodeCancelarEmEspecial(const FGolpe& Atual, float Tempo, bool Acertou, int ChiDisponivel, const FGolpe& Especial);

// ── Dificuldade ──────────────────────────────────────────────────────────────────────────
// Mexe só em quanto o inimigo aguenta e quanto machuca; a IA é a mesma.
struct FDificuldade
{
    float Vida = 1.f;
    float Dano = 1.f;
    static FDificuldade Facil() { return { 0.7f, 0.65f }; }
    static FDificuldade Normal() { return { 1.f, 1.f }; }
    static FDificuldade Dificil() { return { 1.3f, 1.4f }; }
};

// ── Acerto ───────────────────────────────────────────────────────────────────────────────
enum class ELado { Jogador, Inimigo };

struct FAlvo
{
    ELado Lado = ELado::Inimigo;
    float Vida = 100;
    float VidaMax = 100;
    bool Defendendo = false;
    bool GolpeVemDeFrente = true;   // a defesa só segura o que vem pela frente
    bool NoAr = false;
    bool Armadura = false;          // golpe leve machuca mas não interrompe quem está atacando (o Bruto)
    bool Firme = false;             // golpe leve não faz cambalear nem parado (a elite Couraçada)
    bool Inabalavel = false;        // em pé, nada além da morte o tira do lugar: não cai nem voa (a Fúria)
    bool Atacando = false;
    bool Chefe = false;
};

// Do que é feito o golpe: decide o sangue e o desmembramento (Nucleo/PDSSangue.h).
enum class ENatureza
{
    Pancada,    // soco, chute, bastão, pancada
    Corte,      // lâmina, flecha, shuriken
    Fogo,       // queima em vez de sangrar
};

struct FAcertoEntrada
{
    float Dano = 0;
    float Recuo = 0;
    float Lanca = 0;
    bool Derruba = false;
    bool IgnoraDefesa = false;
    ELado LadoDaOrigem = ELado::Jogador;
    ENatureza Natureza = ENatureza::Pancada;
    bool ComOPe = false;        // chute, investida, joelhada: o golpe arranca perna, não braço
    bool Especial = false;      // poder de chi: mais chance de arrancar
    bool NoChao = false;        // o pisão no caído (Nucleo/PDSPisao.h): resolve com ResolverPisao
    bool NoVao = false;         // caiu no abismo ou na beirada: morto, o corpo cai reto (Nucleo/PDSCorpo.h)
    bool Crava = false;         // no alvo no ar: em vez de subir, desce cravado e quica no chão (Nucleo/PDSQuique.h)
    bool SoQueima = false;      // tira vida sem interromper nem empurrar (Nucleo/PDSBrasa.h)
};

enum class EReacao
{
    Bloqueou,       // defendeu: leva 20%, nunca menos de 1
    Atingido,       // cambaleia
    Lancado,        // jogado para o alto
    Malabarismo,    // já estava no ar e quica de novo: é o que permite emendar golpe no ar
    Derrubado,
    Aguentou,       // armadura: machucou mas seguiu atacando
    Morto,
};

struct FAcertoResultado
{
    float DanoAplicado = 0;
    float VidaRestante = 0;
    EReacao Reacao = EReacao::Atingido;
    float VelocidadeVertical = 0;   // cm/s, para cima (negativa: cravado, para baixo)
    float VelocidadeHorizontal = 0; // cm/s, no sentido do golpe
    bool Forte = false;             // som e efeito de acerto forte
    bool Aparado = false;           // o alvo aparou (Nucleo/PDSAparar.h): não conta como acerto para quem bateu
    bool Cravado = false;           // desceu cravado (VelocidadeVertical negativa): quica ao tocar o chão
};

// Velocidades fixas das reações, em cm/s (protótipo × 2,5).
constexpr float VelocidadeMalabarismoMin = 750.f;
constexpr float VelocidadeDerrubada = 700.f;
constexpr float RecuoBloqueio = 300.f;
constexpr float RecuoArmadura = 100.f;
constexpr float RecuoPadrao = 250.f;
constexpr float RecuoDerrubadaPadrao = 500.f;

FAcertoResultado ResolverAcerto(const FAcertoEntrada& Golpe, const FAlvo& Alvo, const FDificuldade& Dificuldade);

// ── Combo, pontos e chi ──────────────────────────────────────────────────────────────────
struct FCombo
{
    int Contagem = 0;
    float Tempo = 0;            // s até o combo cair
    int Chi = 0;                // 0 a 100
    long long Pontos = 0;
};

constexpr float JanelaDoCombo = 1.6f;
constexpr int ChiPorAcerto = 4;
constexpr int ChiMaximo = 100;

// Registra um acerto do jogador. O chi é dos PUNHOS: projétil e arremesso não enchem
// (`EncheChi` falso), senão o especial se paga sozinho. Devolve os pontos ganhos.
int RegistrarAcerto(FCombo& Combo, float DanoAplicado, bool EncheChi);

// Passa o tempo; o combo zera quando a janela fecha.
void AvancarCombo(FCombo& Combo, float Dt);

// Gasta chi; falso se não há o bastante.
bool GastarChi(FCombo& Combo, int Custo);

// ── Finalização ──────────────────────────────────────────────────────────────────────────
// Ao levantar com pouca vida, o inimigo fica tonto e pode ser finalizado.
bool FicaTontoAoLevantar(float Vida, float VidaMax, bool Chefe);

// Finalizar: o golpe dura isto, o alvo morre no meio dele e quem finaliza fica intocável até o fim.
constexpr float DuracaoDaFinalizacao = 1.4f;
constexpr float MorteNaFinalizacao = 1.0f;
constexpr int PontosBaseDaFinalizacao = 500;

// Pontos da finalização (500 mais o dobro do que o inimigo vale) e o chi cheio de prêmio.
int Finalizou(FCombo& Combo, int PontosDoInimigo);

// ── Agarrão ──────────────────────────────────────────────────────────────────────────────
// Um botão só: no tonto é finalização, em quem dá para segurar é agarrão, no vazio é soco (o botão nunca é "nada").
// Segurando: chute é joelhada, soco ou agarrar de novo arremessa, e o preso se solta sozinho se ninguém faz nada.
struct FAlvoDoAgarrao
{
    bool Existe = false;
    bool NoChao = true;
    bool EmPe = true;           // livre, golpeando, cambaleando, defendendo ou tonto (não caído, não no ar)
    bool Tonto = false;
    bool Chefe = false;
    bool Armadura = false;
};

enum class EAgarrar { Soco, Agarrar, Finalizar };

EAgarrar DecidirAgarrar(const FAlvoDoAgarrao& Alvo);

struct FAgarrao
{
    float Tempo = 0;            // s segurando (cada joelhada devolve um pouco)
    int Joelhadas = 0;
};

constexpr float SoltaSozinhoEm = 2.2f;
constexpr float TempoDevolvidoPelaJoelhada = 0.4f;
// Mudança em relação ao protótipo: lá a joelhada repetia sem fim; aqui a quarta vira arremesso, como manda o gênero.
constexpr int MaximoDeJoelhadas = 3;
constexpr float DistanciaDoAgarrao = 85.f;      // cm entre os dois (34 px)
constexpr float AlcanceDoAgarrao = 135.f;       // cm até onde a mão chega (54 px)
constexpr float AlcanceDaFinalizacao = 185.f;   // cm contra um tonto: segurar para trás afasta o monge antes do botão
inline float AlcanceDaMao(EAgarrar Decisao) { return Decisao == EAgarrar::Finalizar ? AlcanceDaFinalizacao : AlcanceDoAgarrao; }
constexpr float FrenteDoAgarrao = 0.5f;         // e o cosseno até onde ela vai para os lados (60°)

// Se a mão acha quem está num rumo: `Agora` e `Antes` são os cossenos entre ele e o olhar de agora e o de antes de o
// monge virar para onde o jogador puxa (FOlharAntesDaMira). O de antes só vale para o tonto: a finalização de trás se
// pede puxando para longe dele, e o monge vira de costas antes de o botão descer.
bool AMaoAcha(float Agora, float Antes, EAgarrar Decisao);

// Passa o tempo do agarrão. Falso quando o preso se soltou sozinho.
bool AvancarAgarrao(FAgarrao& Agarrao, float Dt);

enum class EJoelhada { Joelhada, Arremesso };

// Apertou chute segurando: joelhada (e o agarrão dura mais um pouco) ou, depois da terceira, arremesso.
EJoelhada PedirJoelhada(FAgarrao& Agarrao);

// O golpe da joelhada: o dano é o da linha "joelhada" do lutador; não empurra nem derruba (o preso fica preso).
FAcertoEntrada AcertoDaJoelhada(const FGolpe& Joelhada);

// Natureza pela coluna Som (lamina, flecha → corte; fogo → fogo) e pelo Projetil (fogo, caveira, flecha, shuriken).
ENatureza NaturezaDoGolpe(const FGolpe& Golpe);
// O golpe da linha da tabela, com natureza, pé e especial já preenchidos (o giro passa Derruba à parte).
FAcertoEntrada AcertoDoGolpe(const FGolpe& Golpe);

// Arremesso: o preso voa para a frente, atropela quem estiver no caminho e se machuca na queda.
// Nada disso enche chi (como o projétil), mas conta no combo de quem arremessou.
constexpr float VelocidadeDoArremesso = 1800.f;     // cm/s para a frente (720 px/s)
constexpr float SubidaDoArremesso = 750.f;          // cm/s para cima (300 px/s)
constexpr float DuracaoDoArremesso = 0.35f;         // s de quem arremessou, parado
constexpr float CongelamentoDoAtropelo = 0.03f;

FAcertoEntrada AcertoDoAtropelo();                  // 10 de dano, derruba
FAcertoEntrada AcertoDaQuedaDoArremesso();          // 12 de dano, não se defende

// ── Fichas de ataque ─────────────────────────────────────────────────────────────────────
// Só alguns inimigos atacam ao mesmo tempo: é o que deixa o cerco justo.
class FFichasDeAtaque
{
public:
    explicit FFichasDeAtaque(int InMaximo = 2) : Maximo(InMaximo) {}
    bool Pedir(int IdInimigo);
    void Devolver(int IdInimigo);
    bool Tem(int IdInimigo) const;
    int EmUso() const { return static_cast<int>(Donos.size()); }
    // Este inimigo conseguiria uma ficha agora (já tem uma ou sobra alguma)?
    bool TemLivre(int IdInimigo) const { return Tem(IdInimigo) || EmUso() < Maximo; }

private:
    int Maximo;
    std::vector<int> Donos;
};

// ── Projétil ─────────────────────────────────────────────────────────────────────────────
// Sopro do Dragão, flecha, estrela, caveira. Sai na hora do "Inicio" do golpe, voa reto para a frente, acerta o
// primeiro alvo válido e some. Some também ao bater em parede, depois de `Vida` segundos ou de `AlcanceMaximo` cm.
// Não enche chi (senão o especial se paga sozinho) e congela só o alvo.
struct FProjetil
{
    float Dano = 0;
    float Recuo = 0;
    bool Derruba = false;
    float Velocidade = 0;           // cm/s
    float Vida = 2.5f;              // s que ainda restam
    float Percorrido = 0;           // cm
    float AlcanceMaximo = 2000.f;   // cm
    float Congela = 0.04f;          // s de congelamento no alvo
    ELado Lado = ELado::Jogador;
    ENatureza Natureza = ENatureza::Pancada;
    bool Especial = false;
    bool Atravessa = false;         // não some no primeiro acerto: acerta cada um uma vez por ida
    bool Volta = false;
    bool Voltando = false;          // já virou e vem de volta
    bool VirouAgora = false;        // virou neste quadro: a ponte aponta para quem jogou e libera acertar de novo
    float TempoVoltando = 0;        // s desde que virou
};

constexpr float VidaDoProjetil = 2.5f;
// Na volta, o projétil segue quem jogou sem o prazo nem o alcance da ida (o dono andou): só este teto, e então a ponte
// o pega sem explosão.
constexpr float VoltaMaximaDoProjetil = 3.0f;   // s
constexpr float CongelamentoDoProjetil = 0.04f;
constexpr bool ProjetilEncheChi = false;

// Cria o projétil de um golpe do tipo projétil. O alcance máximo é o que ele percorre na vida inteira.
FProjetil CriarProjetil(const FGolpe& Golpe, ELado Lado);
// Quanto o tiro do inimigo sobe (ou desce) por cm andado para chegar à altura do alvo: o Gigante solta a pedra acima da cabeça de todos.
constexpr float SubidaDoTiroNoMaximo = 0.7f;       // uns 35 graus
float SubidaDoTiro(float AlturaDaSaida, float AlturaDoAlvo, float Distancia);

// Passa o tempo. Devolve falso quando o projétil acabou (tempo ou distância; na volta, VoltaMaximaDoProjetil).
bool AvancarProjetil(FProjetil& Projetil, float Dt);

// O acerto que o projétil entrega a quem ele atinge.
FAcertoEntrada AcertoDoProjetil(const FProjetil& Projetil);

// ── CSV ──────────────────────────────────────────────────────────────────────────────────
// Leitura comum das tabelas de Data/: separa as linhas (com aspas) e confere o número de colunas.
struct FLinhaCsv
{
    int Numero = 0;                     // linha no arquivo, para a mensagem de erro
    std::vector<std::string> Campos;
};

std::vector<FLinhaCsv> LerCsv(const std::string& Csv, std::vector<std::string>& Cabecalho, std::vector<std::string>& Erros);
bool LerNumeroDoCsv(const std::string& Texto, float& Saida);
bool LerBooleanoDoCsv(const std::string& Texto, bool& Saida);

// ── Tabela de golpes ─────────────────────────────────────────────────────────────────────
// Lê Data/Golpes.csv. Linhas com erro não entram; a mensagem vai para `Erros`.
std::vector<FGolpe> LerGolpes(const std::string& Csv, std::vector<std::string>& Erros);

// Confere a tabela inteira: tempos coerentes, sequências que existem, especiais com custo.
std::vector<std::string> ConferirGolpes(const std::vector<FGolpe>& Golpes);

const FGolpe* AcharGolpe(const std::vector<FGolpe>& Golpes, const std::string& Chave);

// ── Tabela de lutadores ──────────────────────────────────────────────────────────────────
// Como o inimigo pensa (Data/Lutadores.csv, colunas Ia*). Distâncias em cm, já na escala do lutador.
struct FPerfilIa
{
    float Alcance = 0;          // perto o bastante para atacar
    float Agressividade = 0;    // chance de atacar quando está perto (senão pausa)
    float Defende = 0;          // chance por quadro do protótipo de defender o golpe que começa perto (ver PDSIa.h)
    float PausaMin = 0;         // s de pausa entre ataques
    float PausaMax = 0;
    float Investe = 0;          // investida de meia distância (por segundo, mais ou menos)
    float Arremessa = 0;        // arremesso de longe (por segundo, mais ou menos)
    float DistanciaMin = 0;     // atirador: faixa de distância que ele mantém (0 = luta de perto)
    float DistanciaMax = 0;
    float Espera = 0;           // sem ficha de ataque, a que distância espera (0 = no alcance do golpe, colado no alvo)
    int Teleporta = 0;          // chefe: some depois de tantos golpes levados e volta atrás de quem bateu (0 = não)
    bool Invoca = false;        // chefe: chama ajuda a cada terço de vida perdido
    float Escala = 1;           // tamanho do lutador (o teleporte e a invocação se afastam em proporção)
};

struct FLutador
{
    std::string Id;
    std::string Nome;
    std::string Titulo;
    ELado Lado = ELado::Inimigo;
    float Vida = 100;
    float Velocidade = 0;       // cm/s andando
    float Corrida = 0;          // cm/s correndo (só heróis)
    float Escala = 1;
    int Pontos = 0;
    bool Chefe = false;
    bool Armadura = false;
    int Teleporta = 0;          // chefe: some depois de tantos golpes seguidos levados
    bool Invoca = false;
    std::string Arma;
    FPerfilIa Ia;
};

// Lê Data/Lutadores.csv. O alcance e a faixa de distância da IA saem multiplicados pela escala do lutador.
std::vector<FLutador> LerLutadores(const std::string& Csv, std::vector<std::string>& Erros);

const FLutador* AcharLutador(const std::vector<FLutador>& Lutadores, const std::string& Id);

} // namespace Regras
} // namespace PDS
