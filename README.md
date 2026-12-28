# Roça do Igarapé — GBA

Projeto em C para Game Boy Advance, com resolução 240×160 e modo de vídeo 3.

## Compilar

Com devkitPro/devkitARM instalado, execute `make`. O arquivo gerado é `roca.gba`.
O workflow em `.github/workflows/gba.yml` compila o jogo no GitHub Actions.

## Controles

- Direcional: andar / escolher protagonista
- A: confirmar / interagir / usar ferramenta
- B: trocar ferramenta
- R: trocar semente
- START: salvar

## Mecânicas de fazenda

### Vacas

- A vaca inicial já é adulta e pode produzir leite.
- Uma unidade de ração é consumida por dia ao dormir. O estoque inicial é limitado.
- Com a ferramenta **ESCOVA**, use A diante da vaca uma vez por dia para aumentar o carinho.
- Com a ferramenta **MÃO**, converse com a vaca uma vez por dia para aumentar um pouco o carinho.
- Com a ferramenta **ORDENHA**, use A diante da vaca para retirar o leite pronto.
- O carinho define a qualidade: pequeno, médio ou grande. Os valores de venda são R$150, R$250 e R$350.

### Galinhas

- Uma ração é consumida por dia ao dormir.
- Quando alimentada, a galinha deixa um ovo por dia, se o ovo anterior já tiver sido recolhido.
- Fique ao lado dela, selecione **MÃO** e pressione A para recolher o ovo.
- Cada ovo vale R$50 na feira.

### Plantação

- **ENXADA:** prepara um quadrado de terra na área arável.
- **SEMENTE:** planta a semente selecionada no quadrado preparado.
- **REGADOR:** rega um quadrado por uso; pode ser reabastecido na água.
- As plantas avançam quando passam um dia em solo regado; a chuva também molha a terra.
- **MÃO:** colhe quando a planta atinge o tempo de crescimento.

### Feira

- Vender tudo inclui colheitas, peixes, ovos, leite e tacacá.
- É possível comprar pacotes de cinco rações para vacas (R$30) e galinhas (R$20), além de sementes.

## Salvamento

O formato de save foi atualizado para V114. Saves anteriores são migrados mantendo o progresso existente e recebem o estoque inicial de ração.

## Referência de design

As rotinas foram desenhadas a partir do comportamento geral de simulação rural de Harvest Moon (SNES): ferramentas contextuais, cuidado diário, qualidade de produtos e progressão por dias. Não foram copiados código-fonte, assets ou dados da ROM original.
