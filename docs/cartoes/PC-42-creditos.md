# PC-42: créditos

**Objetivo:** a lista de créditos que sobe depois do final e no item "Créditos" do menu, com a atribuição de todo
asset de terceiros que pede crédito (obrigação das licenças CC BY), gerada da tabela de licenças para nunca esquecer
ninguém.
**O que o Felipe vê:** vídeo de 30 s: o final da história e os créditos subindo sobre um cenário do jogo; segurar
um botão acelera; no fim, volta ao menu. O mesmo pelo item "Créditos".
**Teto de tempo:** 1 h 30. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-09 (menu) e PC-27 (cenas da história) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSCreditos.*`: lê as listas, monta as seções na ordem e rola (60 px/s; segurando, 4 vezes mais
  rápido). 3412 conferências.
- `Data/Creditos.csv`: a equipe. **O Felipe confere como quer o próprio nome** (está só "Felipe").
- `Tools/gerar-creditos.py` escreve `Data/CreditosDeTerceiros.csv` com cada linha de `docs/licencas.csv` que tem a
  coluna `credito` preenchida. O teste do núcleo falha se o gerado estiver atrasado em relação à tabela (nome e papel
  de cada linha) ou se uma licença CC BY estiver sem o crédito; o script também recusa esse caso.
- `UPDSInstanciaDoJogo`: `GetCreditos` (itens com a altura de cada um), `ComecarCreditos`, `AvancarCreditos`,
  `GetSubidaDosCreditos`.
- Revisão de 16/12/2026, já no código:
  - `AlguemSegurandoConfirmar`: algum jogador segura o confirmar (o ouvido das teclas ouve todos os aparelhos; no
    menu, só o jogador 1 tem um controle da Unreal); começa solto a cada `ComecarCreditos`, e o confirmar que abriu
    os créditos não acelera até ser apertado de novo;
  - o teste confere cada crédito de terceiros (nome e papel, na ordem), não só quantos são.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Creditos`: uma caixa vertical com os itens de `GetCreditos` (seção maior e dourada; nome com o papel em
   letra menor ao lado ou embaixo). No Construct, `ComecarCreditos` (sem ele a segunda abertura fica parada no fim).
   O topo da lista fica em Y = `GetPosicaoDosCreditos(1080)` (começa abaixo da tela); no Tick,
   `AvancarCreditos(InDeltaTime, AlguemSegurandoConfirmar())`, com o delta do Tick do widget (o do mundo muda com a
   câmera lenta do fundo). Cada item numa SizeBox com a `Altura` dele (mais alto, a lista acabaria antes de a última
   linha sair da tela). Quando devolver verdadeiro: depois do final, volta ao menu (`IrParaMenu`); pelo item do menu,
   basta tirar o widget. Fundo: um cenário do jogo em câmera lenta, ou preto. Enquanto `docs/licencas.csv` não tiver
   crédito, a seção de terceiros não aparece.
3. No `WBP_Menu`, quando `ConsumirVitoria` for verdadeiro (PC-09), abrir `WBP_Creditos` logo depois da tela de
   vitória: só a história vencida chega lá (a fase 4 avulsa não toca o final nem rola os créditos). No menu, um item
   "Créditos".
4. Conferir a obrigação da Unreal: o EULA da Epic pede algum aviso ou logotipo nos créditos ou na abertura? Se pedir,
   pôr como manda e anotar no diário.
5. Toda vez que um asset com crédito entrar em `docs/licencas.csv`, rodar `python3 Tools/gerar-creditos.py` (o
   teste avisa se esquecer).
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-42/creditos.mp4`.

## Regras
- Nada pago. Nenhum asset sem a sua linha em `docs/licencas.csv`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- Os créditos sobem depois do final e pelo menu, e todo crédito de terceiros da tabela aparece.
- Vídeo e diário.

## Diário
(o PC escreve aqui)
