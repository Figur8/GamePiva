# Tabela de opcodes

Este apêndice é de consulta: ele lista todos os opcodes do SM83, com o tamanho e o tempo de cada instrução. Os nomes dos operandos (`n8`, `n16`, `a8`, `a16`, `e8`) e dos registradores seguem o capítulo de nomenclatura.

**Como ler as colunas:**

- **Opcode:** o primeiro byte da instrução.
- **Instrução:** o mnemônico, com o destino antes da vírgula e a origem depois. Parênteses querem dizer "o byte no endereço".
- **Bytes:** o tamanho da instrução inteira, contando o opcode. É o que o decode usa para saber quantos operandos buscar: um tamanho de 3 quer dizer 2 bytes de operando.
- **T-cycles:** o tempo da instrução inteira, já com a busca do opcode, a busca dos operandos, as leituras e escritas de dados e os passos internos. Nas instruções condicionais aparecem dois valores: o primeiro quando a condição é verdadeira (o salto, a chamada ou o retorno acontece) e o segundo quando é falsa.

Os opcodes marcados com "não existe" travam a CPU no hardware real. O `0xCB` não é uma instrução: ele avisa que o próximo byte é o opcode da segunda tabela (seção 2).

---

## 1. Tabela principal


### 0x00 a 0x0F

| Opcode | Instrução      | Bytes | T-cycles |
| ------ | -------------- | ----- | -------- |
| `00`   | `NOP`          | 1     | 4        |
| `01`   | `LD BC, n16`   | 3     | 12       |
| `02`   | `LD (BC), A`   | 1     | 8        |
| `03`   | `INC BC`       | 1     | 8        |
| `04`   | `INC B`        | 1     | 4        |
| `05`   | `DEC B`        | 1     | 4        |
| `06`   | `LD B, n8`     | 2     | 8        |
| `07`   | `RLCA`         | 1     | 4        |
| `08`   | `LD (a16), SP` | 3     | 20       |
| `09`   | `ADD HL, BC`   | 1     | 8        |
| `0A`   | `LD A, (BC)`   | 1     | 8        |
| `0B`   | `DEC BC`       | 1     | 8        |
| `0C`   | `INC C`        | 1     | 4        |
| `0D`   | `DEC C`        | 1     | 4        |
| `0E`   | `LD C, n8`     | 2     | 8        |
| `0F`   | `RRCA`         | 1     | 4        |

### 0x10 a 0x1F

| Opcode | Instrução    | Bytes | T-cycles |
| ------ | ------------ | ----- | -------- |
| `10`   | `STOP`       | 2     | 4        |
| `11`   | `LD DE, n16` | 3     | 12       |
| `12`   | `LD (DE), A` | 1     | 8        |
| `13`   | `INC DE`     | 1     | 8        |
| `14`   | `INC D`      | 1     | 4        |
| `15`   | `DEC D`      | 1     | 4        |
| `16`   | `LD D, n8`   | 2     | 8        |
| `17`   | `RLA`        | 1     | 4        |
| `18`   | `JR e8`      | 2     | 12       |
| `19`   | `ADD HL, DE` | 1     | 8        |
| `1A`   | `LD A, (DE)` | 1     | 8        |
| `1B`   | `DEC DE`     | 1     | 8        |
| `1C`   | `INC E`      | 1     | 4        |
| `1D`   | `DEC E`      | 1     | 4        |
| `1E`   | `LD E, n8`   | 2     | 8        |
| `1F`   | `RRA`        | 1     | 4        |

### 0x20 a 0x2F

| Opcode | Instrução     | Bytes | T-cycles |
| ------ | ------------- | ----- | -------- |
| `20`   | `JR NZ, e8`   | 2     | 12 / 8   |
| `21`   | `LD HL, n16`  | 3     | 12       |
| `22`   | `LD (HL+), A` | 1     | 8        |
| `23`   | `INC HL`      | 1     | 8        |
| `24`   | `INC H`       | 1     | 4        |
| `25`   | `DEC H`       | 1     | 4        |
| `26`   | `LD H, n8`    | 2     | 8        |
| `27`   | `DAA`         | 1     | 4        |
| `28`   | `JR Z, e8`    | 2     | 12 / 8   |
| `29`   | `ADD HL, HL`  | 1     | 8        |
| `2A`   | `LD A, (HL+)` | 1     | 8        |
| `2B`   | `DEC HL`      | 1     | 8        |
| `2C`   | `INC L`       | 1     | 4        |
| `2D`   | `DEC L`       | 1     | 4        |
| `2E`   | `LD L, n8`    | 2     | 8        |
| `2F`   | `CPL`         | 1     | 4        |

