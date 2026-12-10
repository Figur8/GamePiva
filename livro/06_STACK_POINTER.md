# Stack Pointer (SP)

Este documento está dividido em duas partes:

- **Parte 1: o conceito geral.** O que é uma pilha, o que é o SP e como isso funciona em qualquer CPU. Nesta parte não aparece nenhum endereço nem registrador do Game Boy.
- **Parte 2: o SP no Game Boy clássico.** Como a CPU do Game Boy (SM83) implementa a pilha, com endereços reais, instruções, ciclos e cenários de teste.

Se um trecho da Parte 1 citar `0xFFFE`, `BC` ou `.gb`, ele está no lugar errado.

---

# PARTE 1: Stack pointer em geral

## 1. O que é uma pilha

Uma pilha é uma estrutura **LIFO** (*Last In, First Out*): o último item a entrar é o primeiro a sair. Pense numa pilha de pratos: você só coloca um prato novo sobre os outros e só tira o prato que foi colocado por último.

Ela tem duas operações:

- **PUSH**: guarda um item.
- **POP**: recupera o item mais recente e o remove da pilha.

```
   PUSH 1      PUSH 2      PUSH 3      POP -> 3    POP -> 2
                           ┌───┐
               ┌───┐       │ 3 │
   ┌───┐       │ 2 │       │ 2 │       ┌───┐
   │ 1 │       │ 1 │       │ 1 │       │ 2 │       ┌───┐
   └───┘       └───┘       └───┘       │ 1 │       │ 1 │
                                       └───┘       └───┘
```

Na CPU, a pilha **não é um hardware separado**. Ela é só uma região da memória comum. Nada na memória marca onde a pilha começa ou termina: quem decide isso é o software (o sistema operacional, o código de boot ou o próprio programa), definindo o valor inicial do SP.

## 2. Para que a pilha serve

1. **Guardar o endereço de retorno das funções.** Quando uma função chama outra, que chama outra, cada uma precisa saber para onde voltar. A pilha guarda esses endereços na ordem certa, e por isso funções podem chamar funções (e até a si mesmas, em recursão).

   ```
   main chama A, A chama B:

   pilha: [volta para main]                    <- dentro de A
   pilha: [volta para main][volta para A]      <- dentro de B
   B termina, recupera "volta para A"
   pilha: [volta para main]                    <- de volta em A
   A termina, recupera "volta para main"
   pilha: (vazia)                              <- de volta em main
   ```

2. **Guardar registradores temporariamente.** Se uma função precisa usar um registrador que contém algo importante, ela guarda o valor na pilha, usa o registrador e depois recupera o valor original.

3. **Guardar variáveis locais e parâmetros.** Em C, uma variável declarada dentro de uma função normalmente vive na pilha (o compilador pode também mantê-la só num registrador). O conjunto de dados de uma chamada (parâmetros, variáveis locais, endereço de retorno) é chamado de *stack frame*.

4. **Atender interrupções.** Quando o hardware interrompe o programa, a CPU guarda onde estava para poder voltar depois.

## 3. PC versus SP: o SP não guarda comandos

Esta é a confusão mais comum.

- Os **comandos** (as instruções) ficam na memória de programa, em sequência.
- O **PC** (*Program Counter*) guarda o endereço do **próximo comando** a executar.
- O **SP** (*Stack Pointer*) guarda o endereço que marca **onde está a pilha agora**.
- A pilha guarda **dados**: endereços de retorno, valores de registradores, variáveis locais.

O SP guarda só um endereço. Os dados ficam na memória, no lugar para onde o SP aponta.

```
     Memória de programa             Memória de dados (pilha)
   ┌─────────────────────────┐      ┌─────────────────────────┐
   │ 0x1000: CHAMA 0x2000    │<- PC │ 0x8000:  ??             │<- SP
   │ 0x1003: SOMA ...        │      │ 0x7FFF:  ??             │
   │ 0x1005: ...             │      │ 0x7FFE:  ??             │
   └─────────────────────────┘      └─────────────────────────┘

   PC = "qual comando eu executo agora"
   SP = "onde está a pilha agora"
```

