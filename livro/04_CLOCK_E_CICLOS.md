# Clock e ciclos

Este capítulo está dividido em duas partes:

- **Parte 1: o conceito geral.** O que é um clock, o que é um ciclo, por que instruções gastam tempos diferentes e como peças mais lentas andam no mesmo clock. Nesta parte não aparece nenhum número do Game Boy.
- **Parte 2: o clock do Game Boy clássico.** O cristal de 4,194304 MHz, T-cycles e M-cycles, quanto cada peça anda por ciclo, e cenários de teste.

Se um trecho da Parte 1 citar `4,194304 MHz`, `NOP` ou `70224`, ele está no lugar errado.

---

# PARTE 1: Clock em geral

## 1. O que é um clock

Um circuito digital não faz tudo ao mesmo tempo nem de qualquer jeito. Ele anda em **batidas**. A cada batida, cada peça dá exatamente um passo: um registrador copia um valor, um contador soma 1, um byte sai pelo barramento. Entre uma batida e outra, os sinais elétricos têm tempo de chegar e estabilizar.

Quem gera essas batidas é o **clock** (relógio): um sinal que liga e desliga sem parar, sempre no mesmo ritmo.

```
   clock:   ┌─┐ ┌─┐ ┌─┐ ┌─┐ ┌─┐ ┌─┐
            │ │ │ │ │ │ │ │ │ │ │ │
          ──┘ └─┘ └─┘ └─┘ └─┘ └─┘ └──
            1   2   3   4   5   6      <- cada subida é uma batida (um ciclo)
```

Pense numa banda: o metrônomo marca o tempo e todos os músicos tocam na mesma batida. Se cada um tocasse no seu ritmo, a música desmontaria. Num chip, se cada peça andasse no seu ritmo, uma leria um valor que a outra ainda não terminou de escrever.

## 2. De onde vem o clock: o cristal

O ritmo vem quase sempre de um **cristal de quartzo**. Quando recebe energia, o quartzo vibra numa frequência muito estável, definida pelo corte e tamanho dele. Um circuito ao lado transforma essa vibração no sinal de liga e desliga.

## 3. Frequência e período

São duas formas de dizer a mesma coisa:

- **Frequência**: quantas batidas por segundo. Medida em hertz (Hz). 1 MHz = 1 milhão de batidas por segundo.
- **Período**: quanto tempo dura uma batida. É 1 dividido pela frequência.

| Frequência | Período (1 / frequência)     |
| ---------- | ---------------------------- |
| 1 Hz       | 1 segundo                    |
| 1 kHz      | 1 milissegundo (0,001 s)     |
| 1 MHz      | 1 microssegundo (0,000001 s) |
| 4 MHz      | 250 nanossegundos            |

Cuidado com as unidades: com a frequência em hertz, o período sai em segundos.

## 4. Um ciclo não é uma instrução

Uma instrução quase nunca cabe numa batida só. Ela precisa buscar o próprio código na memória, talvez ler um operando, fazer a conta e talvez gravar o resultado. Cada um desses passos leva um certo número de batidas.

Por isso cada instrução tem um **custo em ciclos**, sempre o mesmo para a mesma instrução (às vezes com duas opções, quando ela depende de uma condição). Os manuais de CPU trazem uma tabela com esse custo.

```
   instrução curta:      ┌─┐ ┌─┐ ┌─┐ ┌─┐
                         buscar o código

   instrução com leitura: ┌─┐ ┌─┐ ┌─┐ ┌─┐ ┌─┐ ┌─┐ ┌─┐ ┌─┐
                          buscar o código  ler o operando
```

## 5. Dividir o clock

Um chip costuma ter um clock principal e várias peças que andam mais devagar. Para isso, ele **divide** o clock: um contador soma 1 a cada batida, e uma peça só anda quando o contador completa uma volta.

```
   clock principal: │ │ │ │ │ │ │ │ │ │ │ │
   dividido por 4:  │       │       │          <- anda 1 vez a cada 4 batidas
```

Um contador de 8 bits que soma 1 a cada batida dá a volta a cada 256 batidas. Se uma peça olhar só para essa volta, ela anda numa frequência 256 vezes menor que o clock principal.

## 6. Comparação entre máquinas

| Máquina                | CPU                    | Clock da CPU                |
| ---------------------- | ---------------------- | --------------------------- |
| NES (versão americana) | Ricoh 2A03 (base 6502) | cerca de 1,79 MHz           |
| ZX Spectrum            | Z80                    | 3,5 MHz                     |
| IBM PC original        | Intel 8088             | 4,77 MHz                    |
| PC moderno             | x86-64                 | 3 a 5 GHz (milhares de MHz) |

