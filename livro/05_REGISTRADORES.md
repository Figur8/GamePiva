# Registradores

Este documento está dividido em duas partes:

- **Parte 1: o conceito geral.** O que é um registrador, por que uma CPU tem tão poucos, e como as CPUs costumam organizá-los. Nesta parte não aparece nenhum registrador do Game Boy.
- **Parte 2: os registradores do Game Boy clássico.** Os registradores do SM83, os pares, o papel de cada um, o estado depois do boot e como isso ficou no código do projeto, com cenários de teste.

Se um trecho da Parte 1 citar `AF`, `HL` ou `0x0100`, ele está no lugar errado.

---

# PARTE 1: Registradores em geral

## 1. O que é um registrador

Um registrador é uma caixinha de memória **dentro da CPU**. Ele guarda um número, igual a uma posição da RAM, mas com três diferenças:

- **Fica dentro do processador.** Não precisa passar pelo barramento para ser lido ou escrito.
- **É muito rápido.** A CPU lê e escreve um registrador dentro de um único passo de uma instrução.
- **São pouquíssimos.** Uma CPU de 8 bits costuma ter menos de dez; a RAM tem milhares de posições.

Pense numa cozinha: a RAM é a despensa, cheia de prateleiras; os registradores são a bancada ao lado do fogão. Cabe pouca coisa na bancada, mas é ali que o cozinheiro trabalha. Para usar um ingrediente da despensa, ele primeiro traz para a bancada.

```
          CPU                                RAM
   ┌──────────────────────┐          ┌─────────────────┐
   │  registradores       │          │ 0x0000:  ..     │
   │  ┌────┐ ┌────┐       │ barra-   │ 0x0001:  ..     │
   │  │ R1 │ │ R2 │ ...   │<───────> │ 0x0002:  ..     │
   │  └────┘ └────┘       │ mento    │   ...           │
   │  ┌───────────────┐   │          │ 0xFFFF:  ..     │
   │  │ circuito de   │   │          └─────────────────┘
   │  │ contas (ALU)  │   │
   │  └───────────────┘   │
   └──────────────────────┘
```

(Os nomes `R1` e `R2` são de uma CPU fictícia.)

## 2. Por que tão poucos

Dois motivos, um de custo e outro de espaço na instrução:

1. **Cada bit de registrador custa transistores.** Um registrador é feito de células que guardam um bit cada (flip-flops ou latches). Em chips dos anos 70 e 80, cada célula pesava no tamanho e no preço do chip.
2. **A instrução precisa dizer qual registrador usar.** Se a CPU tem 8 registradores, a instrução gasta 3 bits para escolher um (2³ = 8). Com 16 registradores, gasta 4 bits. Numa CPU em que a instrução tem só 1 byte, cada bit é disputado.

Por isso CPUs antigas têm poucos registradores, e CPUs modernas, com instruções maiores e bilhões de transistores, têm dezenas.

## 3. Tipos de registradores

Quase toda CPU tem estes papéis, mesmo que mude o nome:

| Papel                | O que guarda                                    | Exemplo do que faz                      |
| -------------------- | ----------------------------------------------- | --------------------------------------- |
| Acumulador           | O resultado das contas                          | "soma 5 no acumulador"                  |
| Uso geral            | Qualquer valor que o programa precisa ter à mão | contadores, valores temporários         |
| Ponteiro             | Um endereço de memória                          | "leia o byte no endereço que eu guardo" |
| Contador de programa | O endereço da próxima instrução (PC)            | anda sozinho a cada byte de código lido |
| Ponteiro de pilha    | Onde a pilha está agora (SP)                    | veja o `06_STACK_POINTER.md`               |
| Flags (ou status)    | Bits que lembram como foi a última conta        | "deu zero?", "passou do limite?"        |

Algumas CPUs juntam papéis. Num projeto *de acumulador*, quase toda conta passa obrigatoriamente por um registrador especial. Num projeto *de uso geral*, qualquer registrador pode receber o resultado de qualquer conta.

## 4. Registradores que se juntam

Uma CPU de 8 bits faz contas de 8 bits, mas endereços costumam ter 16 bits (65.536 posições). Para lidar com endereços, muitas CPUs deixam usar **dois registradores de 8 bits como se fossem um de 16**. Um guarda o byte alto, o outro o byte baixo.

```
   registrador X (8 bits)   registrador Y (8 bits)
   ┌──────────────────┐     ┌──────────────────┐
   │       0x12       │     │       0x34       │
   └──────────────────┘     └──────────────────┘
            alto                   baixo

   lidos juntos como "XY" (16 bits) = 0x1234
```