(Os endereços e o nome `CHAMA` são de uma CPU fictícia.)

Não existe "desfazer comandos". A pilha não é um histórico de instruções. É um lugar para **guardar valores temporariamente**.

## 4. Convenções: para onde a pilha cresce e para onde o SP aponta

Cada CPU responde a duas perguntas de um jeito:

**Pergunta 1: a pilha cresce para endereços menores ou maiores?**

- *Descending* (para baixo): PUSH diminui o SP. É o caso mais comum.
- *Ascending* (para cima): PUSH aumenta o SP.

**Pergunta 2: o SP aponta para o último item guardado ou para a próxima posição livre?**

- *Full*: o SP aponta para o **item mais recente**. O PUSH primeiro move o SP e depois escreve.
- *Empty*: o SP aponta para a **próxima posição livre**. O PUSH primeiro escreve e depois move o SP.

```
   FULL DESCENDING                  EMPTY DESCENDING

   0x0103  item antigo              0x0103  item antigo
   0x0102  item recente  <- SP      0x0102  item recente
   0x0101  (livre)                  0x0101  (livre)       <- SP
```

| CPU           | Cresce para | Tipo  | SP aponta para        | Observação                                |
|---------------|-------------|-------|-----------------------|-------------------------------------------|
| x86 (ESP/RSP) | baixo       | full  | item mais recente     |                                           |
| ARM (SP)      | baixo       | full  | item mais recente     | convenção padrão (AAPCS)                  |
| Z80 (SP)      | baixo       | full  | item mais recente     |                                           |
| 6502 (S)      | baixo       | empty | próxima posição livre | S tem 8 bits; pilha fixa em 0x0100–0x01FF |
| 8051 (SP)     | cima        | full  | item mais recente     |                                           |

Por isso, a frase "o SP aponta para o item mais recente" só vale para pilhas *full*. É uma característica de cada CPU, não a definição de SP.

### Adendo: o valor inicial do SP é uma borda, não uma caixinha

Numa pilha *full descending*, o PUSH desce o SP **antes** de gravar. Por isso o valor inicial do SP é o endereço **logo depois do fim** da área da pilha, e esse endereço nunca é gravado pela pilha. Ele marca o limite, como o tampo da mesa debaixo de uma pilha de pratos: nenhum prato fica dentro do tampo.

```
   área da pilha: 0x7F00 até 0x7FFF (256 bytes)
   SP inicial:    0x8000   <- fora da área: marca onde ela termina

   1º PUSH: SP desce para 0x7FFF e grava; desce para 0x7FFE e grava
```

Não há desperdício: os 256 bytes da área são todos usados, e o endereço inicial simplesmente não pertence a ela. É a mesma ideia de um ponteiro para o fim de um array em C: num array de 10 elementos, `&v[10]` marca o fim, mas `v[10]` não é um elemento. No x86, o sistema operacional faz isso ao preparar um programa: coloca o RSP logo acima da região reservada para a pilha.

Na convenção *empty* (como no 6502), o PUSH grava primeiro e desce depois, então o endereço inicial **é** usado. As duas convenções aproveitam todos os bytes; muda só onde fica o limite.

## 5. Onde fica o endereço de retorno

Toda CPU tem uma instrução para **chamar** uma função e outra para **voltar** dela. A diferença está em onde o endereço de retorno é guardado.

**Na pilha** (x86, Z80, 6502): a chamada faz um PUSH do endereço da próxima instrução e salta. O retorno faz um POP para o PC.

```
   CHAMADA  =  PUSH (endereço da próxima instrução)  +  PC = destino
   RETORNO  =  POP para o PC
```

**Num registrador** (ARM, RISC-V, MIPS): a chamada (`BL` no ARM, `JAL` no RISC-V e no MIPS) guarda o endereço de retorno num registrador chamado *link register*, sem tocar na pilha. O retorno salta para o endereço desse registrador.

