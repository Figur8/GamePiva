# Nomenclatura

Este capítulo é de consulta: ele junta os nomes e as notações que os manuais do SM83 usam e que aparecem no resto do livro. Não precisa ser lido de uma vez. Volte aqui quando um nome de um capítulo ou do manual não fizer sentido.

---

## 1. Os nomes básicos

| Nome          | O que é                                                                                | Exemplo            |
| ------------- | -------------------------------------------------------------------------------------- | ------------------ |
| **Opcode**    | O número que diz qual instrução é: o primeiro byte, ou o segundo depois do prefixo CB. | `3E`               |
| **Operando**  | Um byte extra que vem depois do opcode, com o valor ou o endereço que a instrução usa. | o `05` em `3E 05`  |
| **Instrução** | O opcode mais os operandos: tudo o que a CPU busca antes de executar.                  | `3E 05` (2 bytes)  |
| **Mnemônico** | O nome da instrução para humanos lerem. A CPU nunca vê esse nome.                      | `LD A, 0x05`       |
| **Prefixo**   | Um opcode que avisa que o próximo byte é de outra tabela. No SM83, só o `CB`.          | `CB 37` = `SWAP A` |

A mesma instrução, vista de três jeitos:

```
   na memória:      3E 05
   em partes:       [opcode 3E] [operando 05]
   para humanos:    LD A, 0x05      ("coloque 5 no A")
```

## 2. Como ler uma linha do manual

Uma instrução escrita no manual tem o mnemônico e, depois, até dois alvos separados por vírgula:

```
   LD   A,   B
   │    │    └── origem:  de onde vem o valor
   │    └─────── destino: para onde o valor vai
   └──────────── o que fazer (LD = load, "carregar")
```

**O destino vem primeiro.** `LD A, B` quer dizer "A recebe o valor de B", não o contrário.

**Parênteses querem dizer "o byte que está nesse endereço".**

| Escrito          | Quer dizer                                          |
| ---------------- | --------------------------------------------------- |
| `LD A, HL`       | não existe: A tem 8 bits e HL tem 16                |
| `LD A, (HL)`     | A recebe o byte que está no endereço guardado em HL |
| `LD (HL), A`     | o byte no endereço guardado em HL recebe o A        |
| `LD A, (0xC000)` | A recebe o byte que está no endereço 0xC000         |

## 3. Os tipos de operando

Os manuais escrevem um nome curto no lugar do operando para dizer **o que esse byte extra significa**. O nome tem uma letra e um número:

- a letra diz o que o byte é: **n** = número, **a** = endereço (*address*), **e** = quanto andar (deslocamento);
- o número diz quantos bits: **8** = 1 byte, **16** = 2 bytes.

As fontes não usam exatamente os mesmos nomes. A tabela de opcodes do gbdev separa número (`n8`, `n16`) de endereço (`a8`, `a16`). O manual do montador RGBDS escreve `n16` também para endereços. Este livro usa os nomes da tabela do gbdev, porque ela deixa claro quando o byte é um endereço.

### n8: um número de 1 byte

A instrução usa o número como ele vem.

```
   bytes:  3E 05          LD A, n8
   a CPU:  busca 3E, decodifica "colocar um número no A", busca 05
           A = 5
```

### n16: um número de 2 bytes

Vem em dois bytes, com o byte baixo primeiro (little-endian, veja o capítulo *Big-endian e little-endian*).

```
   bytes:  21 34 12       LD HL, n16
   a CPU:  busca 21, busca 34 (baixo), busca 12 (alto)
           HL = 0x1234
```

### a16: um endereço de 2 bytes

Igual ao n16, mas o número é um lugar da memória: para onde pular, ou onde ler ou gravar.

```
   bytes:  C3 50 01       JP a16
   a CPU:  busca C3, busca 50 (baixo), busca 01 (alto)
           pula para o endereço 0x0150
```

### a8: meio endereço

É só o byte de baixo; o de cima é sempre `FF`. Serve para chegar com 1 byte só em `0xFF00`–`0xFFFF`, onde ficam os registradores do hardware (tela, som, botões).

```
   bytes:  F0 44          LDH A, (a8)
   a CPU:  busca F0, busca 44, monta o endereço 0xFF44
           A = o byte que está em 0xFF44
```

### e8: quanto andar

Um número com sinal, de −128 a +127, que é somado ao PC: positivo pula para frente, negativo volta. O `0xFA` vale −6 em complemento de dois (seção 3 do capítulo *Bits, bytes e operações de bits*).

```
   bytes:  18 FA          JR e8      (começando em 0x0200)
   a CPU:  busca 18 (PC = 0x0201), busca FA (PC = 0x0202)
           PC = 0x0202 − 6 = 0x01FC
```

### Resumo dos tipos de operando

| Nome  | Tamanho | É                                     | Exemplo                      |
| ----- | ------- | ------------------------------------- | ---------------------------- |
| `n8`  | 1 byte  | um número                             | `3E 05` = `LD A, 0x05`       |
| `n16` | 2 bytes | um número, byte baixo primeiro        | `21 34 12` = `LD HL, 0x1234` |
| `a16` | 2 bytes | um endereço, byte baixo primeiro      | `C3 50 01` = `JP 0x0150`     |
| `a8`  | 1 byte  | a parte baixa de um endereço `0xFFxx` | `F0 44` = `LDH A, (0xFF44)`  |
| `e8`  | 1 byte  | quanto somar ao PC, com sinal         | `18 FA` = `JR -6`            |

## 4. Os nomes que ficam no lugar dos registradores

Quando uma linha do manual vale para vários registradores, ela usa um nome genérico:

| Nome no manual   | Quer dizer                                           | Pode ser                       |
| ---------------- | ---------------------------------------------------- | ------------------------------ |
| `r8`             | um registrador de 8 bits                             | A, B, C, D, E, H, L            |
| `r16`            | um par de registradores (16 bits)                    | BC, DE, HL (às vezes SP ou AF) |
| `(HL)`           | o byte no endereço guardado em HL                    | —                              |
| `(HL+)`, `(HL-)` | o byte no endereço HL, e depois HL soma ou subtrai 1 | —                              |
| `cc`             | uma condição das flags                               | Z, NZ, C, NC                   |
| `u3`             | o número de um bit, de 0 a 7                         | `BIT 7, A` testa o bit 7 do A  |
| `vec`            | um dos 8 endereços fixos do `RST`                    | 0x00, 0x08, ..., 0x38          |

As condições `cc`:

| Condição | Verdadeira quando       |
| -------- | ----------------------- |
| `Z`      | a flag Z está ligada    |
| `NZ`     | a flag Z está desligada |
| `C`      | a flag C está ligada    |
| `NC`     | a flag C está desligada |

Assim, `LD r8, n8` é uma linha que vale para `LD A, n8`, `LD B, n8`, `LD C, n8` e o resto; `JR cc, e8` vale para `JR Z, e8`, `JR NZ, e8`, `JR C, e8` e `JR NC, e8`.

## 5. Como os números são escritos

O mesmo número aparece escrito de jeitos diferentes, conforme a fonte:

| Escrito  | Onde aparece                              | Vale |
| -------- | ----------------------------------------- | ---- |
| `0x0150` | este livro                                | 336  |
| `$0150`  | Pan Docs e montadores de Game Boy (RGBDS) | 336  |
| `0150h`  | manuais antigos                           | 336  |
| `%1010`  | binário em montadores de Game Boy         | 10   |
| `0b1010` | binário neste livro                       | 10   |

Todos são o mesmo valor; muda só o costume de quem escreveu.