Um PC moderno dá milhares de batidas para cada batida dessas máquinas.

## 7. Riscos e confusões comuns

- **Confundir unidades.** Frequência em MHz e período em segundos: um erro de fator 1 milhão é fácil.
- **Confundir ciclo com instrução.** "Quantas instruções por segundo" depende de quais instruções o programa usa.
- **Esquecer que todo mundo usa o mesmo clock.** Se a CPU anda 8 ciclos, as outras peças também precisam andar 8 ciclos, senão elas saem de sincronia.

## 8. Resumo da Parte 1

```
   cristal ──> clock (batidas) ──> todas as peças andam na mesma batida
                    │
                    ├── divisores ──> peças mais lentas (1 passo a cada N batidas)
                    │
                    └── CPU: cada instrução custa um número fixo de ciclos
```

---

# PARTE 2: o clock do Game Boy clássico (DMG)

## 9. O cristal de 4,194304 MHz

A placa do DMG tem um cristal que gera **4.194.304 batidas por segundo**. Não é um número aleatório: é exatamente 2²² (2 multiplicado por ele mesmo 22 vezes). Com uma potência de 2, todas as divisões que o hardware faz por 2, 4, 16 ou 256 dão números inteiros.

```
   1 batida = 1 / 4.194.304 s ≈ 0,000000238 s ≈ 238 nanossegundos
```

O Pan Docs chama essa batida de **dot**, porque ela é também o tempo que o vídeo leva para processar um ponto da tela. Emuladores e muitos textos chamam a mesma batida de **T-cycle**.

## 10. T-cycle e M-cycle

| Nome    | O que é                                    | Duração  | Frequência   |
| ------- | ------------------------------------------ | -------- | ------------ |
| T-cycle | Uma batida do cristal                      | ≈ 238 ns | 4.194.304 Hz |
| M-cycle | 4 T-cycles: o tempo de um acesso à memória | ≈ 954 ns | 1.048.576 Hz |

O "M" vem de *machine cycle*. O núcleo SM83 faz **no máximo um acesso à memória por M-cycle**: ler um byte ou gravar um byte. Isso explica a tabela de ciclos das instruções:

| Instrução  | O que acessa                                               | M-cycles | T-cycles |
| ---------- | ---------------------------------------------------------- | -------- | -------- |
| NOP        | busca o opcode                                             | 1        | 4        |
| LD B, C    | busca o opcode (a cópia acontece dentro do núcleo)         | 1        | 4        |
| LD B, n    | busca o opcode, lê o n                                     | 2        | 8        |
| LD A, (HL) | busca o opcode, lê o byte no endereço HL                   | 2        | 8        |
| POP BC     | busca o opcode, lê 2 bytes da pilha                        | 3        | 12       |
| JP nn      | busca o opcode, lê 2 bytes do endereço, 1 passo interno    | 4        | 16       |
| PUSH BC    | busca o opcode, 1 passo interno, grava 2 bytes             | 4        | 16       |
| CALL nn    | busca o opcode, lê 2 bytes, 1 passo interno, grava 2 bytes | 6        | 24       |

Toda instrução custa um múltiplo de 4 T-cycles, então o tempo pode ser contado nas duas unidades. Este livro usa T-cycles.

## 11. Todas as peças no mesmo cristal

Não existe um clock para a CPU e outro para o vídeo. Todas as peças andam no mesmo cristal, cada uma no seu passo:

| Peça        | Quanto anda                           | Conta                               |
| ----------- | ------------------------------------- | ----------------------------------- |
| Núcleo SM83 | 1 acesso à memória a cada 4 T-cycles  | 4.194.304 / 4 = 1.048.576 Hz        |
| PPU (vídeo) | 1 dot por T-cycle; 456 dots por linha | 456 × 154 linhas = 70224 por quadro |
| Tela        | 1 quadro a cada 70224 T-cycles        | 4.194.304 / 70224 ≈ 59,7 quadros/s  |
| DIV (timer) | soma 1 a cada 256 T-cycles            | 4.194.304 / 256 = 16.384 Hz         |

Um quadro tem 154 linhas: as 144 primeiras desenham a tela, e as 10 últimas são o VBlank, o intervalo em que o vídeo não desenha. Um quadro dura ≈ 16,74 ms, um pouco mais que os 16,67 ms de 60 quadros por segundo exatos.