### 0x30 a 0x3F

| Opcode | Instrução     | Bytes | T-cycles |
| ------ | ------------- | ----- | -------- |
| `30`   | `JR NC, e8`   | 2     | 12 / 8   |
| `31`   | `LD SP, n16`  | 3     | 12       |
| `32`   | `LD (HL-), A` | 1     | 8        |
| `33`   | `INC SP`      | 1     | 8        |
| `34`   | `INC (HL)`    | 1     | 12       |
| `35`   | `DEC (HL)`    | 1     | 12       |
| `36`   | `LD (HL), n8` | 2     | 12       |
| `37`   | `SCF`         | 1     | 4        |
| `38`   | `JR C, e8`    | 2     | 12 / 8   |
| `39`   | `ADD HL, SP`  | 1     | 8        |
| `3A`   | `LD A, (HL-)` | 1     | 8        |
| `3B`   | `DEC SP`      | 1     | 8        |
| `3C`   | `INC A`       | 1     | 4        |
| `3D`   | `DEC A`       | 1     | 4        |
| `3E`   | `LD A, n8`    | 2     | 8        |
| `3F`   | `CCF`         | 1     | 4        |

### 0x40 a 0x4F

| Opcode | Instrução    | Bytes | T-cycles |
| ------ | ------------ | ----- | -------- |
| `40`   | `LD B, B`    | 1     | 4        |
| `41`   | `LD B, C`    | 1     | 4        |
| `42`   | `LD B, D`    | 1     | 4        |
| `43`   | `LD B, E`    | 1     | 4        |
| `44`   | `LD B, H`    | 1     | 4        |
| `45`   | `LD B, L`    | 1     | 4        |
| `46`   | `LD B, (HL)` | 1     | 8        |
| `47`   | `LD B, A`    | 1     | 4        |
| `48`   | `LD C, B`    | 1     | 4        |
| `49`   | `LD C, C`    | 1     | 4        |
| `4A`   | `LD C, D`    | 1     | 4        |
| `4B`   | `LD C, E`    | 1     | 4        |
| `4C`   | `LD C, H`    | 1     | 4        |
| `4D`   | `LD C, L`    | 1     | 4        |
| `4E`   | `LD C, (HL)` | 1     | 8        |
| `4F`   | `LD C, A`    | 1     | 4        |

### 0x50 a 0x5F

| Opcode | Instrução    | Bytes | T-cycles |
| ------ | ------------ | ----- | -------- |
| `50`   | `LD D, B`    | 1     | 4        |
| `51`   | `LD D, C`    | 1     | 4        |
| `52`   | `LD D, D`    | 1     | 4        |
| `53`   | `LD D, E`    | 1     | 4        |
| `54`   | `LD D, H`    | 1     | 4        |
| `55`   | `LD D, L`    | 1     | 4        |
| `56`   | `LD D, (HL)` | 1     | 8        |
| `57`   | `LD D, A`    | 1     | 4        |
| `58`   | `LD E, B`    | 1     | 4        |
| `59`   | `LD E, C`    | 1     | 4        |
| `5A`   | `LD E, D`    | 1     | 4        |
| `5B`   | `LD E, E`    | 1     | 4        |
| `5C`   | `LD E, H`    | 1     | 4        |
| `5D`   | `LD E, L`    | 1     | 4        |
| `5E`   | `LD E, (HL)` | 1     | 8        |
| `5F`   | `LD E, A`    | 1     | 4        |

### 0x60 a 0x6F

