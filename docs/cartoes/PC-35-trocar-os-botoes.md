# PC-35: trocar os botões

**Objetivo:** cada jogador pode pôr soco, chute, especial, defender, pular, agarrar e fúria em outros botões, no
controle, no teclado e nos dois lados do teclado dividido. Andar, o direcional e a pausa ficam fixos. É pedido
comum de quem joga no PC e item de acessibilidade.
**O que o Felipe vê:** vídeo de 30 s: na tela de opções, o soco vai do X para o A do controle (o pulo vai junto para
o X, sozinho); volta ao jogo e o monge soca com o A.
**Teto de tempo:** 2 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-09 (menu e opções) e PC-10 (quatro na mesma tela, teclado dividido) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSControles.*`: a troca, a permuta com o botão que tinha a tecla, as teclas que não servem (do
  tipo errado, andar, direcional, pausa, mouse) e o teclado dividido sem invadir o outro lado. Progresso em
  `tecla.<perfil>.<botão>`. 2640 conferências.
- `UPDSInstanciaDoJogo`: `TrocarTecla(Perfil, Botao, FKey)` devolve o resultado (`Trocou`, `Permutou`, `Igual`,
  `NaoServe`, `DoOutroLado`); `GetTecla`, `TeclasMudadas`, `VoltarTeclasAoPadrao`, evento `AoMudarTeclas`.
- `APDSLutador::LigarMapas` lê o padrão de cada perfil nos assets e liga uma cópia do mapa com as teclas trocadas.
  Usa `UInputMappingContext::GetMappings`, `UnmapKey` e `MapKey`: se a 5.8 tiver mudado esses nomes, trocar pelo
  equivalente e anotar no diário.
- Revisão de 16/12/2026, já no código:
  - a troca recusa (`NaoServe`) as teclas de outra ação da luta no mesmo mapa (o soco no T também provocava) e o M
    (mudo); no teclado dividido, a tecla fixa do outro lado é `DoOutroLado` (o WASD pegava o T de provocar das
    setas). As ações da pausa ("Trigger when Paused") não ocupam: confirmar na pausa é o pulo;
  - o gatilho analógico do mapa (`Gamepad_RightTriggerAxis`) conta como o botão do gatilho: pôr o soco no RT
    permuta com o especial, em vez de deixar o RT com dois botões;
  - escolher a mesma tecla devolve `Igual` sem marcar o perfil como mudado ("Voltar ao padrão" não acende à toa);
  - o botão que ficou no padrão mantém todas as ligações do asset (LeftShift e RightShift, o eixo do gatilho): só
    os botões trocados mudam na cópia do mapa, que não leva mais a marca "Standalone" do asset (a cópia prendia o
    mundo do Play no editor);
  - `GetPerfilDoJogador(Jogador)` diz a coluna em uso (o jogador sozinho sem controle joga com o perfil das setas
    quando o arranjo é o dividido); o `AoMudarTeclas` sai também quando o teclado passa a dividido ou deixa de ser.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
   Na Blueprint da instância do jogo, pôr em `LutadorDasTeclasPadrao` o Blueprint do monge (o que tem os mapas de
   controle): é dele que saem as teclas padrão já no menu principal. Vazio, a troca devolve `NaoServe` até a
   primeira luta. Se algum botão usa gatilho por ligação (segurar, tocar), conferir que ele continua igual depois
   de trocado.
2. `WBP_Opcoes`, aba Controles: um seletor por perfil (Controle, Teclado, Setas, WASD) e, para cada um dos sete
   botões, um `InputKeySelector` que mostra `GetTecla` e chama `TrocarTecla`. Mensagem curta para `NaoServe` ("Essa
   tecla não pode ser usada") e `DoOutroLado` ("Essa tecla é do outro jogador"). Botão "Voltar ao padrão".
   Abrir (ou marcar) a coluna de `GetPerfilDoJogador`.
   - `InputKeySelector`: `bAllowGamepadKeys` só na coluna do controle; conferir as `EscapeKeys`.
   - Enhanced Input: deixar "Enable User Settings" desligado (os dois jeitos de trocar brigariam).
   - Dicas, legendas e tela de carregamento: redesenhar no `AoMudarTeclas` (uma troca na pausa deixava a dica na
     tela com a tecla antiga).
   - Cena final (`AoBotaoDaCena`): `TrocarMarcasDeBotao("{soco}"…, índice do dono)`, não `GetTecla`, que não sabe o
     perfil de cada jogador. O "Aperte J" do WASD na escolha: `TrocarMarcasDeBotao("{soco}", 1)`.
3. Conferir jogando:
   - trocar o soco do controle para o A: o pulo vai para o X; os dois funcionam na luta;
   - trocar no teclado dividido: as setas não pegam tecla do WASD;
   - o direcional, o andar e o Start não trocam; o T (provocar) e o M (mudo) dão "Essa tecla não pode ser usada";
   - soco no RT do controle: o especial vai para o X, e o RT só soca;
   - fechar e abrir o jogo: as teclas continuam; "Voltar ao padrão" volta;
   - com 4 controles, a troca vale para todos os controles (o perfil é do tipo de controle, não do jogador).
4. Vídeo (1920×1080, 60 fps) em `docs/img/pc-35/botoes.mp4`.

## Regras
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 3 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)