```
   CHAMADA  =  LR = endereço da próxima instrução  +  PC = destino
   RETORNO  =  PC = LR
```

No segundo modelo, uma função que não chama nenhuma outra nem usa a pilha. Uma função que chama outra precisa guardar o LR na pilha antes, senão a segunda chamada sobrescreve o endereço de volta.

A chamada também não copia código: ela só muda o PC e guarda o caminho de volta.

## 6. Endianness: em que ordem os bytes ficam na memória

Um valor de 16 bits ocupa dois bytes. Endianness diz **em qual endereço fica cada byte**:

- **Little-endian**: o byte menos significativo fica no endereço menor. Ex.: x86, Z80, 6502, e o ARM na configuração usual.
- **Big-endian**: o byte mais significativo fica no endereço menor. Ex.: Motorola 68000.

```
   Valor 0x1234 guardado a partir do endereço 0x0100

   little-endian            big-endian
   0x0101  12               0x0101  34
   0x0100  34               0x0100  12
```

Endianness diz **onde** cada byte termina. A **ordem em que** a CPU grava os dois bytes (primeiro o alto ou primeiro o baixo) é outro detalhe, que varia de CPU para CPU.

## 7. Riscos da pilha

- **Estouro (*stack overflow*)**: a pilha cresce até invadir uma região com outros dados, que são sobrescritos. CPUs simples não avisam. Em computadores com sistema operacional, normalmente existe uma página de memória de proteção, e o programa é encerrado (é o *segmentation fault* de uma recursão infinita em C).
- **POP sem PUSH (*underflow*)**: o programa recupera dados que não guardou e lê lixo.
- **Desbalanceamento**: cada PUSH precisa de um POP correspondente antes do retorno da função. Se sobrar ou faltar um item, o retorno lê o valor errado como endereço e o programa salta para um lugar qualquer.
- **POP não apaga**: recuperar um item só move o SP. Os bytes continuam na memória até alguém sobrescrevê-los. Não dá para depender deles, porque o próximo PUSH (ou uma interrupção) pode sobrescrevê-los a qualquer momento.

## 8. Resumo da Parte 1

```
   Software define o SP inicial (início da região da pilha)
              │
              ▼
   ┌── PUSH / chamada / interrupção ──> SP anda, dados são escritos
   │          │
   │          ▼
   │   POP / retorno ─────────────────> SP volta, dados são lidos
   │          │                          (mas continuam na memória)
   │          ▼
   └──── repete ...
```

---

# PARTE 2: o SP no Game Boy clássico (SM83)

## 9. Características do SP no SM83

A CPU do Game Boy (SM83, parente do Z80) segue o modelo mais comum:

- O SP tem **16 bits** e pode apontar para qualquer um dos 65.536 endereços.
- A pilha é **full descending**: cresce para endereços menores, e o SP aponta para o item mais recente.
- Os valores são **little-endian**.
- O endereço de retorno vai **sempre para a pilha**. Não existe link register.
- O hardware mexe no SP sozinho quando atende uma interrupção.

**Onde a pilha fica.** Não há região fixa. O boot ROM executa `LD SP, 0xFFFE`, e é com esse valor que o jogo começa.

```
   Mapa de memória (parte alta)

   0xFFFF        IE: registrador de interrupções habilitadas (NÃO é RAM)
   0xFF80-0xFFFE HRAM: 127 bytes de RAM rápida     <- SP = 0xFFFE após o boot
   0xFF00-0xFF7F registradores de I/O
   ...
   0xC000-0xDFFF WRAM: 8 KB de RAM de trabalho
   0xA000-0xBFFF RAM externa (no cartucho, se existir)
```

Como a pilha é *full descending*, o `0xFFFE` é a borda (veja o adendo da seção 4): a pilha nunca grava nele, e o primeiro PUSH escreve em `0xFFFD` e `0xFFFC`, dentro da HRAM, sem tocar no IE.