| Opcode | Instrução    | Bytes | T-cycles |
| ------ | ------------ | ----- | -------- |
| `60`   | `LD H, B`    | 1     | 4        |
| `61`   | `LD H, C`    | 1     | 4        |
| `62`   | `LD H, D`    | 1     | 4        |
| `63`   | `LD H, E`    | 1     | 4        |
| `64`   | `LD H, H`    | 1     | 4        |
| `65`   | `LD H, L`    | 1     | 4        |
| `66`   | `LD H, (HL)` | 1     | 8        |
| `67`   | `LD H, A`    | 1     | 4        |
| `68`   | `LD L, B`    | 1     | 4        |
| `69`   | `LD L, C`    | 1     | 4        |
| `6A`   | `LD L, D`    | 1     | 4        |
| `6B`   | `LD L, E`    | 1     | 4        |
| `6C`   | `LD L, H`    | 1     | 4        |
| `6D`   | `LD L, L`    | 1     | 4        |
| `6E`   | `LD L, (HL)` | 1     | 8        |
| `6F`   | `LD L, A`    | 1     | 4        |

### 0x70 a 0x7F

| Opcode | Instrução    | Bytes | T-cycles |
| ------ | ------------ | ----- | -------- |
| `70`   | `LD (HL), B` | 1     | 8        |
| `71`   | `LD (HL), C` | 1     | 8        |
| `72`   | `LD (HL), D` | 1     | 8        |
| `73`   | `LD (HL), E` | 1     | 8        |
| `74`   | `LD (HL), H` | 1     | 8        |
| `75`   | `LD (HL), L` | 1     | 8        |
| `76`   | `HALT`       | 1     | 4        |
| `77`   | `LD (HL), A` | 1     | 8        |
| `78`   | `LD A, B`    | 1     | 4        |
| `79`   | `LD A, C`    | 1     | 4        |
| `7A`   | `LD A, D`    | 1     | 4        |
| `7B`   | `LD A, E`    | 1     | 4        |
| `7C`   | `LD A, H`    | 1     | 4        |
| `7D`   | `LD A, L`    | 1     | 4        |
| `7E`   | `LD A, (HL)` | 1     | 8        |
| `7F`   | `LD A, A`    | 1     | 4        |

### 0x80 a 0x8F

| Opcode | Instrução     | Bytes | T-cycles |
| ------ | ------------- | ----- | -------- |
| `80`   | `ADD A, B`    | 1     | 4        |
| `81`   | `ADD A, C`    | 1     | 4        |
| `82`   | `ADD A, D`    | 1     | 4        |
| `83`   | `ADD A, E`    | 1     | 4        |
| `84`   | `ADD A, H`    | 1     | 4        |
| `85`   | `ADD A, L`    | 1     | 4        |
| `86`   | `ADD A, (HL)` | 1     | 8        |
| `87`   | `ADD A, A`    | 1     | 4        |
| `88`   | `ADC A, B`    | 1     | 4        |
| `89`   | `ADC A, C`    | 1     | 4        |
| `8A`   | `ADC A, D`    | 1     | 4        |
| `8B`   | `ADC A, E`    | 1     | 4        |
| `8C`   | `ADC A, H`    | 1     | 4        |
| `8D`   | `ADC A, L`    | 1     | 4        |
| `8E`   | `ADC A, (HL)` | 1     | 8        |
| `8F`   | `ADC A, A`    | 1     | 4        |

### 0x90 a 0x9F

| Opcode | Instrução     | Bytes | T-cycles |
| ------ | ------------- | ----- | -------- |
| `90`   | `SUB B`       | 1     | 4        |
| `91`   | `SUB C`       | 1     | 4        |
| `92`   | `SUB D`       | 1     | 4        |
| `93`   | `SUB E`       | 1     | 4        |
| `94`   | `SUB H`       | 1     | 4        |
| `95`   | `SUB L`       | 1     | 4        |
| `96`   | `SUB (HL)`    | 1     | 8        |
| `97`   | `SUB A`       | 1     | 4        |
| `98`   | `SBC A, B`    | 1     | 4        |
| `99`   | `SBC A, C`    | 1     | 4        |
| `9A`   | `SBC A, D`    | 1     | 4        |
| `9B`   | `SBC A, E`    | 1     | 4        |
| `9C`   | `SBC A, H`    | 1     | 4        |
| `9D`   | `SBC A, L`    | 1     | 4        |
| `9E`   | `SBC A, (HL)` | 1     | 8        |
| `9F`   | `SBC A, A`    | 1     | 4        |

### 0xA0 a 0xAF

