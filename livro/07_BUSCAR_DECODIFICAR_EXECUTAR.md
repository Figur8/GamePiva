# Buscar, decodificar, executar

Este capítulo está dividido em duas partes:

- **Parte 1: o conceito geral.** Como qualquer CPU lê e roda um programa. Nesta parte não aparece nenhum opcode nem endereço do Game Boy.
- **Parte 2: no Game Boy clássico (SM83).** Como o SM83 faz isso, com o começo de um cartucho como exemplo.

Se um trecho da Parte 1 citar `0xC3`, `0x0100` ou `JP`, ele está no lugar errado.

---

# PARTE 1: Buscar, decodificar e executar em geral

## 1. O programa é só uma fila de bytes

Um programa, dentro da memória, é uma fila de números de 1 byte, um atrás do outro. Não tem texto, não tem nome de função, não tem nada além de bytes.

```
   endereço:  1000  1001  1002  1003  1004  1005
   byte:       07    2A    05    00    41    ...
```

(Os endereços e os bytes são de uma CPU fictícia.)

A CPU não lê o programa inteiro de uma vez. Ela lê **um byte por vez**, na ordem, e faz o que cada um manda.

## 2. Os três passos

A CPU passa a vida inteira repetindo três passos:

1. **Buscar** (*fetch*): ler o byte que está no endereço guardado no PC, e somar 1 no PC.
2. **Decodificar** (*decode*): olhar esse byte e descobrir qual instrução ele é.
3. **Executar** (*execute*): fazer o que a instrução manda.

Depois do passo 3, volta para o passo 1. Para sempre, até desligar.

```
        ┌──────────────────────────────────────────────┐
        │                                              │
        ▼                                              │
   ┌──────────┐      ┌──────────────┐      ┌──────────┐
   │  BUSCAR  │ ───> │ DECODIFICAR  │ ───> │ EXECUTAR │
   └──────────┘      └──────────────┘      └──────────┘
```

Pense numa receita de bolo, com o dedo apontando a linha atual:

- **Buscar** é ler a linha e descer o dedo para a próxima.
- **Decodificar** é entender o que a linha pede.
- **Executar** é fazer.

O dedo é o PC.

## 3. Buscar: ler um byte e andar o PC

Buscar sempre faz duas coisas juntas:

1. Lê o byte no endereço que está no PC.
2. Soma 1 no PC.

```
   ANTES                          DEPOIS de buscar
   PC = 1000                      PC = 1001
   memória[1000] = 07             recebeu o byte 07
```

Ninguém precisa mandar o PC andar: andar faz parte de buscar. Por isso, se nada mexer no PC, o programa roda em sequência: 1000, 1001, 1002...

## 4. Decodificar: descobrir que instrução é

O byte lido se chama **opcode** (código da operação). É um número que identifica a instrução. A CPU tem uma tabela interna: o número 07 é tal instrução, o 2A é outra, e assim por diante.

Decodificar é só isso: consultar a tabela. Para cada número, a tabela diz qual instrução é e se ela precisa de mais bytes depois do opcode.

### 4.1 Algumas instruções precisam de mais bytes

Tem instrução que é só o opcode: "não faça nada", "zere tal registrador". Ela tem **1 byte**.

Tem instrução que precisa de um valor ou de um endereço: "coloque o número 5 no registrador", "pule para o endereço 2000". Esse valor vem nos bytes **logo depois** do opcode. Eles se chamam **operandos**.

```
   instrução de 1 byte:   [opcode]
   instrução de 2 bytes:  [opcode] [valor]
   instrução de 3 bytes:  [opcode] [endereço: parte 1] [endereço: parte 2]
```

A CPU só sabe se precisa de mais bytes **depois** de decodificar o opcode. Então, na prática, a ordem é:

```
   1. buscar o opcode                  (PC + 1)
   2. decodificar
   3. buscar os operandos, se houver   (PC + 1 para cada byte)
   4. executar
```

Os operandos também são buscados do mesmo jeito: ler no PC, somar 1 no PC.

## 5. Executar: fazer o efeito

Executar não é um passo genérico: o que ele faz depende inteiramente do que o decodificar descobriu. O opcode decodificado diz qual destas coisas acontece:

- copiar um valor para um registrador;
- fazer uma conta e ligar ou desligar flags;
- ler ou gravar na memória;
- mudar o PC (um salto).

Cada opcode manda fazer sempre a mesma coisa, e só ela. Usando os bytes fictícios da seção 1:

```
   decodificou 07 = "zerar o registrador"                   ->  executar zera
   decodificou 2A = "copiar o próximo byte para o registrador"
                    busca o operando (05)                   ->  executar copia 5
```

Por isso a ordem dos passos não pode mudar: sem decodificar antes, a CPU não sabe o que executar, nem quantos operandos precisa buscar para ter os valores que a execução vai usar (seção 4.1).

## 6. Durante a execução, o PC já aponta para a próxima instrução

