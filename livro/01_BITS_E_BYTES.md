# Bits, bytes e operações de bits

Este documento está dividido em duas partes, no mesmo formato do `06_STACK_POINTER.md`:

- **Parte 1: o conceito geral.** Bits, bytes, hexadecimal e as seis operações de bits, cada uma com o motivo de existir e exemplos de uso em BDD. Nesta parte não aparece nenhum endereço nem registrador do Game Boy.
- **Parte 2: no Game Boy clássico.** As operações de bits que já apareceram no projeto, as flags do registrador F e como separar e juntar os dois bytes de uma word.

A ordem dos bytes na memória (big-endian e little-endian) tem um documento próprio: `02_ENDIANNESS.md`.

Se um trecho da Parte 1 citar `0xFFFE`, `AF` ou `.gb`, ele está no lugar errado.

---

# PARTE 1: Bits e bytes em geral

## 1. Bit, nibble, byte e word

Um **bit** é a menor informação que existe: 0 ou 1, desligado ou ligado. Os outros tamanhos são grupos de bits:

| Nome   | Bits | Valores possíveis | Tipo em C  |
|--------|------|-------------------|------------|
| bit    | 1    | 0 ou 1            | —          |
| nibble | 4    | 0 a 15            | —          |
| byte   | 8    | 0 a 255           | `uint8_t`  |
| word   | 16   | 0 a 65.535        | `uint16_t` |

"Word" muda de significado conforme a máquina: em CPUs de 32 bits costuma ser 32 bits. Neste documento, word sempre quer dizer 16 bits.

Os bits são numerados da direita para a esquerda, começando em 0. O bit 0 é o **menos significativo** (vale 1) e, num byte, o bit 7 é o **mais significativo** (vale 128):

```
bit:     7   6   5   4   3   2   1   0
valor: 128  64  32  16   8   4   2   1

1011 0000 = 128 + 32 + 16 = 176
```

## 2. Hexadecimal: por que todo mundo usa

Em binário, um byte ocupa 8 dígitos (`10110000`), difícil de ler e fácil de errar. Em decimal (`176`), não dá para ver quais bits estão ligados sem fazer conta. O **hexadecimal** (base 16) resolve os dois problemas: **cada dígito hexadecimal corresponde a exatamente 4 bits**.

| Hex | Binário | Decimal | Hex | Binário | Decimal |
|-----|---------|---------|-----|---------|---------|
| 0   | 0000    | 0       | 8   | 1000    | 8       |
| 1   | 0001    | 1       | 9   | 1001    | 9       |
| 2   | 0010    | 2       | A   | 1010    | 10      |
| 3   | 0011    | 3       | B   | 1011    | 11      |
| 4   | 0100    | 4       | C   | 1100    | 12      |
| 5   | 0101    | 5       | D   | 1101    | 13      |
| 6   | 0110    | 6       | E   | 1110    | 14      |
| 7   | 0111    | 7       | F   | 1111    | 15      |

Converter vira só trocar cada grupo de 4 bits pelo seu dígito, sem conta:

```
binário:  1011 0000      0001 0010 0011 0100
hex:         B    0         1    2    3    4
          = 0xB0         = 0x1234
```

Consequências práticas:

- **Um byte tem sempre 2 dígitos hex** (`0x00` a `0xFF`) e uma word tem 4 (`0x0000` a `0xFFFF`). Só de olhar, dá para saber o tamanho do valor.
- **Cada dígito é um nibble.** Em `0xB0`, o nibble alto é `B` e o baixo é `0`.
- **Máscaras ficam legíveis.** `0xF0` é "os 4 bits de cima", `0x0F` é "os 4 de baixo", `0xFF` é "o byte inteiro". Em decimal, seriam 240, 15 e 255, que não dizem nada.
- **Os dois bytes de uma word aparecem separados no texto.** Em `0x12B0`, o byte alto é `12` e o baixo é `B0`. Em decimal (4784), não dá para ver isso.

Em C, um número hexadecimal começa com `0x`. O `0b` para binário (`0b10110000`) só entrou oficialmente no C23; no `-std=c11`, o GCC aceita como extensão.

## 3. Números negativos: complemento de dois