Não existe um registrador de 16 bits escondido. São as mesmas duas caixinhas; a CPU só tem instruções que leem e escrevem as duas de uma vez. O x86 faz isso até hoje: `AX` é o par formado por `AH` (alto) e `AL` (baixo).

Juntar e separar os dois bytes é exatamente o que o `01_BITS_E_BYTES.md` explica nas operações `<<`, `>>`, `|` e `&`.

## 5. Comparação entre CPUs

| CPU           | Largura | Uso geral                               | Especiais                | Pares de 8 bits  |
| ------------- | ------- | --------------------------------------- | ------------------------ | ---------------- |
| 6502          | 8 bits  | A (acumulador), X, Y                    | PC, S (pilha), P (flags) | não tem          |
| Z80           | 8 bits  | A, B, C, D, E, H, L e uma cópia de cada | PC, SP, IX, IY, F        | AF, BC, DE, HL   |
| x86 (16 bits) | 16 bits | AX, BX, CX, DX, SI, DI, BP              | IP, SP, FLAGS            | AX = AH:AL, etc. |
| ARM (32 bits) | 32 bits | R0 a R12                                | SP, LR, PC, CPSR         | não precisa      |

## 6. Riscos e confusões comuns

- **Registrador não é variável.** Em C você declara quantas variáveis quiser; a CPU tem um número fixo de registradores. O compilador decide o que vai para registrador e o que vai para a RAM.
- **O par não é um terceiro registrador.** Escrever no par muda os dois de 8 bits, e escrever num de 8 bits muda o par.
- **Flags mudam sozinhas.** Muitas instruções alteram as flags como efeito colateral. Um valor de flag só vale até a próxima conta.
- **Valor inicial.** Ao ligar, o conteúdo dos registradores não é garantido em muitas CPUs. Quem deixa tudo num estado conhecido é o código de boot.

## 7. Resumo da Parte 1

```
   RAM (muita, longe) ──── trazer para perto ───> registradores (poucos, rápidos)
                                                      │
                     ┌────────────────────────────────┤
                     ▼                                ▼
          contas no acumulador / uso geral     especiais: PC, SP, flags
                     │
                     ▼
          dois de 8 bits podem virar um par de 16 bits (endereços)
```

---

# PARTE 2: os registradores do Game Boy clássico (SM83)

## 8. Características dos registradores no SM83

A CPU do Game Boy (SM83) é parente do Z80, mas mais enxuta:

- **Oito registradores de 8 bits:** A, F, B, C, D, E, H e L.
- **Dois registradores de 16 bits:** SP e PC. Eles não se dividem em metades.
- **Quatro pares:** AF, BC, DE e HL. O primeiro de cada nome é o byte alto.
- **Projeto de acumulador:** as contas de 8 bits (somar, subtrair, E, OU, comparar) sempre deixam o resultado no A.
- **Sem os extras do Z80:** não existe o conjunto duplicado (`AF'`, `BC'`...), nem `IX` e `IY`.

```
   ┌────────┬────────┐
   │   A    │   F    │   AF   (acumulador e flags)
   ├────────┼────────┤
   │   B    │   C    │   BC
   ├────────┼────────┤
   │   D    │   E    │   DE
   ├────────┼────────┤
   │   H    │   L    │   HL   (o ponteiro preferido)
   ├────────┴────────┤
   │       SP        │   ponteiro de pilha (16 bits)
   ├─────────────────┤
   │       PC        │   contador de programa (16 bits)
   └─────────────────┘
     alto      baixo
```

## 9. O papel de cada registrador

| Registrador | Bits | Papel principal                                                |
| ----------- | ---- | -------------------------------------------------------------- |
| A           | 8    | Acumulador: recebe o resultado das contas de 8 bits            |
| F           | 8    | Flags: Z, N, H e C nos 4 bits de cima; os 4 de baixo são 0     |
| B, C        | 8    | Uso geral; juntos (BC), muito usados como contador ou ponteiro |
| D, E        | 8    | Uso geral; juntos (DE), muito usados como ponteiro de destino  |
| H, L        | 8    | Uso geral; juntos (HL), o ponteiro com mais instruções         |
| SP          | 16   | Ponteiro de pilha (veja o `06_STACK_POINTER.md`)                  |
| PC          | 16   | Endereço da próxima instrução                                  |