Parece estranho: a instrução ainda está sendo executada e o PC já não aponta para ela. Faz sentido quando se olha qual é o trabalho do PC.

**O PC não guarda "a instrução atual". Ele guarda o endereço do próximo byte a ser lido.** Ler o programa só acontece de um jeito: ler no endereço do PC e somar 1 nele (seção 3). Os operandos também são lidos assim. Então, cada byte que a instrução tem faz o PC andar uma casa. Quando a última busca termina, o PC parou logo depois do último operando, e esse lugar é exatamente onde começa a próxima instrução.

```
   instrução de 3 bytes em 1000, 1001 e 1002

   antes de buscar      PC = 1000
   busca o opcode       PC = 1001
   busca o operando 1   PC = 1002
   busca o operando 2   PC = 1003   <- a execução começa aqui
```

O PC não volta para 1000 porque não há motivo para voltar. Depois que os bytes foram buscados, nada na execução precisa saber onde a instrução começou. Guardar esse endereço exigiria mais um registrador e mais um passo, só para jogar o valor fora no fim.

E o valor que o PC já tem é o que algumas instruções precisam:

- **Chamar uma função** precisa guardar para onde voltar depois, e o lugar de voltar é a instrução seguinte. O PC já tem esse endereço (veja a seção 13 do capítulo *Stack Pointer (SP)*).
- **Saltar alguns bytes para frente ou para trás** soma o deslocamento ao PC. Como o PC já está no fim da instrução, o deslocamento é contado a partir dali.

Isso não depende de a CPU fazer duas coisas ao mesmo tempo. Mesmo uma CPU que faz um passo de cada vez, sem nenhuma sobreposição, termina a busca com o PC depois da instrução, porque é a busca que anda o PC.

## 7. Código e dados são só bytes

Na memória não existe nenhuma marca dizendo "isto é código" ou "isto é dado". Se o PC cair no meio de uma tabela de números, a CPU vai tratar cada número como opcode e executar lixo.

Por isso um **disassembler** (o programa que traduz bytes em nomes de instruções) precisa saber onde o código começa e seguir os saltos. Se começar a ler do lugar errado, ele traduz dados como se fossem instruções.

## 8. Riscos e confusões comuns

- **Opcode não é o nome da instrução.** O opcode é o número (07). O nome é para humanos lerem.
- **O PC aponta para a próxima, não para a atual.** Durante a execução, ele já passou dos operandos.
- **Ordem dos bytes do endereço.** Um endereço de 2 bytes nos operandos vem em little-endian ou big-endian, dependendo da CPU (veja o capítulo *Big-endian e little-endian*).
- **Opcode que não existe.** Nem todo número de 0 a 255 é uma instrução. Cada CPU faz uma coisa diferente quando encontra um desses.

## 9. Resumo da Parte 1

```
        ┌────────────────────┐
        │   Buscar opcode    │   lê no PC, PC + 1
        └─────────┬──────────┘
                  ▼
        ┌────────────────────┐
        │    Decodificar     │   que instrução é, quantos operandos
        └─────────┬──────────┘
                  ▼
        ┌────────────────────┐  sim   ┌────────────────────┐
        │  Tem operandos?    │───────>│  Buscar operandos  │   lê no PC, PC + 1
        └─────────┬──────────┘        └─────────┬──────────┘   para cada byte
              não │                             │
                  ▼                             │
        ┌────────────────────┐                  │
        │      Executar      │<─────────────────┘
        └─────────┬──────────┘   às vezes grava no PC (salto)
                  ▼
        volta a buscar o próximo opcode
```

Um disassembler faz o mesmo caminho até buscar os operandos. Na última etapa, em vez de executar, ele escreve o nome da instrução e anda o endereço pelo tamanho dela, sem mudar nenhum registrador.

---

# PARTE 2: no Game Boy clássico (SM83)

## 10. Características no SM83

- **O opcode tem 1 byte.** São até 256 instruções na tabela principal.
- **O byte `0xCB` abre uma segunda tabela.** Quando o opcode é `0xCB`, a CPU busca mais um byte, e esse segundo byte é o opcode de outra tabela com mais 256 instruções (seção 14).
- **As instruções têm 1, 2 ou 3 bytes.**
- **Endereços de 16 bits nos operandos vêm em little-endian:** primeiro o byte baixo, depois o alto.
- **Cada byte buscado gasta 4 T-cycles** (1 M-cycle), porque o núcleo faz no máximo um acesso à memória a cada 4 T-cycles (veja o capítulo *Clock e ciclos*).
- **No cartucho, a execução começa em `0x0100`.** É onde a boot ROM entrega o controle ao jogo.

## 11. Os tipos de operando

Os operandos são os bytes extras depois do opcode (seção 4.1). Os nomes que os manuais usam para eles (`n8`, `n16`, `a8`, `a16` e `e8`) e o que cada um significa estão na seção 3 do capítulo *Nomenclatura*.

