// PUNHOS DE SHAOLIN — tipos que a Unreal e o Blueprint enxergam. Espelham os do núcleo (Nucleo/PDSRegras.h).
#pragma once

#include "CoreMinimal.h"
#include "PDSTipos.generated.h"

UENUM(BlueprintType)
enum class EPDSLado : uint8
{
    Jogador,
    Inimigo,
};

UENUM(BlueprintType)
enum class EPDSEstado : uint8
{
    Livre,          // pode andar e atacar
    Atacando,
    Defendendo,
    Atingido,       // cambaleando
    Lancado,        // no ar depois de um golpe
    Caido,
    Levantando,
    Tonto,          // pode ser finalizado
    Morto,
    Agarrando,      // segurando alguém pela frente
    Agarrado,       // preso, sem agir
    Arremessando,   // acabou de jogar o preso
    Arremessado,    // voando, atropela quem estiver no caminho
    Finalizando,    // intocável até o fim da finalização
    Finalizado,     // morre no meio da finalização
    Esquivando,     // o passo da esquiva (invulnerável no meio)
    Provocando,     // parado chamando os inimigos (Nucleo/PDSProvocacao.h): não age nem defende
};

UENUM(BlueprintType)
enum class EPDSReacao : uint8
{
    Bloqueou,
    Atingido,
    Lancado,
    Malabarismo,
    Derrubado,
    Aguentou,
    Morto,
};

// ScriptName: no Python, EPDSItem e APDSItem viravam os dois "PDSItem" (aviso visto no PC-01).
UENUM(BlueprintType, meta = (ScriptName = "PDSTipoDeItem"))
enum class EPDSItem : uint8
{
    Cha,            // cura 35
    Pergaminho,     // enche 60 de chi
};

// Os anúncios na tela e os clarões (Nucleo/PDSAnuncios.h; mesma ordem do EAnuncio e do EClarao).
UENUM(BlueprintType)
enum class EPDSAnuncio : uint8
{
    Golpe,
    Especial,
    Combo,
    Arremesso,
    Finalizacao,
    Finalize,
    Invocacao,
    ChefeDerrotado,
    CaminhoLivre,
    Estilo,
};

UENUM(BlueprintType)
enum class EPDSClarao : uint8
{
    AcertoForte,
    Finalizacao,
    MorteFinalizada,
    FaseConcluida,
};

// O que o vaso quebrável guarda (Nucleo/PDSVasos.h; mesma ordem do EConteudoDoVaso).
UENUM(BlueprintType)
enum class EPDSConteudoDoVaso : uint8
{
    Nada,
    Cha,
    Pergaminho,
    Sorteado,       // chá se alguém precisa de vida, senão pergaminho
};

UENUM(BlueprintType)
enum class EPDSDificuldade : uint8
{
    Facil,
    Normal,
    Dificil,
};

// Opções do menu principal (PDS::Regras::EItemDoMenu).
UENUM(BlueprintType)
enum class EPDSItemDoMenu : uint8
{
    NovoJogo,
    Continuar,
    Opcoes,
    Sair,
    EscolherFase,
    Sobrevivencia,
    DesafioDoDia,
    DesafioDosQuatro,
    Conquistas,
    Bestiario,
    Estatisticas,
    Creditos,
    SalaDeTreino,
    Placar,         // o placar local (PC-37)
    Trajes,         // a galeria de trajes (PC-36)
};

// As cores dos jogadores (PDS::Regras::EPaletaDosJogadores): a padrão ou a que separa as quatro para daltonismo.
UENUM(BlueprintType)
enum class EPDSPaletaDosJogadores : uint8
{
    Padrao,
    Daltonismo,
};

// A forma de cada jogador no marcador e na faixa: a cor nunca é a única pista.
UENUM(BlueprintType)
enum class EPDSFormaDoJogador : uint8
{
    Circulo,
    Triangulo,
    Quadrado,
    Losango,
};

UENUM(BlueprintType)
enum class EPDSQualidade : uint8
{
    Alta,
    Media,
};