O byte `0xFFFE` fica fora da pilha, mas não se perde: continua sendo HRAM, que o jogo pode usar. Começar com o SP em `0xFFFF` também funcionaria sem tocar no IE, e aproveitaria esse byte para a pilha; o motivo de o boot ROM escolher `0xFFFE` não é documentado.

Como a HRAM tem só 127 bytes, muitos jogos movem a pilha para a WRAM logo no início, com `LD SP, nn` (por exemplo, para o fim da WRAM, em `0xE000`, de modo que o primeiro item fique em `0xDFFF` e `0xDFFE`).

## 10. O que muda em relação ao caso geral

| Aspecto             | Em geral                         | No SM83                              |
|---------------------|----------------------------------|--------------------------------------|
| Convenção           | varia (seção 4)                  | full descending                      |
| Endereço de retorno | pilha ou link register           | sempre na pilha                      |
| Tamanho do item     | depende da CPU                   | sempre 2 bytes (um par)              |
| SP como operando    | no x86, registrador de uso geral | só em instruções próprias (seção 11) |
| Estouro             | em PCs, o sistema detecta        | sem aviso: sobrescreve os vizinhos   |

Curiosidade para o futuro: no Game Boy clássico existe o *OAM bug*. Se um registrador de 16 bits (incluindo o SP, em PUSH e POP) for incrementado ou decrementado apontando para a região `0xFE00`–`0xFEFF` em certo momento do desenho da tela, a memória dos sprites é corrompida. Só importa quando o emulador chegar ao vídeo.

## 11. Instruções que usam o SP

Ciclos em T-cycles (4 T-cycles = 1 M-cycle). Nas versões condicionais, o primeiro número é quando a condição é verdadeira e o segundo quando é falsa.

**Escrevem na pilha** (SP desce 2)

| Instrução    | O que faz                            |  Ciclos |
|--------------|--------------------------------------|--------:|
| PUSH rr      | guarda um par de registradores       |      16 |
| CALL nn      | guarda o endereço de retorno e salta |      24 |
| CALL cc, nn  | idem, se a condição for verdadeira   | 24 / 12 |
| RST n        | CALL de 1 byte para endereço fixo    |      16 |
| interrupção  | o hardware guarda o PC e salta       |      20 |

**Leem da pilha** (SP sobe 2)

| Instrução    | O que faz                            |  Ciclos |
|--------------|--------------------------------------|--------:|
| POP rr       | recupera um par de registradores     |      12 |
| RET          | recupera o endereço e volta          |      16 |
| RET cc       | idem, se a condição for verdadeira   |  20 / 8 |
| RETI         | RET que também liga as interrupções  |      16 |

**Mudam o SP sem tocar na pilha**

| Instrução    | O que faz                            |  Ciclos |
|--------------|--------------------------------------|--------:|
| LD SP, nn    | SP recebe um valor fixo              |      12 |
| LD SP, HL    | SP recebe HL                         |       8 |
| ADD SP, e8   | SP recebe SP + valor com sinal       |      16 |
| INC SP       | SP + 1                               |       8 |
| DEC SP       | SP - 1                               |       8 |

**Leem o SP sem mudá-lo**

| Instrução    | O que faz                            |  Ciclos |
|--------------|--------------------------------------|--------:|
| LD (nn), SP  | grava o SP na memória (2 bytes)      |      20 |
| LD HL, SP+e8 | HL recebe SP + valor com sinal       |      12 |
| ADD HL, SP   | HL recebe HL + SP                    |       8 |

`ADD SP, e8` e `LD HL, SP+e8` são as únicas que alteram flags: Z e N viram 0, e H e C são calculados como se fosse uma soma sem sinal do byte baixo do SP com `e8`. Isso costuma gerar bugs em emuladores, então vale um teste próprio quando você chegar nelas.

## 12. PUSH e POP

PUSH e POP sempre usam um **par** de registradores: AF, BC, DE ou HL. Não existe PUSH nem POP de um registrador só.

- `PUSH rr`: `rr` é a origem. Os dois bytes do par são copiados para a pilha.
- `POP rr`: `rr` é o destino. Os dois bytes lidos da pilha são gravados nele.