Bits não têm sinal. Um número é negativo ou positivo conforme a forma como o programa interpreta os bits. A convenção usada em quase todo computador é o **complemento de dois**: com N bits, os valores dão a volta num círculo, e o número antes do 0 é o "todos os bits ligados".

```
4 bits:   0000 = 0
          0001 = 1
          ...
          1111 = 15 sem sinal, ou -1 com sinal
          1110 = 14 sem sinal, ou -2 com sinal
```

O `-1` é o número que, somado com 1, dá 0: `1111 + 0001 = 1 0000`, e o bit que não cabe é descartado. Por isso, em 16 bits, `-1` tem os mesmos bits de `0xFFFF`, e `-2` tem os de `0xFFFE`.

Em C, converter um negativo para um tipo sem sinal mantém esses bits (o padrão descreve isso como "somar 65.536 até caber"). É o que faz `uint16_t x = -1;` valer `0xFFFF`.

## 4. Por que operar em bits

Um byte não precisa guardar um número só. Muitas vezes ele guarda **várias informações pequenas lado a lado**: oito interruptores de liga e desliga, ou dois pedaços de 4 bits, ou as partes de uma cor. As operações de bits são as ferramentas para mexer em **um pedaço sem estragar os outros**:

| Quero...                                     | Operação           | Imagem                     |
|----------------------------------------------|--------------------|----------------------------|
| saber se um interruptor está ligado          | `&` (E)            | olhar por um furo no papel |
| ficar só com um pedaço                       | `&` (E)            | peneira                    |
| ligar um interruptor sem mexer nos outros    | `\|` (OU)          | acender uma luz a mais     |
| juntar pedaços num valor só                  | `\|` com `<<`      | encaixar peças             |
| desligar um interruptor sem mexer nos outros | `&` com `~` (NÃO)  | apagar uma luz só          |
| inverter interruptores escolhidos            | `^` (OU exclusivo) | botão de liga e desliga    |
| colocar um pedaço na posição certa           | `<<`               | empurrar para a esquerda   |
| trazer um pedaço de cima para poder ler      | `>>`               | puxar para a direita       |

Os exemplos desta parte usam duas situações do dia a dia de quem programa:

- **Permissões de arquivo** (como no Linux): 3 bits num número, ler = `4` (`100`), escrever = `2` (`010`), executar = `1` (`001`). O valor `5` (`101`) quer dizer "pode ler e executar".
- **Cores** no formato `0xRRGGBB`: 8 bits de vermelho, 8 de verde e 8 de azul num valor só. A cor `0x3366CC` tem vermelho `33`, verde `66` e azul `CC`.

## 5. As seis operações, uma por uma

### 5.1 `&` (E): a peneira

**O que faz:** cada bit do resultado é 1 só se os dois bits forem 1. Onde a máscara tem 0, o resultado vira 0.

```
   1101 1110   (valor)
 & 1111 0000   (máscara)
 = 1101 0000   só passou o que estava embaixo dos 1 da máscara
```

**Por que importa:** é como olhar o valor através de um papel com furos. Você escolhe quais bits quer enxergar (os furos) e todo o resto some. Serve para duas coisas: **perguntar se um bit está ligado** (o resultado é 0 ou não) e **recortar um pedaço** de um valor maior.

```gherkin
Cenário: Verificar uma permissão que não foi concedida e deve dar zero
  Dado as permissões 5, que são ler e executar (101)
  Quando eu aplico a máscara de escrita 2 (010) com &
  Então o resultado é 0, ou seja, escrever não está permitido

Cenário: Verificar uma permissão concedida e deve dar diferente de zero
  Dado as permissões 5 (101)
  Quando eu aplico a máscara de leitura 4 (100) com &
  Então o resultado é 4, ou seja, ler está permitido

Cenário: Recortar a parte azul de uma cor e deve devolver só o azul
  Dado a cor 0x3366CC
  Quando eu aplico a máscara 0xFF com &
  Então o resultado é 0xCC
```

### 5.2 `|` (OU): acender sem apagar

**O que faz:** cada bit do resultado é 1 se algum dos dois for 1.

```
   0100   (valor)
 | 0001   (bit a ligar)
 = 0101   o bit novo acendeu, o que já estava ligado continua
```

