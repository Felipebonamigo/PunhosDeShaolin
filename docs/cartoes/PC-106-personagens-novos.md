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
- 28/12/2026: o Felipe mandou levar o lobo do TRELLIS ao jogo ("Pode levar"). Está no jogo com ossos, movimentos, cortes e pintura tirada dos desenhos:
  73.410 triângulos no nível mais perto (o antigo tinha perto de 83 mil). Vídeo do antigo ao lado do novo: `docs/img/pc-106/lobo-antigo-e-novo.mp4`.
  - **8 lobos e quatro monges, em 1080p:** 8,5 e 9,5 ms por quadro em média (duas medidas), 9,7 e 10,8 ms em 95% deles; o antigo, no mesmo dia e na
    mesma cena, 10,6 ms. Medidas com outro programa na placa deram de 12 a 15 ms e não valem: antes de medir, ver o `nvidia-smi pmon`.
  - De noite a pintura sumia no preto: o material ganhou clareada, luz fraca na sombra e um contorno frio.
  - O lombo do corpo novo é mais baixo: a conferência do galope passou de 45 para 38 cm no mínimo (o novo faz 43).
  - **Queda do jogo achada no caminho, antiga e de todos os lutadores:** o primeiro golpe de projétil num osso podia derrubar o jogo, porque a animação
    física da engine lia a pose enquanto ela estava na mistura com a física. Vista na parte `alma` do PC-15 e de novo no teste novo
    (`primeiros`, uma de duas corridas). Corrigida em `UPDSAnimacaoFisica`; depois, seis corridas sem queda, e numa delas a pose faltou e o jogo seguiu.
  - Falta: a aprovação do Felipe. Em aberto: o bando se amontoa em cima do monge e um lobo entra no outro (já era assim), e o fim do vídeo antigo
    parou aos 17 s por um erro do roteiro de gravação.