**Ordem dos passos no PUSH:**

1. SP desce 1. Grava o byte **alto** (B, D, H ou A).
2. SP desce 1. Grava o byte **baixo** (C, E, L ou F).

**Ordem dos passos no POP:**

1. Lê o byte no SP e grava no registrador **baixo**. SP sobe 1.
2. Lê o byte no SP e grava no registrador **alto**. SP sobe 1.

```
   PUSH BC (B = 0x12, C = 0x34)

   ANTES                     DEPOIS
   0xFFFE  -- <- SP          0xFFFE  --
   0xFFFD  --                0xFFFD  12  (B, alto)
   0xFFFC  --                0xFFFC  34  (C, baixo)  <- SP


   POP DE (lendo o que o PUSH BC deixou)

   ANTES                     DEPOIS
   0xFFFE  --                0xFFFE  --              <- SP
   0xFFFD  12                0xFFFD  12  (continua lá)
   0xFFFC  34 <- SP          0xFFFC  34  (continua lá)

   E = 0x34 (lido primeiro), D = 0x12 (lido depois), DE = 0x1234
```

O byte alto ficou no endereço maior e o baixo no menor: é o little-endian da seção 6.

O par do POP não precisa ser o mesmo do PUSH. `PUSH BC` seguido de `POP DE` é uma forma comum de copiar BC para DE. Se a ideia é recuperar o valor original no mesmo lugar, aí sim o par tem que ser o mesmo.

**Atenção com `POP AF`:** os 4 bits baixos de F não existem no hardware e sempre valem zero. Se a pilha tiver `0xFF` no byte que vai para F, F recebe `0xF0`.

### Adendo: separar e juntar os bytes do par

O PUSH recebe um par de 16 bits e precisa gravar dois bytes; o POP lê dois bytes e precisa montar o par. O emulador usa o que está em dois documentos:

- **As operações de bits** estão no `01_BITS_E_BYTES.md`. Para separar no PUSH (seção 11), o byte alto é `(uint8_t)(par >> 8)` e o baixo é `(uint8_t)par`. Para juntar no POP, o par é `(alto << 8) | baixo`. No `POP AF`, o byte que vai para o F passa por `& 0xF0` (seção 10, flags).
- **A ordem dos bytes na memória** está no `02_ENDIANNESS.md`. O alto vai para `SP - 1` e o baixo para `SP - 2`, então o baixo termina no endereço menor (little-endian), mesmo sendo gravado depois. No POP, o byte em `SP` é o baixo e o byte em `SP + 1` é o alto.

A implementação atual do `stack_push` e a tabela da memória depois de empilhar o AF e o BC estão na seção 11.1 do `01_BITS_E_BYTES.md`.

## 13. CALL, RET, RST, RETI e interrupções

Pense no programa como um livro sendo lido. O PC é o dedo que aponta a linha atual.

- **`CALL nn`**: "guarde onde eu estou e vá executar a sub-rotina em `nn`".
- **`RET`**: "a sub-rotina terminou, volte para onde você estava".

```
   ROM
   0x0150  CALL 0x0400   (3 bytes: 0x0150, 0x0151, 0x0152)
   0x0153  LD A, 5       <- o programa volta aqui depois

   0x0400  LD B, 1       <- a função começa aqui
   0x0402  LD C, 2
   0x0404  RET           <- a função termina e volta para 0x0153
```

O endereço guardado é o da instrução **seguinte** ao CALL. Como o CALL ocupa 3 bytes, é `0x0150 + 3 = 0x0153`.

```
   CALL 0x0400 (SP = 0xFFFE, PC = 0x0150)
     1. Empilha 0x0153 como num PUSH:
          RAM[0xFFFD] = 0x01  (byte alto)
          RAM[0xFFFC] = 0x53  (byte baixo)
          SP = 0xFFFC
     2. PC = 0x0400

   ... a função roda ...

   RET (SP = 0xFFFC)
     1. Desempilha como num POP: lê 0x53, depois 0x01
          SP = 0xFFFE
     2. PC = 0x0153
```