// As opções guardadas no salvo da plataforma (PC-72), do jeito que a tela de opções lê e devolve.
USTRUCT(BlueprintType)
struct FPDSOpcoes
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Opções", meta = (ClampMin = "0", ClampMax = "1"))
    float Musica = 0.7f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Opções", meta = (ClampMin = "0", ClampMax = "1"))
    float Efeitos = 0.8f;

    // Tremor de câmera nos golpes (há quem passe mal).
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Opções")
    bool bTremor = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Opções")
    bool bTelaCheia = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Opções")
    EPDSQualidade Qualidade = EPDSQualidade::Alta;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Opções")
    bool bSangue = true;

    // As dicas que ensinam jogando (Data/Dicas.csv).
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Opções")
    bool bDicas = true;

    // ── Acessibilidade ──
    // Escala das legendas, dicas e menus (0,8 a 1,6).
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Opções|Acessibilidade", meta = (ClampMin = "0.8", ClampMax = "1.6"))
    float TamanhoDoTexto = 1.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Opções|Acessibilidade")
    EPDSPaletaDosJogadores Paleta = EPDSPaletaDosJogadores::Padrao;

    // Clarões fortes na tela (finalização, poder, raio); desligado, ficam suaves.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Opções|Acessibilidade")
    bool bClaroes = true;

    // Câmera lenta da esquiva perfeita e da finalização.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Opções|Acessibilidade")
    bool bCameraLenta = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Opções|Acessibilidade", meta = (ClampMin = "0", ClampMax = "1"))
    float Vibracao = 1.f;

    // O som de fora da tela vira texto no canto (Nucleo/PDSLegendasDeSom.h). Desligado por padrão.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Opções|Acessibilidade")
    bool bLegendasDeSom = false;
};

// Parte do corpo que o desmembramento arranca (PDS::Regras::EParte).
UENUM(BlueprintType)
enum class EPDSParte : uint8
{
    Nenhuma,
    Cabeca,
    BracoEsquerdo,
    BracoDireito,
    PernaEsquerda,
    PernaDireita,
};

// De que é feito o corpo (PDS::Regras::ECorpo): carne sangra; pedra solta lascas e nunca perde parte; sombra solta
// fumaça.
UENUM(BlueprintType)
enum class EPDSCorpo : uint8
{
    Carne,
    Pedra,
    Sombra,
};

// A etapa da luta de um chefe (PDS::Regras::EEtapaDoChefe), para a animação e a interface.
UENUM(BlueprintType)
enum class EPDSEtapaDoChefe : uint8
{
    Normal,
    Gritando,
    Furia,
    Transformando,
    Protegido,
    Fugindo,
    Rendido,
    Vencido,
};

// Os dois finais (roteiro): poupou pelo menos tanto quanto finalizou, ou finalizou mais.
UENUM(BlueprintType)
enum class EPDSFinal : uint8
{
    Disciplina,
    Raiva,
};

// A nota de estilo (Nucleo/PDSEstilo.h), ao lado da barra de vida.
UENUM(BlueprintType)
enum class EPDSNotaDeEstilo : uint8
{
    Novico,
    Discipulo,
    Monge,
    Mestre,
    Dragao,
};

// O papel de um botão do monge com a história (cena, resultado, santuário) na tela. Só o santuário distingue:
// soco ou pulo confirma (compra), agarrar segue ou volta atrás, o direcional escolhe.
UENUM(BlueprintType)
enum class EPDSToqueNaHistoria : uint8
{
    Qualquer,
    Confirmar,
    SeguirOuVoltar,
    Direcional,
    Andar,          // peteleco no analógico de andar: só o santuário usa (escolhe, como o direcional)
};

// Os botões da cena final do chefe (Nucleo/PDSGolpeFinal.h): o que acende sobre o monge.
UENUM(BlueprintType)
enum class EPDSBotaoDoFim : uint8
{
    Soco,
    Chute,
    Agarrar,
    Defesa,
    Poder,
};

// O menu da pausa (Nucleo/PDSPausa.h).
UENUM(BlueprintType)
enum class EPDSItemDaPausa : uint8
{
    Continuar,
    Opcoes,
    ModoFoto,
    RecomecarFase,
    VoltarAoMenu,
    ModoAprendiz,   // liga e desliga o Aprendiz do dono da pausa (aparece entre Opções e Modo foto)
};

// O painel do modo foto (Nucleo/PDSModoFoto.h; mesma ordem do EAjusteDaFoto e do EFiltroDaFoto).
UENUM(BlueprintType)
enum class EPDSAjusteDaFoto : uint8
{
    CampoDeVisao,
    Desfoque,
    Foco,
    Filtro,
    Vinheta,
    Rolagem,
    Recentrar,
};

