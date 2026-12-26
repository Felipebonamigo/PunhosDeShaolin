# PC-99: a prova do caminho contínuo, com o puzzle dos sinos

**Objetivo:** provar, num trecho pequeno, o que a seção 9 de `docs/historia-longa.md` propõe: o Pátio, a descida em curva e o
começo do Bambuzal sem corte, com a câmera no trilho e o puzzle dos três sinos. É prova: a história nova, os monges novos e as
outras passagens continuam esperando o sim do Felipe.
**O que o Felipe vê:** vídeo de 60 a 90 s, um monge e depois quatro, do pátio ao bambuzal sem tela de carregamento.
**Teto de tempo:** 6 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-08 (o Pátio), PC-10 (quatro na mesma tela) e PC-16 (o sino).

## Passos
1. Regra dos três sinos no núcleo (`Nucleo/PDSSinos.h`), com teste.
2. Na ponte: o soco e o corpo arremessado tocam o sino; o portão repete os três toques e abre.
3. Mapa `L_ProvaDoCaminho`, à parte, para não mexer na fase 1 que já funciona: fim do pátio, portão, descida em curva, clareira.
4. O bambuzal carrega em segundo plano durante a descida. Medir o tempo de quadro nessa hora.
5. Testar com um e com quatro jogadores, gravar.

## Critério de pronto
- Compila sem erro; núcleo com 0 falhas; o log do Play sem aviso do caminho (quina, ladeira, arena torta).
- Um jogador sozinho resolve os sinos; sem ninguém resolver, o portão abre aos 90 s.
- Ninguém sai da tela na curva, com quatro jogadores.
- Nenhum quadro acima de 33 ms enquanto o bambuzal carrega (medido no PC; os consoles ficam por medir).

## Diário
- **26/12/2026, com a Unreal.** Compilado, montado, testado e gravado: `docs/img/pc-99/prova-do-caminho.mp4` (1 min 21 s: um monge no caminho
  todo e, aos 64 s, os quatro da passagem do portão até o fim da luta na mata).
  - Testes: `sinos` 28/0, `tempo` 9/0 (o portão abre sozinho aos 90 s), `quatro` 10/0, `arremesso` 8/0, `luta1` a `luta3` 4/0 cada;
    núcleo 7250/0. Log sem aviso do caminho (10085 cm em 204 pontos).
  - **Quadro enquanto o bambuzal carrega, com quatro monges, em 1080p:** 8,6 ms em média, 11,1 ms em 95% deles, pior 19,7 ms (limite: 33).
  - Repetidos por causa da mudança no diretor e na tela: PC-08 (28/0 e 84/0) e PC-10 `grupo` e `teclado` (21/0 cada).
  - **Defeito achado: partida presa.** Um Sombra podia nascer no telhado do portão, fora do alcance, e a arena não abria. O portão foi 5 m para
    diante, e o teste confere que todos nascem no chão.
  - **Defeito achado: o portão tapava os quatro na passagem.** A folha aberta e a parede de tábuas ficavam entre a câmera e o grupo. Girar a
    folha até a parede e virar a câmera não bastaram. Agora as folhas descem para dentro do chão, e o lado da câmera é vazado
    (`SM_PortaoVazado`).
  - O "SIGA" aparecia com o portão fechado; agora só aparece quando dá para passar.
  - Do roteiro, e não do jogo: a primeira gravação dos quatro empacou no portão, porque só o Long foi levado aos sinos e o limite do grupo
    (1400) o segurou. Hoje o roteiro confere cada sino, a abertura e a chegada.
  - **O que mudou:** dá para andar de um lugar ao outro sem tela preta, e os sinos dão uma pausa entre as lutas.
  - **Falta:** ouvir os sons, o executável, os consoles, medir com quatro monges e um chefe, e o Felipe aprovar. O teste da passagem confere
    postes e folhas pela planta; não olha as outras peças do cenário.
- **26/12/2026: aprovado pelo Felipe** ("Aprovo os dois"), com a história longa. O próximo passo é o PC-83 e, com ele pronto, o PC-100.