O tamanho do operando diz quantos bytes buscar. O tipo diz o que a execução faz com eles: usar como número, ler ou gravar a memória naquele endereço, ou somar ao PC para saltar. O mesmo byte `0x44` vira um número no `LD A, n8`, o endereço `0xFF44` no `LDH A, (a8)` e um salto de 68 bytes no `JR e8`. Por isso, ao decodificar, a CPU precisa saber o tipo de cada operando, e não só quantos bytes ele tem.

## 12. Passo a passo: as duas primeiras instruções de um cartucho

Quase todo cartucho começa com os mesmos quatro bytes, a partir de `0x0100`, são:

```
   endereço:  0100  0101  0102  0103
   byte:       00    C3    50    01
```

`00` é `NOP` (não faz nada). `C3` é `JP a16` (salta para um endereço de 16 bits, que vem nos próximos 2 bytes).

### Instrução 1: NOP

```
   ANTES:  PC = 0x0100   T-cycles = 0

   1. BUSCAR       lê memória[0x0100] = 0x00     PC = 0x0101   T = 4
   2. DECODIFICAR  0x00 é NOP, não tem operando
   3. EXECUTAR     nada

   DEPOIS: PC = 0x0101   T-cycles = 4
```

### Instrução 2: JP 0x0150

```
   ANTES:  PC = 0x0101   T-cycles = 4

   1. BUSCAR        lê memória[0x0101] = 0xC3    PC = 0x0102   T = 8
   2. DECODIFICAR   0xC3 é JP a16, precisa de 2 bytes de operando
   3. BUSCAR        lê memória[0x0102] = 0x50    PC = 0x0103   T = 12   (byte baixo)
   4. BUSCAR        lê memória[0x0103] = 0x01    PC = 0x0104   T = 16   (byte alto)
   5. EXECUTAR      junta: (0x01 << 8) | 0x50 = 0x0150
                    PC = 0x0150                                T = 20   (passo interno)

   DEPOIS: PC = 0x0150   T-cycles = 20
```

Repare que o PC chegou a `0x0104` antes de ser trocado por `0x0150`. O salto pula por cima de `0x0104` a `0x014F`, que é o cabeçalho do cartucho (título, tipo, tamanho, checksums). O cabeçalho é dado, não código: se a CPU tentasse executar aqueles bytes, faria lixo (seção 7).

O `JP` gasta 16 T-cycles: 4 de cada um dos 3 bytes buscados, mais 4 de um passo interno em que o núcleo grava o PC.

## 13. Quanto tempo cada etapa gasta

O tempo de uma instrução vem das etapas, mas cada etapa conta de um jeito:

- **Buscar sempre gasta.** Cada byte lido do programa, o opcode e cada operando, é um acesso à memória: 4 T-cycles (1 M-cycle).
- **Decodificar não gasta nada à parte.** É um circuito que olha os bits do opcode e já sabe o que fazer, dentro do mesmo M-cycle da busca.
- **Executar depende da instrução.** Uma conta entre registradores não acrescenta tempo. Cada leitura ou escrita na memória acrescenta 4 T-cycles. Alguns passos internos, como gravar o PC num salto, também acrescentam 4 T-cycles, mesmo sem tocar a memória.

Cada M-cycle de uma instrução, lado a lado:

```
                  M1            M2            M3            M4
   LD B, C        busca 41                                               =  4 T-cycles
   LD B, n8       busca 06      busca n8                                 =  8 T-cycles
   LD A, (HL)     busca 7E      lê (HL)                                  =  8 T-cycles
   JP a16         busca C3      busca baixo   busca alto    grava PC     = 16 T-cycles
   PUSH BC        busca C5      desce o SP    grava B       grava C      = 16 T-cycles
```

| Instrução    | Buscas       | Execução                          | Total |
| ------------ | ------------ | --------------------------------- | ----- |
| `NOP`        | 1 byte (4)   | nada                              | 4     |
| `LD B, C`    | 1 byte (4)   | cabe dentro da busca              | 4     |
| `LD B, n8`   | 2 bytes (8)  | cabe dentro da última busca       | 8     |
| `LD A, (HL)` | 1 byte (4)   | 1 leitura (4)                     | 8     |
| `JP a16`     | 3 bytes (12) | 1 passo interno (4)               | 16    |
| `PUSH BC`    | 1 byte (4)   | 1 passo interno + 2 escritas (12) | 16    |

Um detalhe do hardware real: o SM83 sobrepõe as etapas. A busca do opcode da próxima instrução acontece no último M-cycle da instrução atual, junto com o fim da execução dela. É por isso que uma conta entre registradores parece não gastar tempo de execução: ela fica escondida debaixo da busca seguinte. O total de cada instrução continua o da tabela; a sobreposição só aparece quando se olha o que acontece dentro de cada M-cycle.

## 14. O prefixo CB