UENUM(BlueprintType)
enum class EPDSFiltroDaFoto : uint8
{
    Natural,
    PretoEBranco,
    Sepia,
    Nanquim,
    Entardecer,
    Inverno,
};

// A ficha de um monge na tela de resultado (PDS::Regras::FFichaDaFase).
USTRUCT(BlueprintType)
struct FPDSFichaDaFase
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Resultado")
    int32 Jogador = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Resultado")
    int64 Pontos = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Resultado")
    int32 Inimigos = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Resultado")
    int32 Finalizacoes = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Resultado")
    int32 MaiorCombo = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Resultado")
    EPDSNotaDeEstilo NotaMaxima = EPDSNotaDeEstilo::Novico;

    UPROPERTY(BlueprintReadOnly, Category = "Resultado")
    float DanoLevado = 0.f;

    UPROPERTY(BlueprintReadOnly, Category = "Resultado")
    int32 Quedas = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Resultado")
    int32 Levantou = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Resultado")
    int32 EsquivasPerfeitas = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Resultado")
    int32 Armadilhas = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Resultado")
    int32 Duplas = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Resultado")
    int32 Aparos = 0;

    // Os pontos de estilo pagos no fim da fase (já somados em Pontos): a linha "Estilo +N" da tela de resultado.
    UPROPERTY(BlueprintReadOnly, Category = "Resultado")
    int64 BonusDeEstilo = 0;
};

// Um destaque dado na tela de resultado (Data/Destaques.csv).
USTRUCT(BlueprintType)
struct FPDSDestaque
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Resultado")
    int32 Jogador = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Resultado")
    FName Id;

    UPROPERTY(BlueprintReadOnly, Category = "Resultado")
    FText Nome;

    UPROPERTY(BlueprintReadOnly, Category = "Resultado")
    FText Descricao;

    UPROPERTY(BlueprintReadOnly, Category = "Resultado")
    float Valor = 0.f;
};

// A medalha do tempo de uma fase (Nucleo/PDSMedalhas.h), na ordem do núcleo.
UENUM(BlueprintType)
enum class EPDSMedalha : uint8
{
    Nenhuma,
    Bronze,
    Prata,
    Ouro,
};

// Trocar os botões (Nucleo/PDSControles.h), na ordem do núcleo.
UENUM(BlueprintType)
enum class EPDSBotaoDoJogo : uint8
{
    Soco,
    Chute,
    Especial,
    Defender,
    Pular,
    Agarrar,
    Furia,
};

// O desenho dos botões nas dicas e nas opções (Nucleo/PDSDesenhosDeBotao.h), na ordem do núcleo.
UENUM(BlueprintType)
enum class EPDSFamiliaDeBotoes : uint8
{
    Teclado,
    Xbox,
    PlayStation,
    Nintendo,
};

UENUM(BlueprintType)
enum class EPDSPerfilDeTeclas : uint8
{
    Controle,
    Teclado,
    Setas,      // teclado dividido, jogador 1
    Wasd,       // teclado dividido, jogador 2
};

UENUM(BlueprintType)
enum class EPDSResultadoDaTroca : uint8
{
    Trocou,
    Permutou,       // o botão que tinha a tecla ficou com a antiga
    Igual,
    NaoServe,       // tecla do tipo errado ou das que não trocam (andar, direcional, pausa)
    DoOutroLado,    // teclado dividido: a tecla é do outro jogador
};

// Um traje de monge para a escolha e a galeria (Nucleo/PDSTrajes.h). Trancado por conquista oculta: nome, descrição
// e como liberar saem "???".
USTRUCT(BlueprintType)
struct FPDSTraje
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Trajes")
    FName Id;

    UPROPERTY(BlueprintReadOnly, Category = "Trajes")
    FText Nome;

    UPROPERTY(BlueprintReadOnly, Category = "Trajes")
    FText Descricao;

    UPROPERTY(BlueprintReadOnly, Category = "Trajes")
    bool bLiberado = false;

    // A conquista que libera, com o que fazer ("Cem Sombras: Derrote 100 inimigos"); vazio no padrão.
    UPROPERTY(BlueprintReadOnly, Category = "Trajes")
    FText ComoLiberar;
};

// O placar local (Nucleo/PDSPlacar.h), na ordem do núcleo.
UENUM(BlueprintType)
enum class EPDSModoDoPlacar : uint8
{
    Historia,
    Sobrevivencia,
};