| Opcode | Instrução  | Bytes | T-cycles |
| ------ | ---------- | ----- | -------- |
| `A0`   | `AND B`    | 1     | 4        |
| `A1`   | `AND C`    | 1     | 4        |
| `A2`   | `AND D`    | 1     | 4        |
| `A3`   | `AND E`    | 1     | 4        |
| `A4`   | `AND H`    | 1     | 4        |
| `A5`   | `AND L`    | 1     | 4        |
| `A6`   | `AND (HL)` | 1     | 8        |
| `A7`   | `AND A`    | 1     | 4        |
| `A8`   | `XOR B`    | 1     | 4        |
| `A9`   | `XOR C`    | 1     | 4        |
| `AA`   | `XOR D`    | 1     | 4        |
| `AB`   | `XOR E`    | 1     | 4        |
| `AC`   | `XOR H`    | 1     | 4        |
| `AD`   | `XOR L`    | 1     | 4        |
| `AE`   | `XOR (HL)` | 1     | 8        |
| `AF`   | `XOR A`    | 1     | 4        |

### 0xB0 a 0xBF

| Opcode | Instrução | Bytes | T-cycles |
| ------ | --------- | ----- | -------- |
| `B0`   | `OR B`    | 1     | 4        |
| `B1`   | `OR C`    | 1     | 4        |
| `B2`   | `OR D`    | 1     | 4        |
| `B3`   | `OR E`    | 1     | 4        |
| `B4`   | `OR H`    | 1     | 4        |
| `B5`   | `OR L`    | 1     | 4        |
| `B6`   | `OR (HL)` | 1     | 8        |
| `B7`   | `OR A`    | 1     | 4        |
| `B8`   | `CP B`    | 1     | 4        |
| `B9`   | `CP C`    | 1     | 4        |
| `BA`   | `CP D`    | 1     | 4        |
| `BB`   | `CP E`    | 1     | 4        |
| `BC`   | `CP H`    | 1     | 4        |
| `BD`   | `CP L`    | 1     | 4        |
| `BE`   | `CP (HL)` | 1     | 8        |
| `BF`   | `CP A`    | 1     | 4        |

### 0xC0 a 0xCF

| Opcode | Instrução      | Bytes | T-cycles |
| ------ | -------------- | ----- | -------- |
| `C0`   | `RET NZ`       | 1     | 20 / 8   |
| `C1`   | `POP BC`       | 1     | 12       |
| `C2`   | `JP NZ, a16`   | 3     | 16 / 12  |
| `C3`   | `JP a16`       | 3     | 16       |
| `C4`   | `CALL NZ, a16` | 3     | 24 / 12  |
| `C5`   | `PUSH BC`      | 1     | 16       |
| `C6`   | `ADD A, n8`    | 2     | 8        |
| `C7`   | `RST 0x00`     | 1     | 16       |
| `C8`   | `RET Z`        | 1     | 20 / 8   |
| `C9`   | `RET`          | 1     | 16       |
| `CA`   | `JP Z, a16`    | 3     | 16 / 12  |
| `CB`   | prefixo CB     | 1     | —        |
| `CC`   | `CALL Z, a16`  | 3     | 24 / 12  |
| `CD`   | `CALL a16`     | 3     | 24       |
| `CE`   | `ADC A, n8`    | 2     | 8        |
| `CF`   | `RST 0x08`     | 1     | 16       |

### 0xD0 a 0xDF

| Opcode | Instrução      | Bytes | T-cycles |
| ------ | -------------- | ----- | -------- |
| `D0`   | `RET NC`       | 1     | 20 / 8   |
| `D1`   | `POP DE`       | 1     | 12       |
| `D2`   | `JP NC, a16`   | 3     | 16 / 12  |
| `D3`   | não existe     | —     | —        |
| `D4`   | `CALL NC, a16` | 3     | 24 / 12  |
| `D5`   | `PUSH DE`      | 1     | 16       |
| `D6`   | `SUB n8`       | 2     | 8        |
| `D7`   | `RST 0x10`     | 1     | 16       |
| `D8`   | `RET C`        | 1     | 20 / 8   |
| `D9`   | `RETI`         | 1     | 16       |
| `DA`   | `JP C, a16`    | 3     | 16 / 12  |
| `DB`   | não existe     | —     | —        |
| `DC`   | `CALL C, a16`  | 3     | 24 / 12  |
| `DD`   | não existe     | —     | —        |
| `DE`   | `SBC A, n8`    | 2     | 8        |
| `DF`   | `RST 0x18`     | 1     | 16       |

