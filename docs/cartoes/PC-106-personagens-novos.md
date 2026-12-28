# PC-106: personagens e inimigos refeitos a partir de imagem

**Objetivo:** trocar os corpos feitos por script (o Lobo-Raiz primeiro, depois os inimigos e os monges) por modelos bem feitos.
**O que o Felipe vê:** o lobo novo andando, mordendo e caindo ao lado do antigo; depois, um personagem por vez.
**Teto de tempo:** 6 h para o lobo. Passou disso, para e mostra o que tiver.
**Depende de:** o Felipe escolher como a imagem vira modelo 3D.

## De onde veio
Felipe, 27/12/2026: os personagens ainda não estão bons e os cachorros estão horríveis; usar o Gemini, que é bom com imagens.

## Passos
1. Folha de referência no Gemini (frente, lado e costas, fundo liso, pose A nas pessoas). O pedido começa com "Crie uma imagem"; numa conversa nova.
2. Imagem para modelo 3D (ferramenta a decidir pelo Felipe).
3. No Blender: conferir a forma, reduzir a malha e prender nos ossos que já usamos (os do Manny; no lobo, os de `Tools/lobo.py`), para as
   animações, o sangue e os cortes continuarem valendo.
4. No jogo: material, medida de quadro com 8 na tela, testes do personagem e vídeo ao lado do antigo.
5. Uma linha em `docs/licencas.csv`, com `gerado_por_ia` = sim.

## Regras
- Nada pago nem conta nova sem o Felipe aprovar. Desenho nosso: nada que lembre personagem de outro jogo, e nenhum rosto de pessoa real.
- Modelo e textura ficam no repositório privado da arte.

## Critério de pronto
- O Felipe aprovou o lobo no jogo, a 60 fps com 8 na tela; os outros personagens seguem o mesmo caminho.

## Diário
- 27/12/2026: três folhas geradas no Gemini (Lobo-Raiz, Long e Sombra), em `docs/img/pc-106/referencias.jpg`. Falta a etapa do modelo 3D.

- 28/12/2026: o Felipe aprovou testar o lobo no Meshy grátis; a conta e a entrada são dele. Conferido na ajuda do Meshy: no plano grátis só
  se baixa a forma sem pintura (modelo Meshy 6 Lite, 10 por mês, 100 créditos por mês) e sem usar várias vistas; com pintura, só pago. Sem conta,
  as páginas do TRELLIS.2 (360 s de GPU por pedido) e do TRELLIS recusaram por limite de uso. Se a forma grátis servir, a pintura sai das
  folhas do Gemini, projetada no Blender.
- 28/12/2026: o TRELLIS da Microsoft (a primeira versão, MIT) roda no PC: perto de 1 minuto por modelo e 6,5 GB de placa. Quatro lobos gerados; o melhor
  usou as três vistas do Gemini (`docs/img/pc-106/lobo-trellis.jpg`, 115.658 vértices antes de reduzir). Falta reduzir a malha, assar a textura,
  prender nos ossos e ver no jogo. Como se faz: `Tools/trellis/LEIAME.md`. O TRELLIS.2 não foi tentado no PC: pede 24 GB.
- 28/12/2026: pesquisa das alternativas em `docs/pesquisa-modelos-3d.md`. O Gemini não gera malha; reserva para o lobo: o Animal Variety Pack,
  grátis na Fab. Gente: completar o MetaHuman, que espera a entrada do Felipe na conta da Epic.