// O que a escolha dos monges abre no lugar da história (EscolherParaArena): os modos da arena L_Sobrevivencia e a
// Sala de Treino (a fase 0, com os monges escolhidos).
UENUM(BlueprintType)
enum class EPDSArena : uint8
{
    Nenhuma,
    Sobrevivencia,
    DesafioDoDia,
    DesafioDosQuatro,
    SalaDeTreino,
};

USTRUCT(BlueprintType)
struct FPDSLinhaDoPlacar
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Placar")
    FString Iniciais;

    UPROPERTY(BlueprintReadOnly, Category = "Placar")
    int64 Pontos = 0;

    // Fases vencidas (história; 4 é o jogo zerado) ou ondas vencidas (Sobrevivência).
    UPROPERTY(BlueprintReadOnly, Category = "Placar")
    int32 Alcance = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Placar")
    int32 Jogadores = 1;

    // Os monges de quem jogou, na ordem dos jogadores ("long", "shen").
    UPROPERTY(BlueprintReadOnly, Category = "Placar")
    TArray<FName> Monges;
};

// Uma fase da história na tela de escolher fase (Nucleo/PDSEscolherFase.h).
USTRUCT(BlueprintType)
struct FPDSFaseParaEscolher
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Escolher fase")
    int32 Numero = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Escolher fase")
    FText Nome;

    UPROPERTY(BlueprintReadOnly, Category = "Escolher fase")
    bool bLiberada = false;

    UPROPERTY(BlueprintReadOnly, Category = "Escolher fase")
    EPDSMedalha Medalha = EPDSMedalha::Nenhuma;

    // Segundos; 0 = nunca concluída.
    UPROPERTY(BlueprintReadOnly, Category = "Escolher fase")
    float MelhorTempo = 0.f;
};

// Um modificador do desafio do dia (Nucleo/PDSDesafioDoDia.h), para a tela que anuncia o dia.
USTRUCT(BlueprintType)
struct FPDSModificador
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Desafio do dia")
    FName Id;

    UPROPERTY(BlueprintReadOnly, Category = "Desafio do dia")
    FText Nome;

    UPROPERTY(BlueprintReadOnly, Category = "Desafio do dia")
    FText Descricao;
};

// Uma linha da tela de estatísticas (Nucleo/PDSEstatisticas.h), com o valor já em texto.
USTRUCT(BlueprintType)
struct FPDSLinhaDeEstatistica
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Estatísticas")
    FText Grupo;

    UPROPERTY(BlueprintReadOnly, Category = "Estatísticas")
    FText Rotulo;

    UPROPERTY(BlueprintReadOnly, Category = "Estatísticas")
    FText Valor;
};

// Uma linha dos créditos (Nucleo/PDSCreditos.h): título de seção ou nome com o papel.
USTRUCT(BlueprintType)
struct FPDSItemDosCreditos
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Créditos")
    bool bSecao = false;

    UPROPERTY(BlueprintReadOnly, Category = "Créditos")
    FText Texto;

    UPROPERTY(BlueprintReadOnly, Category = "Créditos")
    FText Papel;

    // Altura da linha na lista (px), a mesma que a rolagem usa.
    UPROPERTY(BlueprintReadOnly, Category = "Créditos")
    float Altura = 0.f;
};

// O bestiário (Nucleo/PDSBestiario.h), na ordem do núcleo.
UENUM(BlueprintType)
enum class EPDSEstadoDaFicha : uint8
{
    Escondida,      // silhueta e "???"
    Revelada,
    ComDica,
};

// Uma ficha do bestiário para a tela. Escondida, o nome, a descrição e a dica vêm vazios.
USTRUCT(BlueprintType)
struct FPDSFichaDoBestiario
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Bestiário")
    FName Id;

    UPROPERTY(BlueprintReadOnly, Category = "Bestiário")
    EPDSEstadoDaFicha Estado = EPDSEstadoDaFicha::Escondida;

    UPROPERTY(BlueprintReadOnly, Category = "Bestiário")
    FText Nome;

    UPROPERTY(BlueprintReadOnly, Category = "Bestiário")
    FText Descricao;

    UPROPERTY(BlueprintReadOnly, Category = "Bestiário")
    FText Dica;

    UPROPERTY(BlueprintReadOnly, Category = "Bestiário")
    int64 Derrotas = 0;

    // Quantas derrotas faltam para a dica (0 quando já apareceu).
    UPROPERTY(BlueprintReadOnly, Category = "Bestiário")
    int32 FaltamParaDica = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Bestiário")
    bool bChefe = false;
};