Por que o HL é especial: várias instruções usam o byte **no endereço guardado em HL** como se fosse um registrador. Escreve-se `(HL)`, com parênteses. `LD A, (HL)` quer dizer "copie para o A o byte que está no endereço HL". Existem também `LD A, (HL+)` e `LD A, (HL-)`, que leem e já andam o HL, ótimos para percorrer listas. BC e DE também servem de ponteiro, mas em bem menos instruções.

O nome HL vem disso: **H**igh e **L**ow, as duas metades de um endereço.

## 10. Os pares e a ordem dos bytes

No par, o primeiro registrador é sempre o **alto**:

| Par | Byte alto | Byte baixo | Exemplo                          |
| --- | --------- | ---------- | -------------------------------- |
| AF  | A         | F          | A = 0x01, F = 0xB0 → AF = 0x01B0 |
| BC  | B         | C          | B = 0x00, C = 0x13 → BC = 0x0013 |
| DE  | D         | E          | D = 0x00, E = 0xD8 → DE = 0x00D8 |
| HL  | H         | L          | H = 0x01, L = 0x4D → HL = 0x014D |

Isso é sobre **o registrador**, não sobre a memória. Quando um par vai para a memória (num PUSH, por exemplo), aí entra o little-endian: o byte baixo fica no endereço menor. As duas ideias estão separadas no `02_ENDIANNESS.md`.

## 11. O registrador F

O F não guarda um número: cada bit é um interruptor. A explicação completa, com máscaras e receitas em C, está na seção 10 do `01_BITS_E_BYTES.md`. O resumo:

```
   bit:   7   6   5   4   3   2   1   0
          Z   N   H   C   0   0   0   0
```

Os 4 bits de baixo **não existem no hardware**: não há célula para guardá-los, então sempre são lidos como 0. Quase toda instrução só mexe nas 4 flags, então isso só aparece quando o programa escreve no F um byte inteiro, o que acontece no `POP AF`. Se a pilha trouxer `0xFF`, o F fica `0xF0`.

## 12. Como a instrução escolhe um registrador

As instruções de 8 bits usam 3 bits do opcode para dizer qual registrador usar. A tabela é sempre a mesma:

| Código | 000 | 001 | 010 | 011 | 100 | 101 | 110  | 111 |
| ------ | --- | --- | --- | --- | --- | --- | ---- | --- |
| Alvo   | B   | C   | D   | E   | H   | L   | (HL) | A   |

Exemplo: `LD B, C` (copiar C para B) é o opcode `0x41`, que em binário é `01 000 001`. Os dois primeiros bits dizem "é um LD entre registradores", `000` é o destino (B) e `001` é a origem (C).

O F não aparece na tabela: nenhuma instrução de 8 bits usa o F como registrador comum. O código `110` não é um registrador, é o byte no endereço HL.

Isso vai importar no decodificador de instruções: em vez de escrever 64 casos de `LD r, r'` à mão, dá para extrair os bits e escolher o registrador por essa tabela.

## 13. O estado depois do boot

