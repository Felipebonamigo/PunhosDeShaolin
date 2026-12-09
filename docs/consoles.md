# Consoles

**Decisão do Felipe (09/12/2026):** o jogo sai para **PC e consoles**. Antes era só PC (Steam). O cooperativo
local de até 4 na mesma tela é o mesmo em todos.

## Quais consoles (padrão até o Felipe decidir)

- **PlayStation 5** e **Xbox Series X|S**: o alvo fotorrealista (Lumen, 60 fps) cabe nos dois. No Series S, a mesma
  luta com menos resolução.
- **Nintendo Switch 2**: a avaliar. O visual teria de baixar muito (sem Lumen, menos efeitos), e isso pesa contra
  o "muito realismo visual" decidido. Decidir depois da fatia vertical, medindo.

## O caminho (o que depende do Felipe)

1. **Cadastro de desenvolvedor** em cada plataforma (PlayStation Partners, ID@Xbox e, se for o caso, o portal da
   Nintendo). Pedir é de graça; é a pessoa ou a empresa do Felipe que se cadastra. Sem isso não há kit, nem
   documentação, nem o código da Unreal para console.
2. **Kits de desenvolvimento e custos de certificação**: têm preço e regras de cada plataforma. **Nada pago sem o
   Felipe aprovar o item e o preço em reais.** O ID@Xbox às vezes empresta kits; vale perguntar primeiro.
3. **Código de console da Unreal**: a Epic só libera depois do cadastro aprovado, e ele é confidencial. **Nunca
   entra neste repositório, que é público.** Vai num repositório privado, como a arte (`docs/arte-fora-do-git.md`).
4. **Classificação indicativa**: nas lojas digitais dos consoles, pelo questionário IARC; no Brasil, a ClassInd. Com
   sangue e desmembramento, esperar 18 anos (a opção de desligar o sangue não muda a classificação).

## O que o jogo já faz para os consoles (PC-72)

- **Sem "Sair" no menu**: nos consoles quem fecha o jogo é o sistema (`ItensDoMenu` com `EPlataforma::Console`).
- **Salvo da plataforma**: o progresso vai por `SaveDataToSlot` (no PC, `Saved/SaveGames`; no console, o espaço do
  usuário), e não mais num arquivo de texto ao lado do jogo. O arquivo antigo do PC é lido uma vez.
- **Tabelas dentro do pacote**: `Data/*.csv` entra no pacote (`RuntimeDependencies`, UFS) em todas as plataformas.
- **Conquistas e troféus**: as 35 conquistas têm gamerscore (somam 1000, múltiplos de 5) e troféu (18 de bronze, 10 de
  prata, 7 de ouro, e a platina). O núcleo confere os totais; a lista para cadastrar está em
  `docs/consoles/conquistas.md` (`Tools/exportar-conquistas-consoles.py`).
- O jogo já é pensado para controle, com até 4 controles, vibração, legendas e botões trocáveis.

## O que fica para quando houver o cadastro (sob contrato de confidencialidade)

As regras de certificação de cada plataforma são confidenciais; estas são as conhecidas em geral, a conferir:
- cada controle ligado a um usuário (no Xbox, obrigatório), com o convidado jogando no perfil de quem abriu;
- controle desconectado pausa o jogo e pede para reconectar;
- suspender e voltar (o console dorme no meio da fase);
- aviso de "salvando" enquanto grava, e não desligar durante;
- o desenho dos botões de cada controle nas dicas e na lista de golpes (o PC-25 já troca pelo aparelho);
- tamanho mínimo de texto na TV (a opção de texto grande já existe);
- conquistas destravadas pela interface de cada plataforma (a ponte chama um ponto só, que vira Steam, Xbox ou
  PlayStation);
- o "teclado dividido" e as teclas só aparecem no PC.

## Desempenho

O alvo de 60 fps com até 8 inimigos vale também para o PS5 e o Series X. O Series S é o piso: medir lá cedo,
na etapa 1, e não só no PC do Felipe.
