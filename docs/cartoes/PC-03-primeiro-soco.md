# PC-03: o primeiro soco

**Objetivo:** sentir o golpe. Long dá a sequência de 3 socos e o chute num boneco de treino, com o peso do
protótipo: congelamento de acerto, tremor, empurrão, lançamento no terceiro soco.
**O que o Felipe vê:** um vídeo de 30 s jogando no controle (velocidade normal e um trecho em câmera lenta) e,
se quiser, o executável de teste para jogar.
**Teto de tempo:** 4 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-01 fechado. O PC-02 ajuda (Long como MetaHuman) mas não é obrigatório: sem ele, usar o Manny.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- `UPDSComponenteCombate`: lê `Data/Golpes.csv` direto (editar o CSV e dar Play de novo já vale), toca as
  montagens no tempo da tabela, procura acerto numa caixa na frente do lutador, aplica as regras do núcleo.
- `APDSLutador`: andar relativo à câmera, câmera alta de lado, soco, chute, especial, defesa, pulo.
- `APDSBonecoDeTreino`: o Sombra parado, que escreve o dano e a reação e volta à vida em 2 s.
- Antes do commit de qualquer mudança no C++: `python3 Tools/conferir-cpp/conferir_cpp.py --todos` e
  `Tools/testar-nucleo.sh`. Erro de compilação que escapou do conferidor vira regra nova nele.

## Regras
- A tabela manda no tempo do golpe. Se a animação não couber, mude a tabela e anote no diário o valor antigo.
- Animação só grátis: Mixamo (precisa de conta da Adobe; sem login no PC, isso vira decisão do Felipe pela
  central e o cartão segue com o Manny e montagens provisórias). Linha em `docs/licencas.csv` para cada uma.
- Nada licenciado no repositório público: assets só no repositório de arte (`Content/`).

## Passos
1. Compilar `PunhosDeShaolinEditor`. Erros: consertar, anotar no diário e acrescentar a regra ao conferidor.
2. Controles em `Content/PunhosDeShaolin/Entrada/`: `IMC_Luta` e as ações `IA_Mover` (2D), `IA_Soco` (X),
   `IA_Chute` (Y), `IA_Especial` (RT), `IA_Defender` (RB), `IA_Pular` (A), também no teclado (WASD, J, K, L, Shift, espaço).
3. Animações: do Mixamo, soco de jab, direto, gancho (lança), chute frontal e uma reação de "atingido", com
   retarget para o esqueleto do Long (MetaHuman) ou do Manny. Uma montagem por golpe (`AM_Long_Soco1`...).
4. `BP_Long` (filho de `APDSLutador`): malha, ABP, `MapaDeControles` e as ações, e no componente Combate as
   `Montagens` (soco1, soco2, soco3, chute), a `MontagemAtingido` e um `TremorDeAcerto` (`BP_TremorAcerto`,
   onda curta de 0,15 s).
5. `BP_Boneco` (filho de `APDSBonecoDeTreino`) com o Manny e a `MontagemAtingido`. Mapa `L_Treino`: o pátio do
   PC-02, se existir, ou um chão simples com luz, com 3 bonecos, um deles com `bSempreDefendendo`.
6. Jogar no controle com `bMostrarAcerto` ligado e conferir:
   - errar o soco1 não deixa emendar; acertar deixa (a sequência sai X, X, X no ritmo);
   - o soco3 lança e um chute aéreo logo depois quica o boneco no ar (malabarismo);
   - o boneco defendendo leva 20% pela frente e o dano inteiro pelas costas;
   - o congelamento e o tremor se sentem sem parecer travamento.
7. Ajustar `TempoNoCongelamento`, `GravidadeNoAr`, `LarguraDoAcerto` e as colunas da tabela até ficar gostoso.
   Anotar cada valor mudado (antes e depois) no diário.
8. Gravar o vídeo (1920×1080, 60 fps) em `docs/img/pc-03/primeiro-soco.mp4`, com um trecho em câmera lenta
   (`slomo 0.25`) mostrando o congelamento.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As quatro conferências do passo 6 passam, jogando.
- Vídeo e diário com os valores ajustados; o que mudou em `Data/Golpes.csv` vai num commit separado.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Diário
(o PC escreve aqui)