**Por que importa:** liga bits **sem desligar os que já estavam ligados**. Se você fizesse uma atribuição comum (`x = 1`), apagaria todo o resto. Também serve para **juntar pedaços** que já estão nas posições certas, desde que eles não se sobreponham.

```gherkin
Cenário: Conceder uma permissão e não deve alterar as outras
  Dado as permissões 4, só ler (100)
  Quando eu aplico a máscara de execução 1 (001) com |
  Então as permissões são 5 (101), ler e executar

Cenário: Conceder uma permissão que já existia e não deve mudar nada
  Dado as permissões 5 (101)
  Quando eu aplico a máscara de leitura 4 (100) com |
  Então as permissões continuam 5 (101)
```

### 5.3 `~` (NÃO): o negativo da foto

**O que faz:** inverte todos os bits: 0 vira 1 e 1 vira 0.

```
 ~ 0000 0010
 = 1111 1101
```

**Por que importa:** sozinho, ele é pouco usado. O uso principal é montar a máscara de **"todos menos este"**, que, combinada com `&`, desliga um bit só e deixa os outros como estavam.

```gherkin
Cenário: Revogar uma permissão e não deve alterar as outras
  Dado as permissões 7, ler, escrever e executar (111)
  Quando eu aplico & com a máscara ~2, que é "todos menos escrever" (101)
  Então as permissões são 5 (101), ler e executar
```

### 5.4 `^` (OU exclusivo): o botão de liga e desliga

**O que faz:** cada bit do resultado é 1 se os dois bits forem **diferentes**.

```
   0101   (valor)
 ^ 0001   (bit a inverter)
 = 0100   o bit escolhido inverteu; os outros ficaram iguais
```

**Por que importa:** **inverte** só os bits escolhidos, como um botão que liga se estiver desligado e desliga se estiver ligado. Aplicar duas vezes a mesma máscara volta ao valor original. E um valor combinado com ele mesmo sempre dá zero, porque todos os bits são iguais.

```gherkin
Cenário: Alternar uma permissão duas vezes e deve voltar ao estado original
  Dado as permissões 5 (101)
  Quando eu aplico ^ com a máscara de execução 1 (001)
  E aplico ^ com a mesma máscara de novo
  Então as permissões voltam a ser 5 (101)

Cenário: Combinar um valor com ele mesmo e deve dar zero
  Dado o valor 0xB7
  Quando eu aplico ^ com o próprio 0xB7
  Então o resultado é 0x00
```

### 5.5 `<<` (deslocar para a esquerda): empurrar para a posição

**O que faz:** anda com todos os bits n casas para a esquerda. Entram zeros pela direita.

```
 0000 0101   (5)
 << 1
 0000 1010   (10)
```

**Por que importa:** serve para **colocar um pedaço na posição certa** antes de juntá-lo com outros. Também é o jeito de **criar a máscara de um bit só**: `1 << n` liga apenas o bit n. E, como cada casa vale o dobro da anterior, deslocar 1 casa para a esquerda multiplica por 2.

```gherkin
Cenário: Deslocar o bit 1 duas casas e deve formar a máscara de leitura
  Dado o valor 1 (001)
  Quando eu desloco 2 casas para a esquerda
  Então o resultado é 4 (100), a máscara de leitura

Cenário: Deslocar um valor uma casa para a esquerda e deve dobrá-lo
  Dado o valor 5
  Quando eu desloco 1 casa para a esquerda
  Então o resultado é 10

Cenário: Montar uma cor a partir das partes e deve encaixar cada uma na sua posição
  Dado o vermelho 0x33, o verde 0x66 e o azul 0xCC
  Quando eu calculo (vermelho << 16) | (verde << 8) | azul
  Então a cor é 0x3366CC
```

### 5.6 `>>` (deslocar para a direita): trazer para baixo

**O que faz:** anda com todos os bits n casas para a direita. Os bits que saem pela direita somem, e entram zeros pela esquerda (em tipos sem sinal).

```
 0000 0111   (7)
 >> 1
 0000 0011   (3)    o bit que saiu pela direita sumiu
```

