# Consoles

**Decisões do Felipe (09/12/2026):** o jogo sai para **PC (Steam), PlayStation 5, Xbox Series X|S e Nintendo
Switch 2**. Antes era só PC. O cooperativo local de até 4 na mesma tela é o mesmo em todos.

## Quais consoles

- **PlayStation 5** e **Xbox Series X|S**: alvo a medir. A Epic põe o Lumen a 60 fps nos consoles com qualidade
  reduzida (a escala "épica" mira 30 fps); o Series S aperta também na memória, não só na resolução.
- **Nintendo Switch 2**: entra, com um perfil de qualidade próprio (o perfil de efeitos já está escrito, ainda não compilado, PC-78:
  `Nucleo/PDSDesempenho.*`, simulável no PC com `-Perfil=portatil`). O mais provável é sem Lumen (luz pré-calculada
  ou mais simples), menos partículas e sangue mais leve na tela, a mesma jogabilidade e os mesmos números de combate.
  Medir cedo, com o kit, quantos inimigos cabem a 60 fps (o alvo é o mesmo: até 8); se não couber, 30 fps estáveis
  no Switch 2 é decisão do Felipe. O jogo portátil (tela pequena) começa com o texto maior (1,3, PC-80).
  Diferenças de controle: o botão de confirmar da Nintendo é o da direita (A), não o de baixo (encaminhado no PC-77,
  ainda não compilado, pela tecla de confirmar que a Unreal dá para a plataforma); um Joy-Con sozinho na horizontal não tem os sete botões nem
  o analógico direito do jogo (padrão até o Felipe decidir: pedir o par de Joy-Con ou o controle Pro). O Switch 2 não tem conquistas da
  plataforma: lá elas ficam só dentro do jogo.
- **Fora:** a geração anterior (PS4, Xbox One, Switch 1).

## O caminho (o que depende do Felipe)

1. **Cadastro de desenvolvedor** nas três plataformas (PlayStation Partners, ID@Xbox e o portal de
   desenvolvedores da Nintendo). Em geral pedir é de graça; o PlayStation Partners e o ID@Xbox costumam pedir empresa constituída
   (CNPJ), não pessoa física: a conferir no cadastro. Sem isso não há kit, nem
   documentação, nem o código da Unreal para console.
2. **Kits de desenvolvimento e custos de certificação**: têm preço e regras de cada plataforma. **Nada pago sem o
   Felipe aprovar o item e o preço em reais.** O ID@Xbox às vezes empresta kits; vale perguntar primeiro.
3. **Código de console da Unreal**: a Epic só libera depois do cadastro aprovado, e ele é confidencial. **Nunca
   entra neste repositório, que é público.** Vai num repositório privado, como a arte (`docs/arte-fora-do-git.md`).
4. **Classificação indicativa**: a loja do Xbox e a da Nintendo usam o questionário IARC (que já inclui a ClassInd
   no Brasil); a PlayStation Store não participa do IARC e pede a classificação de cada região (ESRB, PEGI, ClassInd).
   Com sangue e desmembramento, o provável é 18 anos, e a opção de desligar o sangue provavelmente não muda isso.

## O que o jogo já faz para os consoles (PC-72)

- **Sem "Sair" no menu**: nos consoles quem fecha o jogo é o sistema (`ItensDoMenu` com `EPlataforma::Console`).
- **Salvo da plataforma**: o progresso vai por `SaveDataToSlot` (no PC, `Saved/SaveGames`; no console, o espaço do
  usuário que abriu o jogo), com uma cópia de reserva para o caso de o jogo cair no meio da gravação. O arquivo
  antigo do PC é trazido uma vez e renomeado para `.migrado`.
- **Opções só de PC**: tela cheia e qualidade só se aplicam no PC (`EhPC`); nos consoles valem os perfis de cada
  aparelho. `-SimularConsole` na linha de comando mostra no PC o menu e as opções do console.