Variações:

- **`CALL cc, nn` e `RET cc`**: só executam se a condição for verdadeira. As condições são Z, NZ, C e NC (flag zero ligada ou desligada, flag carry ligada ou desligada).
- **`RST n`**: um CALL de 1 byte para um dos 8 endereços fixos `0x00`, `0x08`, `0x10`, `0x18`, `0x20`, `0x28`, `0x30` e `0x38`. Como ocupa 1 byte, o endereço de retorno é PC + 1.
- **Interrupções**: quando uma interrupção é atendida, o hardware desliga as interrupções (IME = 0), empilha o PC atual e salta para o endereço fixo dela: `0x40` (VBlank), `0x48` (LCD STAT), `0x50` (Timer), `0x58` (Serial) ou `0x60` (Joypad).
- **`RETI`**: um RET que também religa as interrupções (IME = 1). É como a rotina de interrupção volta.

## 14. Ciclo de vida com endereços reais

### Fase 1: boot

```
   SP = 0xFFFE

   0xFFFF  IE   (registrador de interrupções, não faz parte da pilha)
   0xFFFE  --   <- SP (nada guardado ainda)
   0xFFFD  --
```

### Fase 2: o jogo move a pilha (opcional, mas comum)

```
   LD SP, 0xE000   -> o primeiro PUSH vai escrever em 0xDFFF e 0xDFFE
```

### Fase 3: PUSH, POP, CALL e RET

Como nas seções 12 e 13.

### Fase 4: estouro

Se a pilha descer até uma região com dados do jogo, esses dados são sobrescritos sem aviso.

```
   SP = 0xC102
   0xC101  55   <- dado do jogo
   0xC100  66   <- dado do jogo

   PUSH BC (BC = 0xAABB):
     0xC101 recebe AA  -> o 55 some
     0xC100 recebe BB  -> o 66 some
     SP = 0xC100
```

### Fase 5: a volta pelo fim da memória

O SP é um número de 16 bits. Se ele estiver em `0x0000` e descer, vai para `0xFFFF`. No Game Boy, isso significa escrever no registrador IE e mudar quais interrupções estão habilitadas. Um jogo correto nunca faz isso, mas o emulador precisa se comportar como o hardware.

```
   SP = 0x0000, PUSH BC (BC = 0x1234):
     0xFFFF (IE) recebe 12
     0xFFFE      recebe 34
     SP = 0xFFFE
```

## 15. Resumo da Parte 2

```
   BOOT ──> SP = 0xFFFE (HRAM)
              │
              ▼
   (jogo pode fazer LD SP, nn para usar a WRAM)
              │
              ▼
   ┌── PUSH / CALL / RST / interrupção ──> SP - 2, alto em SP+1, baixo em SP
   │          │
   │          ▼
   │   POP / RET / RETI ─────────────────> baixo lido primeiro, SP + 2
   │          │
   │          ▼
   └──── repete ...
```

---

# Cenários Gherkin (Game Boy)

Os cenários descrevem o comportamento esperado do SM83. Cada um pode virar um teste em C.

## Padrão de nomes dos cenários

Estrutura obrigatória:

    [Ação ou condição] e deve [resultado esperado]

Regras:

1. O nome deve dizer o que é feito e o que se espera, sem precisar ler os passos.
2. Linguagem de negócio: nada de nomes de registradores, endereços ou mecanismo interno.
3. Uma regra por cenário. Se o nome ficar com vários "e", divida em cenários.
4. Se houver variação de regra, a condição vai no próprio nome.
5. Evite palavras de direção ambíguas como "topo", "fundo", "em cima" ou "embaixo". Diga o que o item é (por exemplo, "item mais recente") ou onde o valor vai parar (por exemplo, "ao par DE").
6. Cada cenário é isolado. O Dado descreve apenas o estado de partida, com valores concretos. Ele não cita resultados de outros cenários, nem como o estado foi produzido.
7. Os dois bytes de um valor de 16 bits devem ser diferentes (por exemplo, `0x1234`, nunca `0x1111`). Assim, um teste pega o erro de inverter o byte alto com o baixo.
8. A memória nunca está "vazia": sempre tem algum byte. O Dado informa um valor concreto, diferente do esperado, para provar que ele foi sobrescrito.

