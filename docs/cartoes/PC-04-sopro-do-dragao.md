# PC-04: o Sopro do Dragão

**Objetivo:** o especial do Long parecer e pesar de verdade. Uma bola de fogo que sai da mão, ilumina o pátio,
esquenta o ar e estoura no Sombra, derrubando.
**O que o Felipe vê:** um vídeo de 20 a 30 s: o Long junta o chi, solta o Sopro, a luz do fogo corre pelas pedras,
o boneco cai. Um trecho em câmera lenta no disparo e outro no impacto.
**Teto de tempo:** 4 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-03 fechado (Long com montagens e o boneco de treino).

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- `APDSProjetil`: esfera de acerto, movimento sem gravidade, Niagara (`Efeito`), luz pontual que tremeluz
  (`IntensidadeDaLuz`, `Tremeluzir`), `EfeitoDeImpacto`, `SomDeDisparo`, `SomDeImpacto`. Vive 2,5 s, acerta o
  primeiro inimigo, explode em parede.
- Regras no núcleo (testadas): o projétil não enche chi, congela 0,04 s, defesa só pela frente (do lado de onde o
  fogo vem), derruba conforme a tabela. O Sopro: 22 de dano, 30 de chi, 1600 cm/s, alcance de 40 m.
- `UPDSComponenteCombate`: dispara no início da fase ativa do especial. Campos novos: `Projeteis` (chave = coluna
  `Projetil` da tabela, `fogo` para o Sopro), `OssoDoProjetil` (soquete da mão), `SaidaDoProjetil` (se não houver
  soquete) e `bChiInfinito` (para ensaiar sem encher o chi; desligar antes do vídeo).
- Módulo novo no `Build.cs`: `Niagara`. Compilar com o editor fechado.

## Mudou depois
- Revisão de 16/12/2026: o tiro leva o multiplicador de dano (inimigo elite, chefe na fúria, Punho de Pedra) como o
  golpe de perto; quem está no passo da esquiva deixa o tiro passar; o acerto do Sopro conta como especial no
  estilo; só o golpe que soltou o tiro libera emendar; a luz nasce sem sombra (`bLuzComSombra`) e
  `IntensidadeDaLuz` 0 a apaga; o tiro para em peça móvel que bloqueia (portão), como na parede.

## Regras
- Efeitos e sons só grátis: modelos do Niagara que vêm com a Unreal, pacotes grátis do Fab, sons gravados grátis
  (pacotes da Sonniss da GDC). Linha em `docs/licencas.csv` para cada um. Nada pago sem o Felipe aprovar em reais.
- Fogo nosso: nada de cópia de bola de fogo de outro jogo (forma, cor e nome). O Sopro é fogo de dragão: chama
  alaranjada com miolo claro, fumaça e brasas, sem caveira, sem símbolo.
- Assets no repositório de arte (`Content/`), nunca no público.

## Passos
1. Compilar `PunhosDeShaolinEditor` com o editor fechado. Erros: consertar, anotar no diário e acrescentar a
   regra ao conferidor.
2. `NS_SoproDoDragao` em `Content/PunhosDeShaolin/Efeitos/`: chama em fluxo com miolo quente, fumaça, brasas
   soltando para trás e distorção de calor. Partir de um modelo do Niagara ou de um pacote grátis do Fab.
3. `NS_SoproImpacto`: estouro curto, brasas caindo, marca de queimado no chão (decal) que some em 5 s.
4. `BP_SoproDoDragao` (filho de `APDSProjetil`): `Efeito` = `NS_SoproDoDragao`, `EfeitoDeImpacto` =
   `NS_SoproImpacto`, sons de disparo e impacto, luz com sombra (`bLuzComSombra`; se os 60 fps com 3 Sopros não
   fecharem, desligar e anotar).
5. No `BP_Long`: em Combate, `Projeteis` com `fogo` → `BP_SoproDoDragao`; `OssoDoProjetil` = um soquete na palma
   da mão direita; `Montagens` com `especial` (`AM_Long_Sopro`, empurrar as duas mãos para a frente, do Mixamo).
6. Carga: no `AoIniciarGolpe` do especial, um brilho curto nas mãos (Niagara pequeno) e um som de respiração.
7. Jogar com `bMostrarAcerto` e conferir:
   - sem 30 de chi o especial não sai; saindo, o chi cai 30;
   - o boneco cai (derruba) e não dá para acertá-lo caído;
   - o boneco que defende de frente leva 4; de costas leva 22;
   - de raspão (o fogo passando rente ao lado do boneco que defende de frente) a defesa segura e ele vai para trás,
     não de lado; se falhar, anotar no diário (a nuvem passa a usar a direção do voo);
   - acertar com o Sopro não enche o chi, mas conta no combo;
   - o especial cancela o fim de um soco que acertou;
   - a luz do fogo pinta o chão e as paredes (Lumen) e não pisca feio;
   - 60 fps com 3 Sopros na tela.
8. Ajustar velocidade, vida e dano na tabela até ficar gostoso. Anotar cada valor mudado (antes e depois).
9. Gravar o vídeo (1920×1080, 60 fps) em `docs/img/pc-04/sopro-do-dragao.mp4`, com `slomo 0.25` no disparo e
   no impacto.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 7 passam, jogando.
- Vídeo, linhas em `docs/licencas.csv` e diário com os valores ajustados.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Diário
(o PC escreve aqui)