### 0xE0 a 0xEF

| Opcode | Instrução     | Bytes | T-cycles |
| ------ | ------------- | ----- | -------- |
| `E0`   | `LDH (a8), A` | 2     | 12       |
| `E1`   | `POP HL`      | 1     | 12       |
| `E2`   | `LDH (C), A`  | 1     | 8        |
| `E3`   | não existe    | —     | —        |
| `E4`   | não existe    | —     | —        |
| `E5`   | `PUSH HL`     | 1     | 16       |
| `E6`   | `AND n8`      | 2     | 8        |
| `E7`   | `RST 0x20`    | 1     | 16       |
| `E8`   | `ADD SP, e8`  | 2     | 16       |
| `E9`   | `JP HL`       | 1     | 4        |
| `EA`   | `LD (a16), A` | 3     | 16       |
| `EB`   | não existe    | —     | —        |
| `EC`   | não existe    | —     | —        |
| `ED`   | não existe    | —     | —        |
| `EE`   | `XOR n8`      | 2     | 8        |
| `EF`   | `RST 0x28`    | 1     | 16       |

### 0xF0 a 0xFF

| Opcode | Instrução        | Bytes | T-cycles |
| ------ | ---------------- | ----- | -------- |
| `F0`   | `LDH A, (a8)`    | 2     | 12       |
| `F1`   | `POP AF`         | 1     | 12       |
| `F2`   | `LDH A, (C)`     | 1     | 8        |
| `F3`   | `DI`             | 1     | 4        |
| `F4`   | não existe       | —     | —        |
| `F5`   | `PUSH AF`        | 1     | 16       |
| `F6`   | `OR n8`          | 2     | 8        |
| `F7`   | `RST 0x30`       | 1     | 16       |
| `F8`   | `LD HL, SP + e8` | 2     | 12       |
| `F9`   | `LD SP, HL`      | 1     | 8        |
| `FA`   | `LD A, (a16)`    | 3     | 16       |
| `FB`   | `EI`             | 1     | 4        |
| `FC`   | não existe       | —     | —        |
| `FD`   | não existe       | —     | —        |
| `FE`   | `CP n8`          | 2     | 8        |
| `FF`   | `RST 0x38`       | 1     | 16       |

---

## 2. Tabela do prefixo CB

Toda instrução com prefixo tem **2 bytes**: o `CB` e o opcode da segunda tabela. Essa tabela é regular: os 2 bits de cima dizem a operação, os 3 do meio dizem qual operação de rotação ou qual bit, e os 3 de baixo dizem o registrador, com a mesma ordem da tabela de 3 bits dos registradores.

```
   CB  x x  y y y  z z z
       │    │      └── registrador: B C D E H L (HL) A
       │    └───────── operação de rotação, ou número do bit (0 a 7)
       └────────────── 00 rotações e deslocamentos, 01 BIT, 10 RES, 11 SET
```

**T-cycles:** 8 com um registrador; 16 com `(HL)`, porque lê e grava o byte na memória; 12 no `BIT n, (HL)`, que só lê.

### 2.1 Rotações e deslocamentos (`CB 00` a `CB 3F`)

| Operação | `B`  | `C`  | `D`  | `E`  | `H`  | `L`  | `(HL)` | `A`  |
| -------- | ---- | ---- | ---- | ---- | ---- | ---- | ------ | ---- |
| `RLC`    | `00` | `01` | `02` | `03` | `04` | `05` | `06`   | `07` |
| `RRC`    | `08` | `09` | `0A` | `0B` | `0C` | `0D` | `0E`   | `0F` |
| `RL`     | `10` | `11` | `12` | `13` | `14` | `15` | `16`   | `17` |
| `RR`     | `18` | `19` | `1A` | `1B` | `1C` | `1D` | `1E`   | `1F` |
| `SLA`    | `20` | `21` | `22` | `23` | `24` | `25` | `26`   | `27` |
| `SRA`    | `28` | `29` | `2A` | `2B` | `2C` | `2D` | `2E`   | `2F` |
| `SWAP`   | `30` | `31` | `32` | `33` | `34` | `35` | `36`   | `37` |
| `SRL`    | `38` | `39` | `3A` | `3B` | `3C` | `3D` | `3E`   | `3F` |