**Por que importa:** é o caminho de volta do `<<`. Um pedaço que está nas casas de cima não pode ser lido direto: primeiro ele precisa **descer para as casas de baixo**. Deslocar 1 casa para a direita divide por 2, jogando fora o resto.

```gherkin
Cenário: Extrair a parte vermelha de uma cor e deve devolver só o vermelho
  Dado a cor 0x3366CC
  Quando eu desloco 16 casas para a direita
  E aplico a máscara 0xFF com &
  Então o resultado é 0x33

Cenário: Deslocar um valor ímpar uma casa para a direita e deve dividir por dois descartando o resto
  Dado o valor 7
  Quando eu desloco 1 casa para a direita
  Então o resultado é 3
```

### 5.7 Resumo das receitas

| Para                   | Escreva           | Exemplo                            |
|------------------------|-------------------|------------------------------------|
| testar o bit           | `(x & m) != 0`    | `5 & 4` → 4, pode ler              |
| ligar o bit            | `x \|= m;`        | `4 \| 1` → 5                       |
| desligar o bit         | `x &= ~m;`        | `7 & ~2` → 5                       |
| inverter o bit         | `x ^= m;`         | `5 ^ 1` → 4                        |
| máscara do bit n       | `m = 1 << n`      | `1 << 2` → 4                       |
| pegar o pedaço de cima | `(x >> n) & 0xFF` | `(0x3366CC >> 16) & 0xFF` → `0x33` |
| juntar pedaços         | `(a << n) \| b`   | `(0x33 << 8) \| 0x66` → `0x3366`   |

## 6. Três armadilhas do C

1. **Contas são feitas em `int`.** Antes de qualquer operação, um `uint8_t` ou `uint16_t` é promovido para `int` (32 bits). Por isso `a << 8` com `a` sendo `uint8_t` não perde bits: o resultado já é `int`. O corte só acontece quando o resultado é guardado num tipo menor.
2. **O `~` também vira `int`.** Com `b = 0x80` (`uint8_t`), o `~b` vale `0xFFFFFF7F`, não `0x7F`. Num `x &= ~b`, isso não atrapalha, porque o resultado volta para o tamanho de `x`. Mas numa comparação, como `~b == 0x7F`, dá falso. Para comparar, converta: `(uint8_t)~b`.
3. **Use tipos sem sinal para bits.** Deslocar à direita um número negativo com sinal depende do compilador. Com `uint8_t`, `uint16_t` e `uint32_t`, o comportamento é sempre o mesmo.

## 7. Resumo da Parte 1

```
&   peneira: testa e recorta               |   acende sem apagar, junta
~   inverte tudo (máscara "todos menos")   ^   inverte só os escolhidos
<<  empurra para cima, cria máscaras       >>  traz para baixo para ler
juntar:   (alto << 8) | baixo
separar:  alto = word >> 8, baixo = word & 0xFF
```

---

# PARTE 2: no Game Boy clássico (SM83)

## 8. Por que bits importam tanto no Game Boy

O SM83 é uma CPU de 8 bits que endereça 16 bits:

| Parte                    | Tamanho | No código               |
|--------------------------|---------|-------------------------|
| Registradores A, F, B... | 8 bits  | `uint8_t`               |
| Cada caixinha da memória | 8 bits  | `uint8_t data[0x10000]` |
| Endereços, PC e SP       | 16 bits | `uint16_t`              |
| Pares AF, BC, DE, HL     | 16 bits | montados de dois de 8   |

Toda vez que um valor de 16 bits encontra uma peça de 8 bits, ele precisa ser **separado** em dois bytes ou **montado** a partir de dois. Isso acontece no PUSH, no POP, no CALL, no RET e na leitura de qualquer instrução com um endereço embutido. Além disso, o registrador F é um byte de interruptores (as flags), e o jogo liga, desliga e testa cada um.

## 9. Operações de bits que já apareceram no projeto