## O que os testes conseguem verificar

Os cenários verificam o estado **depois** da instrução: registradores, SP e memória. É isso que um teste em C consegue observar depois de chamar a função da instrução.

A ordem em que os bytes são gravados (alto antes do baixo) está descrita na seção 12, mas não aparece nos cenários. Para testá-la, seria preciso que o módulo de memória registrasse cada escrita numa lista. Vale fazer isso só se um dia for necessário (por exemplo, para o OAM bug).

```gherkin
# language: pt

Funcionalidade: Guardar e recuperar valores na pilha do Game Boy

  Regra: a pilha cresce para endereços menores. O SP aponta para o byte
  do item mais recente. Guardar um item diminui o SP em 2; recuperar
  aumenta o SP em 2.

  Regra: cada item tem 2 bytes. O byte alto fica no endereço maior e o
  byte baixo no endereço menor.

  Cada cenário é independente: o Dado descreve todo o estado necessário.

  Cenário: Guardar um par de valores e deve registrá-lo como o item mais recente da pilha
    Dado que o SP está em 0xFFFE
    E que BC vale 0x1234
    E que as caixinhas 0xFFFD e 0xFFFC contêm 0xFF
    Quando eu executo PUSH BC
    Então a caixinha 0xFFFD contém 0x12
    E a caixinha 0xFFFC contém 0x34
    E o SP está em 0xFFFC
    E BC continua valendo 0x1234

  Cenário: Recuperar o item mais recente da pilha e deve devolver seus dois valores ao par DE
    Dado que o SP está em 0xFFFC
    E que DE vale 0x0000
    E que a caixinha 0xFFFC contém 0x34
    E que a caixinha 0xFFFD contém 0x12
    Quando eu executo POP DE
    Então DE vale 0x1234
    E o SP está em 0xFFFE
    E as caixinhas 0xFFFC e 0xFFFD continuam com 0x34 e 0x12

  Cenário: Recuperar de uma pilha com dois itens e deve devolver o último que entrou ao par HL
    Dado que o SP está em 0xFFFA
    E que a caixinha 0xFFFA contém 0x44
    E que a caixinha 0xFFFB contém 0x33
    E que a caixinha 0xFFFC contém 0x22
    E que a caixinha 0xFFFD contém 0x11
    E que HL vale 0x0000
    Quando eu executo POP HL
    Então HL vale 0x3344
    E o SP está em 0xFFFC

  Cenário: Recuperar dois itens seguidos e deve devolvê-los na ordem inversa em que foram guardados
    Dado que o SP está em 0xFFFA
    E que a caixinha 0xFFFA contém 0x44
    E que a caixinha 0xFFFB contém 0x33
    E que a caixinha 0xFFFC contém 0x22
    E que a caixinha 0xFFFD contém 0x11
    E que HL e DE valem 0x0000
    Quando eu executo POP HL
    E eu executo POP DE
    Então HL vale 0x3344
    E DE vale 0x1122
    E o SP está em 0xFFFE

  Cenário: Recuperar um item para o acumulador e as flags e deve descartar os quatro bits menos significativos das flags
    Dado que o SP está em 0xFFFC
    E que a caixinha 0xFFFC contém 0xFF
    E que a caixinha 0xFFFD contém 0x12
    E que AF vale 0x0000
    Quando eu executo POP AF
    Então A vale 0x12
    E F vale 0xF0
    E o SP está em 0xFFFE

  Cenário: Chamar uma função e deve guardar na pilha o endereço da próxima instrução
    Dado que o SP está em 0xFFFE
    E que o PC vale 0x0150
    E que a instrução em 0x0150 é CALL 0x0400 (3 bytes)
    E que as caixinhas 0xFFFD e 0xFFFC contêm 0xFF
    Quando eu executo CALL 0x0400
    Então a caixinha 0xFFFD contém 0x01
    E a caixinha 0xFFFC contém 0x53
    E o SP está em 0xFFFC
    E o PC vale 0x0400

  Cenário: Terminar uma função e deve continuar a execução no endereço guardado na pilha
    Dado que o SP está em 0xFFFC
    E que o PC vale 0x0404
    E que a caixinha 0xFFFC contém 0x53
    E que a caixinha 0xFFFD contém 0x01
    Quando eu executo RET
    Então o PC vale 0x0153
    E o SP está em 0xFFFE

  Cenário: Mudar a posição da pilha e deve passar a apontar para o novo endereço sem alterar a memória
    Dado que o SP está em 0xFFFE
    E que a caixinha 0xFFFD contém 0x12
    E que a caixinha 0xFFFC contém 0x34
    Quando eu executo LD SP, 0xE000
    Então o SP está em 0xE000
    E as caixinhas 0xFFFD e 0xFFFC continuam com 0x12 e 0x34

  Cenário: Guardar um par com a pilha no início da memória e deve continuar no fim da memória
    Dado que o SP está em 0x0000
    E que BC vale 0x1234
    E que a caixinha 0xFFFF (registrador de interrupções) contém 0x00
    E que a caixinha 0xFFFE contém 0xFF
    Quando eu executo PUSH BC
    Então a caixinha 0xFFFF contém 0x12
    E a caixinha 0xFFFE contém 0x34
    E o SP está em 0xFFFE

  Cenário: Recuperar um par no fim da memória e deve continuar no início da memória
    Dado que o SP está em 0xFFFE
    E que DE vale 0x0000
    E que a caixinha 0xFFFE contém 0x34
    E que a caixinha 0xFFFF contém 0x12
    Quando eu executo POP DE
    Então DE vale 0x1234
    E o SP está em 0x0000

  Cenário: Guardar um par ao lado de dados do jogo e deve sobrescrever esses dados
    Dado que o SP está em 0xC102
    E que BC vale 0xAABB
    E que a caixinha 0xC101 contém 0x55
    E que a caixinha 0xC100 contém 0x66
    Quando eu executo PUSH BC
    Então a caixinha 0xC101 contém 0xAA, e o 0x55 foi perdido
    E a caixinha 0xC100 contém 0xBB, e o 0x66 foi perdido
    E o SP está em 0xC100
```

