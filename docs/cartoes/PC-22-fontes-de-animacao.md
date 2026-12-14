# PC-22: as fontes de animação lado a lado

**Objetivo:** decidir de onde vêm as animações de destaque vendo, não lendo. Os mesmos golpes do Long, de duas
ou três fontes grátis, no mesmo personagem, na mesma câmera, em câmera lenta. É uma das três perguntas do portão
do canto bonito (`docs/plano-de-producao.md`, etapa 1): "qual fonte de animação?". As fontes e o que cada uma
custa estão em `docs/inventario-de-producao.md`, seções 2 e 6.
**O que o Felipe vê:** um vídeo de 60 a 90 s com o Long fazendo a sequência de socos e o chute, cada golpe três
vezes seguidas, uma por fonte, com o nome da fonte na tela, em velocidade normal e a 25%. E uma tabela com as
horas gastas e uma nota para cada fonte.
**Teto de tempo:** 4 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-02 (o Long em MetaHuman) e PC-03 (as montagens dos socos e o boneco de treino) fechados. O
PC-06 ajuda (o golpe da finalização provisória entra como terceiro golpe), mas não é obrigatório.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Nada de C++ novo. Os tempos de cada golpe (preparo, acerto, fim) estão em `Data/Golpes.csv` e em
  `docs/animacoes-do-jogo.md`; a montagem de cada fonte tem de bater com eles (o acerto no quadro certo).

## Passos
1. **Golpes:** `long.soco1`, `long.soco2` e `long.soco3` (a sequência, em seguida) e `long.chute`. Se o PC-06
   fechou, também o lado do Long da finalização provisória.
2. **Fonte A, Mixamo** (grátis, conta gratuita da Adobe): os clipes mais próximos de cada golpe, redirecionados
   para o esqueleto do Long pelo IK Retargeter.
3. **Fonte B, o que já é grátis na Unreal:** Game Animation Sample e os pacotes grátis da Fab com luta. Se não
   houver um golpe parecido, anotar que falta (é um resultado).
4. **Fonte C, captura por vídeo com IA** (Rokoko Vision, QuickMagic ou Move.ai), **só no plano grátis**:
   - quem grava é alguém com prática de arte marcial que a central combinar; uma câmera de celular, fundo limpo,
     corpo inteiro no quadro;
   - **só vídeo nosso**: vídeo da internet tem dono e não serve, nem para testar;
   - se a ferramenta pedir cartão ou pagamento para exportar, para nela e anota no diário o plano e o preço, em
     reais (nada pago sem o Felipe aprovar);
   - ler os termos do plano grátis: se não permitirem uso comercial, a captura serve só para esta comparação e a
     linha em `docs/licencas.csv` diz isso;
   - se ninguém puder gravar no teto de tempo, comparar só A e B e dizer no diário que a fonte C ficou de fora.
5. **Montar no motor:** uma montagem por golpe e por fonte (`AM_Long_Soco1_Mixamo`, `AM_Long_Soco1_Captura`...,
   nomes provisórios, fora do jogo), com o acerto no quadro da `Golpes.csv`. Limpeza só o que couber em 20 min por
   golpe por fonte; anotar o que ficou sem limpar.
6. **Gravar** no `L_Treino`, contra o boneco de treino, na câmera do jogo: cada golpe nas fontes em sequência, com
   o nome na tela, a 100% e a 25%.
7. **Tabela no diário**, por fonte: minutos gastos por golpe (achar, redirecionar, limpar), defeitos (pé
   escorregando, mão atravessando o corpo, sem peso, sem intenção de bater) e uma nota de 1 a 5 para "parece luta
   de verdade". Na última linha, a fonte que o PC recomenda para os 80 a 100 clipes de destaque, e por quê.

## Regras
- **Nada pago.** Plano grátis ou conta gratuita; nada que peça cartão.
- **Originalidade:** golpes de arte marcial genéricos; nada copiado de golpe característico de outro jogo.
- Cada clipe que ficar no repositório de arte ganha uma linha em `docs/licencas.csv` (fonte, licença, se é só
  para teste). Captura feita com IA leva `gerado_por_ia` se for para o jogo.
- As montagens de teste ficam numa pasta à parte (`Content/PunhosDeShaolin/Testes/Fontes/`), fora do jogo.

## Critério de pronto
- Vídeo em `docs/img/pc-22/fontes-lado-a-lado.mp4` (1920×1080, 60 fps).
- A tabela do passo 7 no diário, com a recomendação.
- Linhas novas em `docs/licencas.csv`.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Diário
(o PC escreve aqui)