| Onde                       | Operação                            | O que faz                    |
|----------------------------|-------------------------------------|------------------------------|
| `get_xx_register`          | `((uint16_t)reg->A << 8) \| reg->F` | junta dois registradores     |
| Pilha, no `stack_push`     | `valor >> 8` e `(uint8_t)valor`     | separa o par em dois bytes   |
| `POP AF` (a fazer)         | `baixo & 0xF0`                      | zera os bits que não existem |
| Flags em `registers.h`     | `FLAG_Z (1 << 7)` … `(1 << 4)`      | uma máscara por flag         |
| Decodificador de endereços | `addr >> 13` (bits A15–A13)         | acha a região do endereço    |
| Tabela do MAME             | `addr >> 14` e `addr & 0x3FFF`      | bloco de 16 KiB e posição    |
| Endereço `-1`              | `uint16_t x = -1;` → `0xFFFF`       | complemento de dois          |

Sobre o cast em `get_af_register`: pela armadilha 1, o `reg->A << 8` já seria calculado em `int` e não perderia bits. O `(uint16_t)` não é obrigatório, mas deixa claro que a intenção é montar um valor de 16 bits.

## 10. As flags do registrador F

O F não guarda um número: cada bit é um interruptor independente. Só os 4 bits de cima existem:

```
bit:   7   6   5   4   3   2   1   0
       Z   N   H   C   0   0   0   0
```

| Flag                | Bit | Máscara | Ligada quando                        |
|---------------------|-----|---------|--------------------------------------|
| Z (zero)            | 7   | `0x80`  | o resultado da conta deu zero        |
| N (subtração)       | 6   | `0x40`  | a última conta foi uma subtração     |
| H (meio-transporte) | 5   | `0x20`  | houve "vai um" do bit 3 para o bit 4 |
| C (transporte)      | 4   | `0x10`  | houve "vai um" para fora do byte     |

São exatamente as receitas da seção 5.7:

```c
reg.F |= FLAG_Z;               // liga a flag Z
reg.F &= ~FLAG_N;              // desliga a flag N
if (reg.F & FLAG_C) { ... }    // testa a flag C
reg.F &= 0xF0;                 // garante os 4 bits baixos em zero
```

**Atenção: hoje isso não compila.** Os `#define` do `registers.h` terminam com `;` (dívida 1). O pré-processador copia o `;` junto, e `if (reg.F & FLAG_C)` vira `if (reg.F & (1 << 4);)`, que é erro de sintaxe. Tire o `;` dos quatro `#define`.

**Um truque que os jogos usam com o `^`:** a instrução `XOR A` combina o A com ele mesmo e deixa o A em zero (seção 5.4). Ela ocupa 1 byte, enquanto `LD A, 0` ocupa 2, por isso aparece muito em código de Game Boy.

## 11. Separar os dois bytes de uma word

É o que o `stack_push` precisa: receber o AF (16 bits) e gravar o A e o F (8 bits cada).

```
word = 0xAFDE                 1010 1111 | 1101 1110
                                (A)     |   (F)

alto  = word >> 8             0000 0000   1010 1111   = 0xAF
baixo = word & 0xFF           0000 0000   1101 1110   = 0xDE
```

Em C, guardando em `uint8_t`:

```c
uint8_t alto  = (uint8_t)(word >> 8);
uint8_t baixo = (uint8_t)(word & 0xFF);
```

- **Por que `>> 8`:** o byte alto está nas casas de cima e precisa descer para poder ser lido (seção 5.6). Os 8 bits de baixo caem para fora e somem.
- **Por que `& 0xFF`:** a máscara recorta a metade de baixo e zera a de cima (seção 5.1).
- **Por que o `(uint8_t)`:** o resultado das contas é `int` (armadilha 1). Guardar num `uint8_t` mantém só os 8 bits da direita; o cast só deixa a intenção explícita.

O caminho de volta, no POP, junta com `(alto << 8) | baixo`. Em que endereço cada byte vai parar na memória é assunto de endianness: veja o `02_ENDIANNESS.md`.

**Onde colocar essas funções.** Separar e juntar bytes não é uma peça física do Game Boy: é uma ferramenta usada por várias peças (núcleo, pilha, decodificação de instruções). Duas opções coerentes com o resto do projeto:

- funções pequenas num módulo próprio, como `bits.h` / `bits.c` (`word_high_byte`, `word_low_byte`, `make_word`), com o seu próprio `test_bits.c`;
- ou expressões diretas no `sm83_stack.c`, se elas só aparecerem ali.