Ao ligar, quem prepara os registradores é a boot ROM. Quando ela termina e o jogo começa em `0x0100`, o DMG está assim ([Pan Docs, Power Up Sequence](https://gbdev.io/pandocs/Power_Up_Sequence.html)):

| Registrador | Valor        | De onde vem                                                      |
| ----------- | ------------ | ---------------------------------------------------------------- |
| A           | 0x01         | Sobra da escrita em FF50 que desliga a boot ROM                  |
| F           | 0xB0 ou 0x80 | Z = 1, N = 0; H e C ligados se o checksum do cabeçalho não for 0 |
| B           | 0x00         | Sobra do trabalho da boot ROM                                    |
| C           | 0x13         | Sobra do trabalho da boot ROM                                    |
| D           | 0x00         | Sobra do trabalho da boot ROM                                    |
| E           | 0xD8         | Sobra do trabalho da boot ROM                                    |
| H           | 0x01         | Sobra do trabalho da boot ROM                                    |
| L           | 0x4D         | Sobra do trabalho da boot ROM                                    |
| SP          | 0xFFFE       | A boot ROM faz `LD SP, 0xFFFE` logo no início                    |
| PC          | 0x0100       | Ponto de entrada do cartucho                                     |

Quase todo cartucho tem checksum de cabeçalho diferente de zero (o byte em `0x014D`), por isso o F aparece como `0xB0` em quase toda tabela. No Kirby, esse byte é `0x98`, então o F começa em `0xB0`.

O A muda de modelo para modelo (no Game Boy Pocket ele fica `0xFF`), e por isso alguns jogos leem o A logo no início para descobrir em qual console estão.

## 14. O que muda em relação ao caso geral

| Aspecto            | Em geral              | No SM83                                  |
| ------------------ | --------------------- | ---------------------------------------- |
| Quantidade         | varia muito (seção 5) | 8 de 8 bits, 2 de 16 bits                |
| Contas de 8 bits   | depende do projeto    | resultado sempre no A                    |
| Pares              | algumas CPUs têm      | AF, BC, DE, HL; o primeiro nome é o alto |
| Ponteiro preferido | depende               | HL, com `(HL)`, `(HL+)` e `(HL-)`        |
| Flags              | 8 bits, ou mais       | 4 flags; os 4 bits baixos não existem    |
| Valor inicial      | às vezes indefinido   | o deixado pela boot ROM (seção 13)       |

## 15. Como ficou no projeto

O módulo é o `registers.h` / `registers.c`.

**Os registradores ficam numa struct, cada um com seu campo de 8 bits:**

```c
typedef struct {
    uint16_t PC;
    uint16_t SP;
    uint8_t A;
    uint8_t B;
    uint8_t C;
    uint8_t D;
    uint8_t E;
    uint8_t F;
    uint8_t H;
    uint8_t L;
} Registers;
```

`sizeof(Registers)` dá 12: 2 + 2 + 8 × 1, sem espaço sobrando entre os campos.

**Os pares são funções, não campos.** O par é montado na hora a partir dos dois bytes, e desmontado na hora de gravar:

```c
uint16_t get_bc_register(const Registers* reg) {
    return (((uint16_t)reg->B) << 8) | reg->C;   // alto << 8, OU baixo
}

void set_bc_register(Registers* reg, const uint8_t value_b, const uint8_t value_c) {
    reg->B = value_b;
    reg->C = value_c;
}
```

Os quatro `set_*` recebem primeiro o byte alto e depois o baixo, todos na mesma ordem. Isso permite usar qualquer um deles no `stack_pop` através do tipo `PairSetter`.

**O estado depois do boot** está na função `power_up_sequence`, no `main.c`, usando um compound literal para preencher a struct inteira de uma vez:

```c
void power_up_sequence(Registers* reg) {
	*reg = (Registers){
		.SP = 0xFFFE, .PC = 0x0100,
		.A = 0x01, .F = 0xB0,
		.B = 0x00, .C = 0x13,
		.D = 0x00, .E = 0xD8,
		.H = 0x01, .L = 0x4D
	};
}
```

Ela finge que a boot ROM já rodou. Isso não pertence a nenhuma peça física, e está anotado como dívida 11 no `DIVIDAS_TECNICAS.md`.

### 15.1 Por que campos separados e não uma `union`

Muitos emuladores declaram os pares com uma `union`, para que `BC` e `B`/`C` ocupem a mesma memória. Funciona, mas a posição do byte alto dentro da `union` depende da máquina onde o emulador roda (little-endian ou big-endian). Com campos separados e `<<`/`|`, o resultado é o mesmo em qualquer máquina. É o assunto da seção 5 do `02_ENDIANNESS.md`.

### 15.2 O que ainda falta

- **A máscara do F.** `set_af_register` grava o F inteiro, então `set_af_register(&reg, 0x12, 0xFF)` deixa F = `0xFF`, o que o hardware nunca faz. O lugar mais fiel ao hardware para a máscara é dentro do próprio `set_af_register`: `reg->F = value_f & 0xF0;`. Assim o `POP AF` funciona passando `set_af_register` para o `stack_pop`, sem caso especial.
- **Os `#define` das flags terminam com `;`** (dívida 1). `if (reg.F & FLAG_Z)` não compila enquanto isso não for corrigido.
- **Só o par AF tem teste.** BC, DE e HL ainda não têm cenário próprio no `test_registers.c`.

## 16. Resumo da Parte 2

```
   BOOT ──> A=01 F=B0 B=00 C=13 D=00 E=D8 H=01 L=4D SP=FFFE PC=0100
              │
              ▼
   instruções de 8 bits escolhem B C D E H L (HL) A por 3 bits do opcode
              │
              ├── contas de 8 bits ──> resultado no A, flags no F (só bits 7 a 4)
              │
              └── instruções de 16 bits ──> pares AF BC DE HL (alto = primeiro nome)
                                             HL como ponteiro: (HL), (HL+), (HL-)
```

---

# Cenários Gherkin (Game Boy)

Os cenários seguem o mesmo padrão de nomes do `06_STACK_POINTER.md`: `[Ação ou condição] e deve [resultado esperado]`, uma regra por cenário, um Dado com valores concretos, e os dois bytes de um valor de 16 bits sempre diferentes entre si, para pegar a inversão de alto e baixo.

```gherkin
# language: pt

Funcionalidade: Ler e gravar os registradores do Game Boy

  Regra: um par é formado por dois registradores de 8 bits. O primeiro
  nome do par é o byte alto e o segundo é o byte baixo.

  Regra: os 4 bits baixos do registrador de flags não existem e sempre
  valem zero.

  Cenário: Ler um par e deve juntar os dois registradores com o primeiro como byte alto
    Dado que B vale 0x12
    E que C vale 0x34
    Quando eu leio o par BC
    Então recebo 0x1234

  Cenário: Gravar um par e deve separar o valor entre os dois registradores
    Dado que D e E valem 0x00
    Quando eu gravo 0x56 como byte alto e 0x78 como byte baixo no par DE
    Então D vale 0x56
    E E vale 0x78

  Cenário: Gravar um par e deve manter os outros registradores intactos
    Dado que B vale 0x11, C vale 0x22, D vale 0x33 e E vale 0x44
    Quando eu gravo 0xAA como byte alto e 0xBB como byte baixo no par HL
    Então H vale 0xAA e L vale 0xBB
    E B, C, D e E continuam com 0x11, 0x22, 0x33 e 0x44

  Cenário: Mudar um registrador de 8 bits e deve mudar a leitura do par
    Dado que H vale 0x12 e L vale 0x34
    Quando eu gravo 0x99 no registrador L
    Então o par HL vale 0x1299

  Cenário: Gravar o acumulador e as flags com os bits baixos ligados e deve descartá-los
    Dado que AF vale 0x0000
    Quando eu gravo 0x12 como byte alto e 0xFF como byte baixo no par AF
    Então A vale 0x12
    E F vale 0xF0

  Cenário: Ligar uma flag e deve manter as outras como estavam
    Dado que F vale 0x80
    Quando eu ligo a flag de meio-transporte
    Então F vale 0xA0

  Cenário: Desligar uma flag e deve manter as outras como estavam
    Dado que F vale 0xF0
    Quando eu desligo a flag de meio-transporte
    Então F vale 0xD0

Funcionalidade: Estado dos registradores depois do boot

  Regra: sem a boot ROM, o emulador coloca os registradores no estado
  em que ela deixaria um DMG.

  Cenário: Ligar o console e deve começar a execução no ponto de entrada do cartucho
    Dado que todos os registradores valem 0x00
    Quando eu executo a sequência de power-up
    Então o PC vale 0x0100
    E o SP vale 0xFFFE

  Cenário: Ligar o console e deve deixar os registradores de uso geral como a boot ROM deixa
    Dado que todos os registradores valem 0x00
    Quando eu executo a sequência de power-up
    Então A vale 0x01, B vale 0x00, C vale 0x13, D vale 0x00
    E E vale 0xD8, H vale 0x01 e L vale 0x4D

  Cenário: Ligar o console com um cartucho de checksum de cabeçalho diferente de zero e deve ligar as flags Z, H e C
    Dado que o byte de checksum do cabeçalho vale 0x98, como no Kirby
    Quando eu executo a sequência de power-up
    Então F vale 0xB0

  Cenário: Ligar o console com um cartucho de checksum de cabeçalho zero e deve ligar só a flag Z
    Dado que o byte de checksum do cabeçalho vale 0x00
    Quando eu executo a sequência de power-up
    Então F vale 0x80
```

Os dois últimos cenários pedem que a `power_up_sequence` receba a memória (ou o byte do checksum). Hoje ela grava `0xB0` fixo, que está certo para quase todo cartucho, inclusive o Kirby.

Cenários para depois, quando existir o decodificador de instruções: escolher o registrador pelos 3 bits do opcode (seção 12), `LD A, (HL)`, e `LD A, (HL+)` andando o HL depois da leitura.

## Referências

- [Pan Docs: CPU Registers and Flags](https://gbdev.io/pandocs/CPU_Registers_and_Flags.html)
- [Pan Docs: Power Up Sequence](https://gbdev.io/pandocs/Power_Up_Sequence.html)
- [Pan Docs: CPU Instruction Set](https://gbdev.io/pandocs/CPU_Instruction_Set.html)