// A lista de golpes da pausa (Nucleo/PDSListaDeGolpes.h), na ordem do núcleo.
UENUM(BlueprintType)
enum class EPDSGrupoDaLista : uint8
{
    Basicos,
    Agarrao,
    Poderes,
    Finalizacoes,
    Juntos,
};

// Um passo do comando: as peças que se apertam juntas (soco, frente, especial, segurar...). A interface troca cada
// peça pelo ícone do botão do perfil do jogador.
USTRUCT(BlueprintType)
struct FPDSPassoDoComando
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Lista de golpes")
    TArray<FName> Pecas;
};

USTRUCT(BlueprintType)
struct FPDSGolpeDaLista
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Lista de golpes")
    EPDSGrupoDaLista Grupo = EPDSGrupoDaLista::Basicos;

    UPROPERTY(BlueprintReadOnly, Category = "Lista de golpes")
    FText Nome;

    // Vazio no ataque em dupla (não tem botão).
    UPROPERTY(BlueprintReadOnly, Category = "Lista de golpes")
    TArray<FPDSPassoDoComando> Passos;

    // O comando já em texto rico, com o desenho dos botões do aparelho do jogador dono deste monge (PC-76; o mesmo
    // das dicas: <img id="..."/> e <tecla>..</>). Para um URichTextBlock com DT_DesenhosDeBotao.
    UPROPERTY(BlueprintReadOnly, Category = "Lista de golpes")
    FText ComandoNoAparelho;

    UPROPERTY(BlueprintReadOnly, Category = "Lista de golpes")
    FText Descricao;

    UPROPERTY(BlueprintReadOnly, Category = "Lista de golpes")
    bool bLiberado = true;

    // Poderes: o capítulo (fase) que libera; a tela mostra "capítulo N" no cadeado.
    UPROPERTY(BlueprintReadOnly, Category = "Lista de golpes")
    int32 Capitulo = 1;
};

// Um aviso de golpe pelas costas (Nucleo/PDSAvisoDeGolpe.h): a marca no chão em volta do monge.
USTRUCT(BlueprintType)
struct FPDSAvisoDeGolpe
{
    GENERATED_BODY()

    // Graus na tela: 0 para cima, 90 para a direita, -90 para a esquerda, 180 para baixo.
    UPROPERTY(BlueprintReadOnly, Category = "Aviso de golpe")
    float Angulo = 0.f;

    // 0 começou a preparar, 1 é a hora do acerto (a marca enche).
    UPROPERTY(BlueprintReadOnly, Category = "Aviso de golpe")
    float Urgencia = 0.f;

    // Para onde aponta no mundo (do monge para o inimigo, no chão), para a marca no chão.
    UPROPERTY(BlueprintReadOnly, Category = "Aviso de golpe")
    FVector Direcao = FVector::ForwardVector;
};

// Uma relíquia escondida para a aba "Relíquias" do bestiário (Nucleo/PDSReliquias.h). Sem achar, nome e texto vêm
// vazios ("???" na tela).
USTRUCT(BlueprintType)
struct FPDSFichaDaReliquia
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Relíquias")
    FName Id;

    UPROPERTY(BlueprintReadOnly, Category = "Relíquias")
    int32 Fase = 1;

    UPROPERTY(BlueprintReadOnly, Category = "Relíquias")
    bool bAchada = false;

    UPROPERTY(BlueprintReadOnly, Category = "Relíquias")
    FText Nome;

    UPROPERTY(BlueprintReadOnly, Category = "Relíquias")
    FText Texto;
};

// De que lado da tela veio o som legendado (PDS::Regras::ELadoDoSom).
UENUM(BlueprintType)
enum class EPDSLadoDoSom : uint8
{
    Centro,
    Esquerda,
    Direita,
};

// Uma linha das legendas de som, pronta para a tela ("◀ [passos se aproximando] ×2").
USTRUCT(BlueprintType)
struct FPDSLinhaDeLegenda
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Legendas de som")
    FText Texto;

    UPROPERTY(BlueprintReadOnly, Category = "Legendas de som")
    EPDSLadoDoSom Lado = EPDSLadoDoSom::Centro;

    // 3 é perigo (chefe, companheiro caído): a tela pode pintar de outra cor.
    UPROPERTY(BlueprintReadOnly, Category = "Legendas de som")
    int32 Prioridade = 1;
};