A primeira opção compensa quando o mesmo código aparecer em mais de um lugar: ele vai aparecer no pop, no CALL, no RET e na leitura de endereços das instruções.

### 11.1 Como ficou no projeto

O `stack_push` do `sm83.c` passou nos dois cenários do `test_sm83.c` (empilhar o AF, e empilhar o AF seguido do BC) com estas três linhas:

```c
mem->data[*stack_pointer - 1] = (uint8_t)(couple_value >> 8);  // byte alto em SP-1
mem->data[*stack_pointer - 2] = (uint8_t)couple_value;         // byte baixo em SP-2
*stack_pointer = *stack_pointer - 2;                           // o SP desce 2
```

O byte baixo usa só o corte para 8 bits, sem o `& 0xFF`. As duas formas dão o mesmo resultado (pergunta 2 abaixo).

Depois de empilhar o AF (`A = 0xDE`, `F = 0xF0`) e o BC (`B = 0xEF`, `C = 0x23`), com o SP começando em `0xFFFE`:

| Endereço | Posição a partir do SP final | Byte      | Vem de                 |
|----------|------------------------------|-----------|------------------------|
| `0xFFFE` | —                            | não usado | borda inicial da pilha |
| `0xFFFD` | SP + 3                       | `0xDE`    | A (alto do AF)         |
| `0xFFFC` | SP + 2                       | `0xF0`    | F (baixo do AF)        |
| `0xFFFB` | SP + 1                       | `0xEF`    | B (alto do BC)         |
| `0xFFFA` | SP                           | `0x23`    | C (baixo do BC)        |

### 11.2 Dúvidas que apareceram no caminho

**1. No AF, quem fica à esquerda?** O A. O nome do par mostra a ordem: a primeira letra é a parte alta (A de AF, B de BC, D de DE, H de HL). É o que o `get_af_register` monta com `(A << 8) | F`.

**2. Por que não usar só `(uint8_t)couple_value` para o primeiro byte?** Porque o corte para 8 bits sempre fica com os 8 bits **da direita**, e o primeiro byte está na esquerda. `(uint8_t)couple_value` dá o byte baixo (o F). Para o primeiro byte, o `>> 8` precisa antes trazê-lo para a direita:

```
couple_value = 0xAFDE         1010 1111 | 1101 1110
(uint8_t)couple_value         fica a direita        = 0xDE  (segundo byte)
couple_value >> 8             0000 0000 | 1010 1111
(uint8_t)(couple_value >> 8)  fica a direita        = 0xAF  (primeiro byte)
```

**3. E se eu zerar o segundo byte com `& 0xFF00`?** O resultado é `0xAF00`: o primeiro byte fica isolado, mas continua em cima, valendo 44.800 e não `0xAF`. Ainda falta o `>> 8` para trazê-lo para baixo. Como o `>> 8` já descarta os 8 bits de baixo, a máscara antes dele não muda nada: `w >> 8` sozinho basta.

**4. Se o A é gravado primeiro, por que ele fica no endereço maior?** Porque a pilha desce: o primeiro byte gravado cai em `SP - 1` e o segundo em `SP - 2`. É a diferença entre a ordem no tempo e a ordem nos endereços, explicada no `02_ENDIANNESS.md`.

**5. O que faz o `(uint8_t)` na frente da conta?** O C faz a conta em `int` (32 bits). Guardar num `uint8_t` mantém só os 8 bits da direita e descarta o resto. O `(uint8_t)` escreve esse corte de forma explícita: o resultado é o mesmo sem ele, mas fica claro para quem lê que a intenção é ficar com um byte.

## 12. Resumo da Parte 2

```
par → bytes:       alto = par >> 8, baixo = (uint8_t)par
bytes → par:       par  = (alto << 8) | baixo
flags:             Z=0x80, N=0x40, H=0x20, C=0x10; F & 0xF0 sempre
XOR A:             zera o A em 1 byte
ordem na memória:  02_ENDIANNESS.md
```

---

# Cenários Gherkin (Game Boy)

Mesmo padrão de nomes do `06_STACK_POINTER.md`: "[ação ou condição] e deve [resultado esperado]", uma regra por cenário, Dado com valores concretos, e os dois bytes de cada valor diferentes. Exceção: casos de borda, como todos os bits ligados, desde que o nome diga que é borda.