```
   CB 37   =   SWAP A

   CB  -> "o próximo byte é de outra tabela"
   37  -> opcode da segunda tabela: SWAP A (troca as duas metades do A)
```

Como a instrução inteira tem pelo menos 2 bytes buscados (o `CB` e o segundo opcode), ela gasta pelo menos 8 T-cycles.

## 15. Opcodes que não existem

Onze valores não são instrução nenhuma no SM83:

```
   D3  DB  DD  E3  E4  EB  EC  ED  F4  FC  FD
```

No hardware, executar um deles trava a CPU até desligar o console. Um jogo correto nunca chega neles.

No emulador em construção existe um segundo caso: o opcode que existe no SM83, mas **ainda não foi implementado**. Para os dois casos, a melhor reação é parar e mostrar o opcode e o endereço onde ele estava.

## 16. Decodificar pelos bits

Na faixa `0x40` a `0x7F`, quase todo opcode é `LD r, r'`: copiar um registrador para outro. Os bits do opcode dizem quem é a origem e quem é o destino:

```
   0x41 = 01 000 001
          │   │   └── origem:  001 = C
          │   └────── destino: 000 = B
          └────────── 01 = família "copiar registrador"

   0x41 = LD B, C   (B recebe o valor de C)
```

A tabela de 3 bits (`000` = B, `001` = C, `010` = D, `011` = E, `100` = H, `101` = L, `110` = (HL), `111` = A) está na seção 12 do capítulo *Registradores*. A exceção é `0x76`: seria "copiar (HL) para (HL)", mas é o `HALT`.

É por isso que as tabelas de opcodes costumam ser desenhadas em 16 linhas por 16 colunas: as famílias de instruções aparecem como blocos inteiros, como o bloco de `LD r, r'` de `0x40` a `0x7F`.

## 17. Um começo típico, decodificado

Depois do `JP 0x0150`, cada jogo segue com o seu próprio código. O exemplo abaixo foi escrito para este livro e mostra o que um começo costuma fazer: preparar a pilha, esperar o vídeo chegar ao intervalo entre quadros e desligar a tela.

| Endereço | Bytes      | Instrução         | O que faz                           | T-cycles |
| -------- | ---------- | ----------------- | ----------------------------------- | -------- |
| 0x0150   | `F3`       | `DI`              | desliga as interrupções             | 4        |
| 0x0151   | `31 FE FF` | `LD SP, 0xFFFE`   | posiciona a pilha                   | 12       |
| 0x0154   | `F0 44`    | `LDH A, (0xFF44)` | A recebe a linha atual da tela (LY) | 12       |
| 0x0156   | `FE 90`    | `CP 0x90`         | compara A com 0x90 (144)            | 8        |
| 0x0158   | `38 FA`    | `JR C, -6`        | se A for menor, volta para 0x0154   | 12 ou 8  |
| 0x015A   | `AF`       | `XOR A`           | A = 0                               | 4        |
| 0x015B   | `E0 40`    | `LDH (0xFF40), A` | desliga a tela                      | 12       |

O laço de `0x0154` a `0x0158` é comum: desligar a tela fora do intervalo entre quadros pode danificar o LCD de um Game Boy real, então o jogo espera a linha 144. Enquanto o emulador não tiver vídeo, a leitura de `0xFF44` precisa devolver um número que satisfaça o jogo, senão ele fica preso nesse laço para sempre. Cada jogo compara com o valor que quiser, então devolver um número fixo é só um remendo. A solução de verdade é emular o LY contando as linhas (fase 5 do roadmap).

## 18. O que muda em relação ao caso geral

| Aspecto               | Em geral               | No SM83                                       |
| --------------------- | ---------------------- | --------------------------------------------- |
| Tamanho do opcode     | varia por CPU          | 1 byte, mais a segunda tabela pelo `0xCB`     |
| Tamanho da instrução  | varia                  | 1, 2 ou 3 bytes                               |
| Custo de buscar       | depende da máquina     | 4 T-cycles por byte                           |
| Endereço no operando  | little ou big-endian   | little-endian                                 |
| Opcode que não existe | cada CPU faz uma coisa | 11 valores que travam a CPU                   |
| Onde começa           | no endereço de reset   | `0x0000` com a boot ROM; `0x0100` no cartucho |

## 19. Resumo da Parte 2

O caminho é o mesmo da seção 9. O que o SM83 acrescenta é o tempo de cada etapa e a segunda tabela:

| Etapa do fluxo da seção 9 | No SM83                                                                |
| ------------------------- | ---------------------------------------------------------------------- |
| Buscar opcode             | 4 T-cycles                                                             |
| Decodificar               | 0 T-cycles, acontece dentro da busca                                   |
| Tem operandos?            | 0, 1 ou 2 bytes; o `CB` conta como 1 byte que escolhe a segunda tabela |
| Buscar operandos          | 4 T-cycles por byte                                                    |
| Executar                  | 4 T-cycles por leitura, escrita ou passo interno                       |