Cenários para depois, quando existirem as partes do emulador de que dependem: `RST n`, `CALL cc` e `RET cc` (precisam das flags), `RETI` e o atendimento de interrupções (precisam do IME e do registrador IF), e `ADD SP, e8` e `LD HL, SP+e8` (precisam do cálculo das flags H e C).

## Referências

- [Pan Docs: Memory Map](https://gbdev.io/pandocs/Memory_Map.html), para HRAM, WRAM e o registrador IE em `0xFFFF`.
- [Pan Docs: Power Up Sequence](https://gbdev.io/pandocs/Power_Up_Sequence.html), para o SP valendo `0xFFFE` depois do boot.
- [Pan Docs: CPU Instruction Set](https://gbdev.io/pandocs/CPU_Instruction_Set.html), para PUSH, POP, CALL, RET, RST e os ciclos de cada uma.
- [Pan Docs: Interrupts](https://gbdev.io/pandocs/Interrupts.html), para o IME e os endereços fixos de cada interrupção.
- [Pan Docs: OAM Corruption Bug](https://gbdev.io/pandocs/OAM_Corruption_Bug.html), para o *OAM bug* citado na seção 10.
- [Tabela de opcodes do SM83 (gbdev)](https://gbdev.io/gb-opcodes/optables/), para os bytes e os ciclos de cada instrução numa tabela só.
- `01_BITS_E_BYTES.md` e `02_ENDIANNESS.md`, para separar e juntar os bytes do par e para a ordem deles na memória.