```gherkin
# language: pt

Funcionalidade: Separar e juntar os bytes de uma word

  Regra: uma word tem 16 bits; o byte mais significativo são os 8 bits
  de cima e o menos significativo são os 8 bits de baixo.

  Cenário: Separar uma word e deve devolver o byte mais significativo
    Dado a word 0xAFDE
    Quando eu separo os bytes
    Então o byte mais significativo é 0xAF

  Cenário: Separar uma word e deve devolver o byte menos significativo
    Dado a word 0xAFDE
    Quando eu separo os bytes
    Então o byte menos significativo é 0xDE

  Cenário: Juntar dois bytes e deve formar a word com o primeiro na parte mais significativa
    Dado o byte mais significativo 0xAF
    E o byte menos significativo 0xDE
    Quando eu junto os bytes
    Então a word é 0xAFDE

  Cenário: Separar e juntar de novo e deve devolver a word original
    Dado a word 0x1234
    Quando eu separo os bytes
    E junto os dois bytes de novo
    Então a word é 0x1234

  Cenário: Separar uma word com a metade menos significativa zerada e deve devolver zero nessa metade
    Dado a word 0xFF00
    Quando eu separo os bytes
    Então o byte mais significativo é 0xFF
    E o byte menos significativo é 0x00

  Cenário: Separar a maior word possível, caso de borda, e deve devolver dois bytes cheios
    Dado a word 0xFFFF
    Quando eu separo os bytes
    Então o byte mais significativo é 0xFF
    E o byte menos significativo é 0xFF

Funcionalidade: Mexer nas flags sem estragar as outras

  Regra: o F guarda quatro flags nos bits 7 a 4; os bits 3 a 0
  sempre valem zero.

  Cenário: Recuperar um valor para as flags e deve zerar os quatro bits menos significativos
    Dado que o byte que vai para as flags vale 0xDE
    Quando ele é guardado nas flags
    Então as flags valem 0xD0

  Cenário: Ligar uma flag e não deve alterar as outras
    Dado que as flags valem 0x40
    Quando eu ligo a flag de zero
    Então as flags valem 0xC0

  Cenário: Desligar uma flag e não deve alterar as outras
    Dado que as flags valem 0xF0
    Quando eu desligo a flag de subtração
    Então as flags valem 0xB0

  Cenário: Testar uma flag ligada e deve dizer que ela está ligada
    Dado que as flags valem 0x90
    Quando eu testo a flag de transporte
    Então ela está ligada

  Cenário: Testar uma flag desligada e deve dizer que ela está desligada
    Dado que as flags valem 0x90
    Quando eu testo a flag de subtração
    Então ela está desligada

Funcionalidade: Achar a região de um endereço pelos bits mais altos

  Cenário: Olhar os três bits mais altos de um endereço da memória de vídeo e deve dar 4
    Dado o endereço 0x8123
    Quando eu desloco 13 casas para a direita
    Então o resultado é 4 (100), a faixa da memória de vídeo

Funcionalidade: Zerar um registrador com o truque do ou exclusivo

  Cenário: Combinar o acumulador com ele mesmo e deve zerá-lo
    Dado que o A vale 0xB7
    Quando a CPU executa XOR A
    Então o A vale 0x00
```

O cenário do `XOR A` vai precisar também verificar as flags (o `XOR A` liga a flag Z), mas isso fica para quando as instruções da ALU forem implementadas.

## Referências

- [Pan Docs: CPU Registers and Flags](https://gbdev.io/pandocs/CPU_Registers_and_Flags.html), para as flags Z, N, H e C do registrador F.
- [Pan Docs: CPU Instruction Set](https://gbdev.io/pandocs/CPU_Instruction_Set.html), para instruções como `XOR A` e o efeito de cada uma nas flags.
- [cppreference: operadores aritméticos e de bits em C](https://en.cppreference.com/w/c/language/operator_arithmetic), para `&`, `|`, `^`, `~`, `<<`, `>>` e a promoção para `int`.
- `02_ENDIANNESS.md`, para a ordem dos bytes na memória.