O tamanho e o tempo de cada um dos opcodes estão no apêndice *Tabela de opcodes*.

---

# Cenários Gherkin (Game Boy)

Os cenários seguem o mesmo padrão de nomes do capítulo *Stack Pointer (SP)*: `[Ação ou condição] e deve [resultado esperado]`, uma regra por cenário, o Dado com valores concretos, e os dois bytes de um valor de 16 bits sempre diferentes entre si.

O tempo aparece em todo cenário como um **contador de T-cycles**: o Dado diz quanto ele vale antes, e o Então diz quanto vale depois. Quando uma ação não gasta tempo, o Então diz que o contador continua igual. O contador começa em valores diferentes de zero de propósito, para ficar claro que o tempo é somado ao que já tinha, e não recomeça a cada instrução.

```gherkin
# language: pt

Funcionalidade: Buscar bytes do programa

  Regra: buscar lê o byte no endereço do PC, soma 1 no PC e gasta
  4 T-cycles, porque é um acesso à memória.

  Cenário: Buscar um byte e deve devolver o byte que está no endereço do PC
    Dado que o PC vale 0x0100
    E que o endereço 0x0100 contém 0xC3
    E que o contador de T-cycles vale 100
    Quando eu busco um byte
    Então recebo 0xC3
    E o PC vale 0x0101
    E o contador de T-cycles vale 104

  Cenário: Buscar um valor de 16 bits e deve ler o byte baixo primeiro
    Dado que o PC vale 0x0101
    E que o endereço 0x0101 contém 0x50
    E que o endereço 0x0102 contém 0x01
    E que o contador de T-cycles vale 104
    Quando eu busco um valor de 16 bits
    Então recebo 0x0150
    E o PC vale 0x0103
    E o contador de T-cycles vale 112

  Cenário: Buscar um byte no fim da memória e deve continuar no início
    Dado que o PC vale 0xFFFF
    E que o endereço 0xFFFF contém 0x12
    E que o contador de T-cycles vale 100
    Quando eu busco um byte
    Então recebo 0x12
    E o PC vale 0x0000
    E o contador de T-cycles vale 104

  Cenário: Buscar um byte e deve deixar a memória intacta
    Dado que o PC vale 0x0100
    E que o endereço 0x0100 contém 0x3E
    Quando eu busco um byte
    Então o endereço 0x0100 continua com 0x3E

Funcionalidade: Decodificar um opcode

  Regra: decodificar é a CPU identificar, pelo opcode que acabou de
  buscar, qual instrução vai executar: o que ela faz, quantos bytes a
  instrução tem depois do opcode e o que cada um desses bytes é.
  Decodificar não muda nenhum registrador, não anda o PC e não gasta
  tempo.

  Cenário: Decodificar um opcode sem operandos e deve identificar que a instrução não tem mais bytes
    Dado que a CPU acabou de buscar o opcode 0x00
    E que o PC vale 0x0201
    E que o contador de T-cycles vale 104
    Quando a CPU decodifica o opcode buscado
    Então a instrução é não fazer nada (NOP)
    E a instrução não tem mais nenhum byte depois do opcode
    E o PC continua 0x0201
    E o contador de T-cycles continua 104

  Cenário: Decodificar um opcode com um operando e deve identificar que a instrução tem mais 1 byte, que é um número
    Dado que a CPU acabou de buscar o opcode 0x06
    E que B vale 0x00
    E que o PC vale 0x0201
    E que o contador de T-cycles vale 104
    Quando a CPU decodifica o opcode buscado
    Então a instrução é copiar para o B o byte que vem a seguir (LD B, n8)
    E a instrução tem mais 1 byte depois do opcode, que é um número
    E B continua 0x00
    E o PC continua 0x0201
    E o contador de T-cycles continua 104

  Cenário: Decodificar um opcode com dois operandos e deve identificar que a instrução tem mais 2 bytes, que formam um número
    Dado que a CPU acabou de buscar o opcode 0x01
    E que B vale 0x00 e C vale 0x00
    E que o PC vale 0x0201
    E que o contador de T-cycles vale 104
    Quando a CPU decodifica o opcode buscado
    Então a instrução é copiar para o par BC os 2 bytes que vêm a seguir (LD BC, n16)
    E a instrução tem mais 2 bytes depois do opcode, que formam um número com o byte baixo primeiro
    E B e C continuam 0x00
    E o PC continua 0x0201
    E o contador de T-cycles continua 104

  Cenário: Decodificar uma leitura com endereço de 1 byte e deve identificar que o byte seguinte é parte de um endereço
    Dado que a CPU acabou de buscar o opcode 0xF0
    E que A vale 0x00
    E que o PC vale 0x0201
    E que o contador de T-cycles vale 104
    Quando a CPU decodifica o opcode buscado
    Então a instrução é copiar para o A o byte que está no endereço 0xFF00 mais o byte que vem a seguir (LDH A, (a8))
    E a instrução tem mais 1 byte depois do opcode, que é a parte baixa de um endereço
    E A continua 0x00
    E o PC continua 0x0201
    E o contador de T-cycles continua 104

  Cenário: Decodificar uma gravação com endereço de 2 bytes e deve identificar que os bytes seguintes formam um endereço
    Dado que a CPU acabou de buscar o opcode 0x08
    E que o SP vale 0xABCD
    E que o PC vale 0x0201
    E que o contador de T-cycles vale 104
    Quando a CPU decodifica o opcode buscado
    Então a instrução é gravar o SP na memória, no endereço formado pelos 2 bytes que vêm a seguir (LD (a16), SP)
    E a instrução tem mais 2 bytes depois do opcode, que formam um endereço com o byte baixo primeiro
    E o SP continua 0xABCD
    E o PC continua 0x0201
    E o contador de T-cycles continua 104

  Cenário: Decodificar um salto curto e deve identificar que o byte seguinte é uma distância
    Dado que a CPU acabou de buscar o opcode 0x18
    E que o PC vale 0x0201
    E que o contador de T-cycles vale 104
    Quando a CPU decodifica o opcode buscado
    Então a instrução é saltar para perto, somando ao PC o byte que vem a seguir (JR e8)
    E a instrução tem mais 1 byte depois do opcode, que é uma distância com sinal
    E o PC continua 0x0201
    E o contador de T-cycles continua 104

  Cenário: Decodificar o mesmo byte sem prefixo e deve usar a tabela principal
    Dado que a CPU acabou de buscar o opcode 0x37, sem prefixo
    E que F vale 0x00
    E que o PC vale 0x0201
    E que o contador de T-cycles vale 104
    Quando a CPU decodifica o opcode buscado
    Então a instrução é ligar a flag C (SCF)
    E a instrução não tem mais nenhum byte depois do opcode
    E F continua 0x00
    E o PC continua 0x0201
    E o contador de T-cycles continua 104

  Cenário: Decodificar o mesmo byte depois do prefixo e deve usar a segunda tabela
    Dado que a CPU acabou de buscar o prefixo 0xCB e, depois dele, o opcode 0x37
    E que A vale 0x12
    E que o PC vale 0x0202
    E que o contador de T-cycles vale 108
    Quando a CPU decodifica o opcode buscado
    Então a instrução é trocar as duas metades do A (SWAP A)
    E a instrução não tem mais nenhum byte depois do opcode
    E A continua 0x12
    E o PC continua 0x0202
    E o contador de T-cycles continua 108

  Cenário: Decodificar uma cópia entre registradores e deve escolher destino e origem pelos bits
    Dado que a CPU acabou de buscar o opcode 0x50 (01 010 000)
    E que B vale 0x7C e D vale 0x00
    E que o PC vale 0x0201
    E que o contador de T-cycles vale 104
    Quando a CPU decodifica o opcode buscado
    Então a instrução é copiar o B para o D (LD D, B)
    E o destino D vem dos bits 010 e a origem B vem dos bits 000
    E a instrução não tem mais nenhum byte depois do opcode
    E D continua 0x00
    E o PC continua 0x0201
    E o contador de T-cycles continua 104

  Cenário: Decodificar 0x76 e deve identificar a parada da CPU em vez de uma cópia
    Dado que a CPU acabou de buscar o opcode 0x76
    E que o PC vale 0x0201
    E que o contador de T-cycles vale 104
    Quando a CPU decodifica o opcode buscado
    Então a instrução é parar a CPU até chegar uma interrupção (HALT)
    E a instrução não tem mais nenhum byte depois do opcode
    E a CPU continua rodando
    E o PC continua 0x0201
    E o contador de T-cycles continua 104

  Cenário: Decodificar um opcode que não existe e deve identificar que ele não corresponde a nenhuma instrução
    Dado que a CPU acabou de buscar o opcode 0xD3
    E que o PC vale 0x0201
    E que o contador de T-cycles vale 104
    Quando a CPU decodifica o opcode buscado
    Então o opcode 0xD3 não corresponde a nenhuma instrução do SM83
    E o PC continua 0x0201
    E o contador de T-cycles continua 104

Funcionalidade: Executar uma instrução por vez

  Regra: um passo busca o opcode, decodifica, busca os operandos e
  executa. O contador de T-cycles avança o tempo da instrução inteira.

  Cenário: Executar uma instrução que não faz nada e deve gastar só o tempo da busca
    Dado que o PC vale 0x0100
    E que o endereço 0x0100 contém 0x00 (NOP)
    E que A vale 0x01 e o SP vale 0xFFFE
    E que o contador de T-cycles vale 0
    Quando eu executo um passo
    Então o PC vale 0x0101
    E A continua 0x01 e o SP continua 0xFFFE
    E o contador de T-cycles vale 4

  Cenário: Executar um salto para um endereço fixo e deve continuar no endereço dos operandos
    Dado que o PC vale 0x0101
    E que os endereços 0x0101, 0x0102 e 0x0103 contêm 0xC3, 0x50 e 0x01
    E que o contador de T-cycles vale 4
    Quando eu executo um passo
    Então o PC vale 0x0150
    E o contador de T-cycles vale 20

  Cenário: Executar o começo de um cartucho e deve chegar ao código do jogo com os ciclos somados
    Dado que o PC vale 0x0100
    E que os endereços de 0x0100 a 0x0103 contêm 0x00, 0xC3, 0x50 e 0x01
    E que o contador de T-cycles vale 0
    Quando eu executo dois passos
    Então o PC vale 0x0150
    E o contador de T-cycles vale 20

  Cenário: Executar um opcode ainda não implementado e deve parar sem contar tempo
    Dado que o PC vale 0x0150
    E que o endereço 0x0150 contém 0xF0
    E que o emulador ainda não implementa o opcode 0xF0
    E que o contador de T-cycles vale 20
    Quando eu executo um passo
    Então o emulador para
    E informa o opcode 0xF0 no endereço 0x0150
    E o contador de T-cycles continua 20

  Cenário: Executar um opcode que não existe no SM83 e deve parar sem contar tempo
    Dado que o PC vale 0x0200
    E que o endereço 0x0200 contém 0xD3
    E que o contador de T-cycles vale 300
    Quando eu executo um passo
    Então o emulador para
    E informa o opcode 0xD3 no endereço 0x0200
    E o contador de T-cycles continua 300

Funcionalidade: Usar os bytes de operando conforme o tipo

  Regra: o tipo do operando decide o que a execução faz com os bytes
  buscados. n é usado como número, a como endereço da memória (ou como
  destino do salto, no JP), e e como distância somada ao PC.

  Cenário: Executar LD A, n8 com o byte 0x44 e deve copiar o próprio byte
    Dado que o PC vale 0x0200
    E que os endereços 0x0200 e 0x0201 contêm 0x3E e 0x44
    E que A vale 0x00
    E que o contador de T-cycles vale 100
    Quando eu executo um passo
    Então A vale 0x44
    E o PC vale 0x0202
    E o contador de T-cycles vale 108

  Cenário: Executar LDH A, (a8) com o byte 0x44 e deve ler a memória em 0xFF44
    Dado que o PC vale 0x0200
    E que os endereços 0x0200 e 0x0201 contêm 0xF0 e 0x44
    E que o endereço 0xFF44 contém 0x90
    E que A vale 0x00
    E que o contador de T-cycles vale 100
    Quando eu executo um passo
    Então A vale 0x90
    E o PC vale 0x0202
    E o contador de T-cycles vale 112

  Cenário: Executar JR e8 com o byte 0x44 e deve saltar 68 bytes para frente
    Dado que o PC vale 0x0200
    E que os endereços 0x0200 e 0x0201 contêm 0x18 e 0x44
    E que o contador de T-cycles vale 100
    Quando eu executo um passo
    Então o PC vale 0x0246
    E o contador de T-cycles vale 112

  Cenário: Executar JR e8 com o byte 0xFA e deve voltar 6 bytes
    Dado que o PC vale 0x0200
    E que os endereços 0x0200 e 0x0201 contêm 0x18 e 0xFA
    E que o contador de T-cycles vale 100
    Quando eu executo um passo
    Então o PC vale 0x01FC
    E o contador de T-cycles vale 112

  Cenário: Executar LD SP, n16 com os bytes 00 C0 e deve copiar o valor 0xC000
    Dado que o PC vale 0x0200
    E que os endereços 0x0200, 0x0201 e 0x0202 contêm 0x31, 0x00 e 0xC0
    E que o SP vale 0xFFFE
    E que o contador de T-cycles vale 100
    Quando eu executo um passo
    Então o SP vale 0xC000
    E o PC vale 0x0203
    E o contador de T-cycles vale 112

  Cenário: Executar LD (a16), SP com os bytes 00 C0 e deve gravar o SP no endereço 0xC000
    Dado que o PC vale 0x0200
    E que os endereços 0x0200, 0x0201 e 0x0202 contêm 0x08, 0x00 e 0xC0
    E que o SP vale 0xABCD
    E que o contador de T-cycles vale 100
    Quando eu executo um passo
    Então o endereço 0xC000 contém 0xCD
    E o endereço 0xC001 contém 0xAB
    E o SP continua 0xABCD
    E o PC vale 0x0203
    E o contador de T-cycles vale 120

Funcionalidade: Quanto tempo cada etapa gasta

  Regra: cada byte buscado e cada leitura ou escrita na memória gastam
  4 T-cycles. Decodificar não gasta tempo. Uma conta entre registradores
  não gasta tempo além da busca. Um passo interno gasta 4 T-cycles.

  Cenário: Executar uma cópia entre registradores e deve gastar só o tempo da busca do opcode
    Dado que o PC vale 0x0200
    E que o endereço 0x0200 contém 0x41 (LD B, C)
    E que B vale 0x00 e C vale 0x34
    E que o contador de T-cycles vale 100
    Quando eu executo um passo
    Então B vale 0x34
    E o PC vale 0x0201
    E o contador de T-cycles vale 104

  Cenário: Executar uma instrução com um operando e deve gastar o tempo das duas buscas
    Dado que o PC vale 0x0200
    E que os endereços 0x0200 e 0x0201 contêm 0x06 e 0x2A (LD B, 0x2A)
    E que o contador de T-cycles vale 100
    Quando eu executo um passo
    Então B vale 0x2A
    E o PC vale 0x0202
    E o contador de T-cycles vale 108

  Cenário: Executar uma instrução com dois operandos e deve gastar o tempo das três buscas
    Dado que o PC vale 0x0200
    E que os endereços 0x0200, 0x0201 e 0x0202 contêm 0x01, 0x34 e 0x12 (LD BC, n16)
    E que o contador de T-cycles vale 100
    Quando eu executo um passo
    Então B vale 0x12 e C vale 0x34
    E o PC vale 0x0203
    E o contador de T-cycles vale 112

  Cenário: Executar uma instrução que lê a memória e deve gastar uma busca e uma leitura
    Dado que o PC vale 0x0200
    E que o endereço 0x0200 contém 0x7E (LD A, (HL))
    E que HL vale 0xC012
    E que o endereço 0xC012 contém 0x5D
    E que o contador de T-cycles vale 100
    Quando eu executo um passo
    Então A vale 0x5D
    E o PC vale 0x0201
    E o contador de T-cycles vale 108

  Cenário: Executar um salto e deve gastar três buscas e um passo interno
    Dado que o PC vale 0x0200
    E que os endereços 0x0200, 0x0201 e 0x0202 contêm 0xC3, 0x50 e 0x01
    E que o contador de T-cycles vale 100
    Quando eu executo um passo
    Então o PC vale 0x0150
    E o contador de T-cycles vale 116

  Cenário: Executar um empilhamento e deve gastar uma busca, um passo interno e duas escritas
    Dado que o PC vale 0x0200
    E que o endereço 0x0200 contém 0xC5 (PUSH BC)
    E que B vale 0x12 e C vale 0x34
    E que o SP vale 0xFFFE
    E que o contador de T-cycles vale 100
    Quando eu executo um passo
    Então o endereço 0xFFFD contém 0x12
    E o endereço 0xFFFC contém 0x34
    E o SP vale 0xFFFC
    E o contador de T-cycles vale 116

Funcionalidade: Instruções com prefixo

  Regra: o byte 0xCB avisa que o próximo byte é o opcode de uma
  segunda tabela. Os dois bytes são buscados, então a instrução gasta
  pelo menos 8 T-cycles.

  Cenário: Executar o byte 0x37 sem prefixo e deve executar a instrução da tabela principal
    Dado que o PC vale 0x0200
    E que o endereço 0x0200 contém 0x37 (SCF)
    E que A vale 0x12 e F vale 0x00
    E que o contador de T-cycles vale 100
    Quando eu executo um passo
    Então F vale 0x10
    E A continua 0x12
    E o PC vale 0x0201
    E o contador de T-cycles vale 104

  Cenário: Executar uma instrução com prefixo e deve buscar os dois bytes antes de executar
    Dado que o PC vale 0x0200
    E que A vale 0x12
    E que os endereços 0x0200 e 0x0201 contêm 0xCB e 0x37 (SWAP A)
    E que o contador de T-cycles vale 100
    Quando eu executo um passo
    Então A vale 0x21
    E o PC vale 0x0202
    E o contador de T-cycles vale 108
```

Nos dois cenários de executar um opcode desconhecido, o contador não anda porque a instrução não chegou a ser executada: o emulador para antes de contar o tempo dela. No hardware real, um opcode que não existe trava a CPU, e a partir daí o tempo deixa de importar.

Os cenários de decodificar descrevem o que o opcode buscado significa, segundo o manual do SM83: qual instrução é, quantos bytes ela tem depois do opcode e o que esses bytes são. No chip, decodificar não deixa nada visível de fora: nenhum registrador muda, o PC não anda e nada sai no barramento. Por isso o Então de cada cenário diz o que a instrução é, e as últimas linhas mostram que nada aconteceu ainda. Buscar os operandos e executar são as etapas seguintes, cada uma com a sua funcionalidade. O par `0x37` / `CB 37` é o caso mais claro: o mesmo byte vira duas instruções diferentes conforme o que veio antes, e as duas aparecem executadas na funcionalidade do prefixo.

O nome entre parênteses, como `LD B, n8`, é o jeito de os manuais escreverem a instrução para humanos lerem. A CPU não usa esse nome.

Os cenários do prefixo dependem também das flags: o `SCF` liga o C e desliga N e H; o `SWAP` deixa todas em 0 quando o resultado não é zero.