- **Tabelas dentro do pacote**: `Data/*.csv` entra no pacote (`RuntimeDependencies`, UFS) em todas as plataformas.
- **Conquistas e troféus**: as 35 conquistas têm gamerscore (somam 1000, múltiplos de 5) e troféu (18 de bronze, 10 de
  prata, 7 de ouro, e a platina, se o produto tiver direito a ela; 1200 pontos de troféu pelos valores públicos,
  a conferir com a Sony). O núcleo confere os totais; a lista para cadastrar está em
  `docs/consoles/conquistas.md` (`Tools/exportar-conquistas-consoles.py`).
- **Sem teclado no console** (PC-76): fora do PC cada jogador joga com o controle do usuário da plataforma dele
  (pode jogar se esse usuário tem aparelho conectado); o teclado dividido não existe lá. O `-SimularConsole` não
  simula isso. A conferir no kit: se cada controle cai no usuário certo e se um teclado USB conta como aparelho.
- O jogo já é pensado para controle, com até 4 controles, vibração, legendas e botões trocáveis. Controle
  desconectado pausa a luta (PC-26), e o jogo suspenso pelo console volta pausado e grava antes de dormir (PC-73).
- **Conquistas na plataforma** (PC-73): pelo Online Subsystem da Unreal, a mesma chamada vira Steam no PC e o
  subsistema de cada console depois do cadastro. Pelo nome de API (`PRIMEIRO_PASSO`); as ganhas sem internet sobem
  quando a plataforma responde.

## O que fica para quando houver o cadastro (sob contrato de confidencialidade)

As regras de certificação de cada plataforma são confidenciais; estas são as conhecidas em geral, a conferir:
- cada controle ligado a um usuário (no Xbox, obrigatório), com o convidado jogando no perfil de quem abriu;
- controle desconectado pausa o jogo e pede para reconectar;
- aviso de "salvando" enquanto grava, e não desligar durante: a gravação já é em segundo plano, pelo
  `ISaveGameSystem::SaveGameAsync` (que cada console implementa com a API nativa), com o aviso de no mínimo 1,5 s e
  o de erro (`Nucleo/PDSGravacao.*`, PC-75); o tempo mínimo do aviso e o prazo da suspensão (a espera de até 1 s ao
  ir para o fundo) de cada plataforma, a conferir no cadastro;
- o desenho dos botões de cada controle nas dicas e na lista de golpes (PC-76; nas opções, PC-79): o núcleo já escolhe a família (a do
  console manda; no PC, a do último aparelho) e a posição de cada botão (`Nucleo/PDSDesenhosDeBotao.*`, PC-74); os
  desenhos oficiais vêm do kit de cada plataforma, depois do cadastro;
- salvo que a plataforma não entrega ao abrir: o jogo não grava por cima e avisa (PC-81); conferir no kit como
  provocar o erro de leitura e o texto que cada plataforma pede;
- o aviso de ir para o fundo pode chegar fora da thread do jogo em alguma plataforma: conferir no kit (o
  `SalvarNaHora` espera a gravação atendendo a thread do jogo);
- tamanho mínimo de texto na TV (a opção de texto grande já existe);
- o subsistema on-line de cada console (configuração e plugin confidenciais) e o mapa dos nomes de API para os ids
  de conquista e troféu de cada portal;
- o "teclado dividido" e as teclas só aparecem no PC.

## Desempenho

O alvo de 60 fps com até 8 inimigos vale também para o PS5 e o Series X. O Series S é o piso: medir lá cedo,
na etapa 1, e não só no PC do Felipe. O Switch 2 usa o perfil portátil (PC-78): menos partes e manchas no chão,
menos jatos e metade das partículas em todo efeito criado pelo jogo, com a mesma jogabilidade. O jogo reconhece o
Switch 2 pelo nome da plataforma que a Unreal dá (contém "switch"); o nome real vem com o kit: conferir lá. Se não
bater, o perfil completo vale sem aviso nenhum, então conferir no log ("Perfil de desempenho: portatil").
