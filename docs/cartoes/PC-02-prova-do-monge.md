# PC-02: prova do monge

**Objetivo:** provar que dá para chegar ao visual fotorrealista com ferramentas grátis, antes de qualquer combate.
**O que o Felipe vê:** um vídeo de 20 s, em 1920×1080 a 60 fps, de Long andando, correndo e parando em guarda num
pedaço de pátio de templo à noite, com luz de lanterna e fogo.
**Teto de tempo:** 4 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-01 fechado.

## Regras
- Só conteúdo grátis: MetaHuman, Megascans, Game Animation Sample, gratuitos da Fab. Cada asset que entrar ganha
  uma linha em `docs/licencas.csv`.
- Nada licenciado no Git; migrar para `Content/` só o que a cena usa, nunca o pacote inteiro.
- Imagem no alvo do projeto: SM6, Lumen, sombras virtuais. Sem truque que não vá para o jogo.

## Passos
1. **Long:** criar no MetaHuman Creator um homem jovem do leste asiático, magro e atlético, cabeça raspada, rosto
   marcado de treino (ver `docs/biblia.md`, seção 5). Roupa provisória de monge: a mais próxima do kit de roupas
   do MetaHuman, em vermelho com faixa amarela. Exportar para `Content/PunhosDeShaolin/Personagens/Long/`.
2. **Locomoção:** do Game Animation Sample, migrar só o necessário para andar, correr, parar e virar com motion
   matching, e ligar no MetaHuman de Long. Controle por gamepad: analógico esquerdo.
3. **Pátio:** um pedaço de 20 × 20 m com chão de pedra gasta, uma escadaria, duas lanternas acesas, um braseiro
   e uma parede de templo ao fundo, com Megascans. Noite, lua fraca, céu com névoa.
4. **Câmera:** fixa em trilho lateral alta, a do gênero (ver `docs/biblia.md`, seção 3), seguindo Long.
5. Gravar o vídeo jogando (não por sequência): andar, correr, parar, virar, parar em guarda perto do braseiro.
6. Medir o tempo de quadro na cena (`stat unit`) e anotar.

## Critério de pronto
- Vídeo em `docs/img/pc-02/long-patio.mp4` (até 20 s; é captura nossa, pode ir ao Git) e 3 capturas paradas.
- Tempo de quadro anotado; meta de 16,6 ms.
- Diário com a lista dos assets usados e as linhas novas em `docs/licencas.csv`.
- O Felipe olha o vídeo e diz se o caminho grátis serve. Se não servir, a lista do que pesou (pele, roupa,
  animação, luz) vira a proposta do que comprar, com preço em reais.

## Diário
(o PC escreve aqui)