O DIV é o exemplo da seção 5 (dividir o clock) em ação: um contador interno soma 1 a cada T-cycle, e o DIV mostra só a parte de cima dele, que muda a cada 256 batidas.

## 12. O que muda em relação ao caso geral

| Aspecto                | Em geral                    | No DMG                                           |
| ---------------------- | --------------------------- | ------------------------------------------------ |
| Origem do clock        | um cristal, às vezes vários | um cristal de 2²² Hz para tudo                   |
| Menor unidade de tempo | a batida do clock           | o T-cycle (o dot do Pan Docs)                    |
| Custo das instruções   | varia por CPU               | sempre múltiplo de 4 T-cycles (1 M-cycle)        |
| Peças mais lentas      | divisores                   | DIV a cada 256 T-cycles; PPU a cada linha de 456 |

## 13. Resumo da Parte 2

```
   cristal 4.194.304 Hz (2²²) = 1 T-cycle ≈ 238 ns
              │
              ├── núcleo SM83: 1 acesso à memória a cada 4 T-cycles (1 M-cycle)
              │                cada instrução gasta um número fixo de T-cycles
              │
              ├── PPU: 1 dot por T-cycle, 456 por linha, 154 linhas
              │        = 70224 T-cycles por quadro ≈ 16,74 ms ≈ 59,7 quadros/s
              │
              └── DIV: +1 a cada 256 T-cycles = 16.384 Hz
```

---

# Cenários Gherkin (Game Boy)

Os cenários seguem o mesmo padrão de nomes do capítulo *Stack Pointer (SP)*: `[Ação ou condição] e deve [resultado esperado]`, uma regra por cenário e um Dado com valores concretos. O tempo é sempre medido em T-cycles, nunca em segundos.

```gherkin
# language: pt

Funcionalidade: Contar o tempo em ciclos do Game Boy

  Regra: cada instrução devolve quantos T-cycles gastou. Toda instrução
  gasta um múltiplo de 4 T-cycles.

  Regra: o tempo do emulador é a soma dos T-cycles, não o tempo do
  computador.

  Cenário: Executar uma instrução que não faz nada e deve gastar o tempo de um acesso à memória
    Dado que o PC vale 0x0100
    E que o endereço 0x0100 contém 0x00 (NOP)
    Quando eu executo uma instrução
    Então ela gasta 4 T-cycles
    E o PC vale 0x0101

  Cenário: Executar um salto para um endereço fixo e deve gastar quatro acessos à memória
    Dado que o PC vale 0x0101
    E que os endereços 0x0101, 0x0102 e 0x0103 contêm 0xC3, 0x50 e 0x01 (JP 0x0150)
    Quando eu executo uma instrução
    Então ela gasta 16 T-cycles
    E o PC vale 0x0150

  Cenário: Executar as duas primeiras instruções de um cartucho e deve somar os ciclos das duas
    Dado que o PC vale 0x0100
    E que os endereços de 0x0100 a 0x0103 contêm 0x00, 0xC3, 0x50 e 0x01
    E que o total de T-cycles vale 0
    Quando eu executo duas instruções
    Então o total de T-cycles vale 20
    E o PC vale 0x0150

  Cenário: Executar um opcode que ainda não existe no emulador e deve parar informando o opcode e o endereço
    Dado que o PC vale 0x0150
    E que o endereço 0x0150 contém um opcode ainda não implementado
    Quando eu executo uma instrução
    Então o emulador para
    E informa o opcode e o endereço 0x0150

Funcionalidade: Manter as peças sincronizadas pelo mesmo cristal

  Regra: um quadro dura 70224 T-cycles.

  Cenário: Completar os ciclos de um quadro e deve contar um quadro novo
    Dado que o total de T-cycles do quadro atual vale 70220
    E que o contador de quadros vale 0
    Quando uma instrução de 4 T-cycles é executada
    Então o contador de quadros vale 1
    E o total de T-cycles do quadro atual vale 0

  Cenário: Passar do fim de um quadro e deve levar a sobra para o quadro seguinte
    Dado que o total de T-cycles do quadro atual vale 70216
    Quando uma instrução de 16 T-cycles é executada
    Então o contador de quadros aumenta 1
    E o total de T-cycles do quadro atual vale 8
```

O último cenário garante que a sobra não se perde: os ciclos que passam do fim de um quadro já contam para o quadro seguinte.

Cenários para os capítulos do timer e do vídeo: o DIV somando 1 a cada 256 T-cycles e a linha da tela mudando a cada 456 T-cycles.
