# PC-69: capturas, trailer e requisitos para a página da Steam

**Objetivo:** o material que a página da Steam pede e só o PC faz. Os textos estão em `docs/steam/pagina.md`
(rascunho à espera do Felipe); aqui saem as capturas, o trailer e a medição dos requisitos de sistema.
**O que o Felipe vê:** as 10 capturas em `docs/img/pc-69/`, o trailer e a tabela de requisitos preenchida em
`docs/steam/pagina.md`.
**Teto de tempo:** 4 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-88, PC-90, PC-92 e PC-94 (as 4 fases prontas, com cenário, luz e som: etapas 2 a 4 do plano de
produção) e os cartões de combate PC-65 a PC-68 fechados. Antes disso, não
começar: captura de bloco cinza não serve para a loja.

## O que a nuvem já escreveu
- `docs/steam/pagina.md`: descrição curta e longa, recursos, etiquetas, o questionário de conteúdo adulto, a lista
  das 10 capturas e o roteiro do trailer. `docs/steam/conquistas.*` com as 35 conquistas.

## Passos
1. As 10 capturas da lista, em 1920×1080 (e a 9ª pelo próprio modo foto), sem interface de depuração. Arquivos
   `docs/img/pc-69/captura-01.png` a `-10.png`. Se uma cena não ficar bonita, trocar por outra e anotar.
2. O trailer pelo roteiro de `docs/steam/pagina.md`, gravado em 1080p a 60 fps, com a trilha do jogo. Se o arquivo
   passar de 100 MB, deixar fora do Git (pasta `Downloads/`) e anotar onde está.
3. Requisitos: medir o fps no PC do Felipe com 8 inimigos em tela na Sobrevivência (a única que chega a 8) e, nas 4
   fases, na maior onda com 4 jogadores (7 inimigos e o chefe; sozinho são 4), e anotar a placa, o processador, a
   memória e o espaço do jogo empacotado. Preencher "Requisitos de sistema" em `docs/steam/pagina.md` (recomendado =
   o PC do Felipe; mínimo = o que segura 30 fps com o ajuste mais baixo, se der para testar; se não, deixar marcado
   "a confirmar").
4. Conferir que nenhuma captura mostra asset sem linha em `docs/licencas.csv`.

## Regras
- Nada pago. Não criar a página na Steam nem pagar a taxa: isso é decisão do Felipe.
- Nada de nome, personagem ou golpe de outro jogo nas capturas, no trailer ou no texto.

## Critério de pronto
- 10 capturas, o trailer e os requisitos medidos.
- Diário.

## Notas da revisão (18/12/2026)
- Revisão de 18/12/2026, já nos textos: a página promete os dois finais pelo que se faz com os tontos (finalizar ou
  poupar), não por uma escolha na torre; o Golpe Conjunto sai com dois monges de chi cheio. Os nomes que lembravam
  outro jogo foram trocados em todo o jogo: Bambuzal da Névoa (fase 2), Cisterna dos Selos (fase 3), Gigante da
  Cisterna e Coluna de Brasa (o gancho de fogo do Long).
- Capturas e trailer com chefes, Feiticeiro, Mestre Sombra no telhado e a trilha dependem das criaturas, cenas e
  músicas da etapa 5, que ainda não têm cartão: sem elas, trocar a captura ou o trecho e anotar.
- Cápsulas que a Steam exige (principal, pequena, principal grande, vertical, biblioteca, fundo e logo da biblioteca)
  e os ícones da comunidade: anotar quem faz; nenhuma é paga sem o Felipe aprovar o preço.
- Requisitos: Windows 10/11 de 64 bits e DirectX 12 com SM6 (o `DefaultEngine.ini` usa só esse); anotar se precisa de
  SSD. Idiomas: interface e legendas em português (o inglês depois).
- A captura do modo foto usa a do Windows enquanto o jogo não roda pela Steam (subsistema Null até o PC-73). A captura
  3 (quatro monges) precisa de 4 controles ou do teclado dividido.
- "Conquistas Steam" só funcionam depois do PC-73. O trailer vai no repositório de arte, não em `Downloads/`.
- Para o Felipe decidir: a declaração de IA da Steam cobre também textos e falas escritos por IA, não só os assets de
  `docs/licencas.csv`; a classificação indicativa para vender no Brasil; as etiquetas "Difícil" e "Rico em história";
  "Suporte total a controle" exige todos os menus só no controle (conferir no empacotado).

## Diário
(o PC escreve aqui)