### 2.2 `BIT n, r`: testa o bit n: liga a flag Z se o bit for 0 (`CB 40 a CB 7F`)

| Bit | `B`  | `C`  | `D`  | `E`  | `H`  | `L`  | `(HL)` | `A`  |
| --- | ---- | ---- | ---- | ---- | ---- | ---- | ------ | ---- |
| 0   | `40` | `41` | `42` | `43` | `44` | `45` | `46`   | `47` |
| 1   | `48` | `49` | `4A` | `4B` | `4C` | `4D` | `4E`   | `4F` |
| 2   | `50` | `51` | `52` | `53` | `54` | `55` | `56`   | `57` |
| 3   | `58` | `59` | `5A` | `5B` | `5C` | `5D` | `5E`   | `5F` |
| 4   | `60` | `61` | `62` | `63` | `64` | `65` | `66`   | `67` |
| 5   | `68` | `69` | `6A` | `6B` | `6C` | `6D` | `6E`   | `6F` |
| 6   | `70` | `71` | `72` | `73` | `74` | `75` | `76`   | `77` |
| 7   | `78` | `79` | `7A` | `7B` | `7C` | `7D` | `7E`   | `7F` |

### 2.3 `RES n, r`: desliga o bit n (`CB 80 a CB BF`)

| Bit | `B`  | `C`  | `D`  | `E`  | `H`  | `L`  | `(HL)` | `A`  |
| --- | ---- | ---- | ---- | ---- | ---- | ---- | ------ | ---- |
| 0   | `80` | `81` | `82` | `83` | `84` | `85` | `86`   | `87` |
| 1   | `88` | `89` | `8A` | `8B` | `8C` | `8D` | `8E`   | `8F` |
| 2   | `90` | `91` | `92` | `93` | `94` | `95` | `96`   | `97` |
| 3   | `98` | `99` | `9A` | `9B` | `9C` | `9D` | `9E`   | `9F` |
| 4   | `A0` | `A1` | `A2` | `A3` | `A4` | `A5` | `A6`   | `A7` |
| 5   | `A8` | `A9` | `AA` | `AB` | `AC` | `AD` | `AE`   | `AF` |
| 6   | `B0` | `B1` | `B2` | `B3` | `B4` | `B5` | `B6`   | `B7` |
| 7   | `B8` | `B9` | `BA` | `BB` | `BC` | `BD` | `BE`   | `BF` |

### 2.4 `SET n, r`: liga o bit n (`CB C0 a CB FF`)

| Bit | `B`  | `C`  | `D`  | `E`  | `H`  | `L`  | `(HL)` | `A`  |
| --- | ---- | ---- | ---- | ---- | ---- | ---- | ------ | ---- |
| 0   | `C0` | `C1` | `C2` | `C3` | `C4` | `C5` | `C6`   | `C7` |
| 1   | `C8` | `C9` | `CA` | `CB` | `CC` | `CD` | `CE`   | `CF` |
| 2   | `D0` | `D1` | `D2` | `D3` | `D4` | `D5` | `D6`   | `D7` |
| 3   | `D8` | `D9` | `DA` | `DB` | `DC` | `DD` | `DE`   | `DF` |
| 4   | `E0` | `E1` | `E2` | `E3` | `E4` | `E5` | `E6`   | `E7` |
| 5   | `E8` | `E9` | `EA` | `EB` | `EC` | `ED` | `EE`   | `EF` |
| 6   | `F0` | `F1` | `F2` | `F3` | `F4` | `F5` | `F6`   | `F7` |
| 7   | `F8` | `F9` | `FA` | `FB` | `FC` | `FD` | `FE`   | `FF` |

Para ler essas tabelas: encontre a linha da operação (ou do bit) e a coluna do registrador. O valor na célula é o segundo byte. Por exemplo, `SWAP A` é a linha `SWAP` com a coluna `A`: `37`, então a instrução completa é `CB 37`.
