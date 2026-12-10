# Big-endian e little-endian

Este documento está dividido em duas partes, no mesmo formato do `06_STACK_POINTER.md`:

- **Parte 1: o conceito geral.** O que é endianness, por que existem duas convenções e como escrever código que não depende delas. Nesta parte não aparece nenhum endereço nem registrador do Game Boy.
- **Parte 2: no Game Boy clássico.** Onde o SM83 usa little-endian, a exceção curiosa do cabeçalho do cartucho e o que isso muda no emulador.

As operações de bits (`&`, `|`, `<<`, `>>`...) usadas nos exemplos estão explicadas no `01_BITS_E_BYTES.md`.

---

# PARTE 1: Endianness em geral

## 1. O problema: um valor maior que a caixinha

A memória guarda **um byte por endereço**. Um valor de 16 bits, como `0x12B0`, tem dois bytes (`12` e `B0`) e precisa de dois endereços. Alguém tem que decidir qual byte vai no endereço menor. Essa decisão se chama **endianness**, ou ordem dos bytes.

Não existe resposta certa: as duas ordens funcionam, desde que quem grava e quem lê usem a mesma. O problema só aparece quando dois lados combinam ordens diferentes.

## 2. As duas convenções

- **Little-endian:** o byte **menos significativo** (o "pequeno") vai no endereço menor.
- **Big-endian:** o byte **mais significativo** (o "grande") vai no endereço menor.

```
Valor 0x12B0 guardado a partir do endereço 0x0100

                endereço menor → endereço maior
                0x0100   0x0101
little-endian:    B0       12      ← começa pela ponta pequena
big-endian:       12       B0      ← começa pela ponta grande
```

**Para não confundir:** o nome diz por qual ponta o valor começa. *Little-endian* começa pela ponta pequena, *big-endian* pela grande. "End" quer dizer ponta, não fim: o nome vem das *Viagens de Gulliver*, em que dois povos brigam sobre por qual ponta se quebra um ovo cozido.

Outra forma de lembrar: **big-endian é como escrevemos números no papel**, com o algarismo mais importante primeiro. Little-endian é o contrário.

Com 32 bits, a ideia é a mesma, só com mais bytes:

```
Valor 0x11223344 a partir do endereço 0x0200

                0x0200  0x0201  0x0202  0x0203
little-endian:    44      33      22      11
big-endian:       11      22      33      44
```

## 3. Por que existem duas convenções

Cada ordem facilita uma coisa diferente, e cada fabricante escolheu a que ajudava mais no seu projeto.

**O que o little-endian facilita:**

1. **Contas que começam pelo byte pequeno.** Somar dois números de 16 bits numa CPU de 8 bits é como somar no papel: começa pela direita, levando o "vai um" para a próxima coluna. Em little-endian, o byte pequeno é o primeiro na memória, então a CPU lê os bytes na ordem em que precisa deles para a conta.
2. **Ler o mesmo valor com tamanhos diferentes.** O endereço inicial guarda sempre a parte pequena. Ler 1 byte, 2 ou 4 a partir do mesmo endereço dá sempre o mesmo valor "cortado", sem mudar de endereço. No exemplo de `0x11223344`, ler só 1 byte em `0x0200` dá `0x44`, que é exatamente o valor convertido para 8 bits.

**O que o big-endian facilita:**

1. **Ler a memória a olho.** Um dump de memória em big-endian mostra os números como escrevemos: `12 B0` é `0x12B0`. Em little-endian, você vê `B0 12` e precisa inverter na cabeça.
2. **Comparar byte a byte.** Comparando dois valores em big-endian byte por byte, do endereço menor para o maior, a ordem bate com a ordem numérica, como comparar palavras no dicionário letra por letra. Em little-endian, isso não funciona.
3. **Padrão das redes.** Os protocolos da internet (TCP/IP) mandam os números em big-endian, a chamada *network byte order*. Um computador little-endian precisa converter antes de enviar.

**Quem usa cada uma:**

| Convenção | Exemplos                                           |
|-----------|----------------------------------------------------|
| Little    | Intel 8080, Z80, 6502, x86 (todo PC atual)         |
| Big       | Motorola 68000, IBM System/360, protocolos de rede |
| As duas   | ARM e outras configuráveis (quase sempre little)   |

## 4. Onde a ordem importa e onde não importa

Endianness só existe quando um valor **maior que um byte passa pela memória, por um arquivo ou pela rede**, byte por byte.

| Situação                               | A ordem importa? | Por quê                         |
|----------------------------------------|------------------|---------------------------------|
| Valor numa variável `uint16_t`         | não              | não há "primeiro byte"          |
| Contas com `+`, `>>`, `&`...           | não              | operam sobre o valor            |
| Gravar na memória byte a byte          | sim              | alguém escolhe a ordem          |
| Ler arquivo ou pacote de outra máquina | sim              | os dois lados precisam combinar |

Por isso o `0x12B0 >> 8` dá `0x12` em qualquer computador: o deslocamento trabalha com o valor, e não com a ordem em que os bytes estão na memória.

## 5. Escrever código que não depende da máquina

Há dois jeitos de colocar um valor de 16 bits na memória. Só um deles funciona igual em todo computador.

**Jeito frágil: copiar a variável inteira.** O resultado depende da ordem do computador onde o programa roda:

```c
uint16_t v = 0x12B0;
memcpy(&memoria[0x0100], &v, 2);   // num PC (little): B0 12
                                    // numa máquina big-endian: 12 B0
```

**Jeito robusto: separar os bytes com operações de bits.** Você escolhe a ordem no código, e ela sai igual em qualquer máquina:

```c
// grava em little-endian, sempre
memoria[0x0100] = (uint8_t)(v & 0xFF);   // byte pequeno no endereço menor
memoria[0x0101] = (uint8_t)(v >> 8);     // byte grande no endereço maior

// lê em little-endian, sempre
uint16_t lido = (uint16_t)((memoria[0x0101] << 8) | memoria[0x0100]);
```

Para descobrir a ordem do computador em que o programa está rodando, basta olhar o primeiro byte de uma variável:

```c
uint16_t x = 0x0102;
uint8_t* p = (uint8_t*)&x;
if (p[0] == 0x02) { /* little-endian */ } else { /* big-endian */ }
```

Num PC atual, sempre dá little-endian. Mesmo assim, o jeito robusto é o recomendado: o código mostra a ordem que você quer, sem depender da máquina.

## 6. Resumo da Parte 1

```
little-endian:  byte pequeno no endereço menor (B0 12 para 0x12B0)
big-endian:     byte grande no endereço menor  (12 B0 para 0x12B0)
regra:          olhe onde cada byte terminou, não a ordem em que foi gravado
só importa:     quando o valor passa pela memória, arquivo ou rede, byte a byte
no código:      separe e junte com >>, << e &, nunca dependa da ordem da máquina
```

---

# PARTE 2: no Game Boy clássico (SM83)

## 7. O SM83 é little-endian

O SM83 vem da família do Intel 8080 e do Z80, que são little-endian. Num processador de 8 bits, isso combina com o jeito como a CPU lê as instruções: ao buscar um endereço de 16 bits embutido numa instrução, ela lê byte por byte, do endereço menor para o maior. Recebendo primeiro o byte pequeno, ela já pode começar a usá-lo enquanto busca o próximo. Esse é o motivo mais citado para a escolha; a Nintendo não documenta a razão.

## 8. Onde o little-endian aparece

**1. Endereços dentro das instruções.** A ROM do seu Kirby começa, no endereço `0x0100`, com estes bytes:

```
0x0100  00            NOP
0x0101  C3 50 01      JP 0x0150
             │  └─ byte grande do destino
             └──── byte pequeno do destino
```

O `JP` salta para `0x0150`, mas na ROM o `50` vem antes do `01`. Para montar o destino: `(0x01 << 8) | 0x50 = 0x0150`. O mesmo vale para `CALL nn`, `LD rr, nn` e qualquer instrução com um valor de 16 bits embutido.

**2. A pilha.** O PUSH grava o byte grande primeiro, mas como o SP desce, ele termina no endereço maior:

```
PUSH AF com A = 0xAF, F = 0xD0, SP = 0xFFFE

tempo:      1º grava A (grande)   →   2º grava F (pequeno)
endereço:   0xFFFD                     0xFFFC

0xFFFD   AF  (A, byte grande)
0xFFFC   D0  (F, byte pequeno)   <- SP
```

Lendo de baixo para cima (`0xFFFC`, `0xFFFD`), aparece `D0 AF`: little-endian. A ordem no tempo engana; o que vale é onde cada byte terminou.

**3. `LD (nn), SP`.** Grava o SP em dois endereços seguidos: o byte pequeno em `nn` e o grande em `nn + 1`.

## 9. A exceção: o checksum do cartucho é big-endian

O cabeçalho do cartucho guarda, em `0x014E` e `0x014F`, um checksum de 16 bits: a soma de todos os bytes da ROM, menos esses dois. Segundo o Pan Docs, esse valor é guardado em **big-endian**, ou seja, com o byte grande em `0x014E`. A própria Nintendo não confere esse checksum; ele só vale como curiosidade, e como prova de que o mesmo cartucho pode misturar as duas ordens.

Conferi na ROM do Kirby:

```
0x014E  AD
0x014F  F9

soma calculada da ROM:      0xADF9
lendo em big-endian:        0xADF9   ← bate
lendo em little-endian:     0xF9AD   ← não bate
```

Isso mostra que a ordem é uma combinação entre quem grava e quem lê, e não uma lei do hardware. A CPU é little-endian, mas quem gerou esse checksum escolheu big-endian, e quem for conferir precisa saber disso.

## 10. O que isso muda no emulador

- **Sempre monte e separe com operações de bits**, como na seção 5. O emulador roda num PC, que também é little-endian, então copiar um `uint16_t` inteiro para o array da memória até funcionaria. Mas funcionaria por coincidência, e esconderia a ordem que o Game Boy usa.
- **A ordem do PUSH e a do little-endian são coisas diferentes.** O PUSH grava o byte grande primeiro (ordem no tempo); o little-endian diz onde cada byte termina (ordem nos endereços). O teste confere só onde cada byte terminou.
- **O checksum global é a exceção.** Se um dia o emulador conferir esse checksum, ele precisa ler em big-endian.

## 11. Resumo da Parte 2

```
SM83:          little-endian (família 8080/Z80)
instruções:    JP 0x0150 fica C3 50 01 na ROM
pilha:         grava o grande primeiro, mas ele cai no endereço maior
LD (nn),SP:    pequeno em nn, grande em nn+1
exceção:       checksum global do cartucho (0x014E–0x014F) é big-endian
emulador:      montar com (grande << 8) | pequeno, separar com >> 8 e & 0xFF
```

---

# Cenários Gherkin

Mesmo padrão de nomes do `06_STACK_POINTER.md`: "[ação ou condição] e deve [resultado esperado]", uma regra por cenário, Dado com valores concretos e os dois bytes de cada valor diferentes.

## Comportamento geral

```gherkin
# language: pt

Funcionalidade: Guardar e ler valores de 16 bits na memória

  Regra: a memória guarda um byte por endereço; um valor de 16 bits
  ocupa dois endereços seguidos, e a convenção decide qual byte vai
  no endereço menor.

  Cenário: Guardar um valor em little-endian e deve deixar o byte menos significativo no endereço menor
    Dado o valor 0x12B0
    E que os endereços 0x0100 e 0x0101 contêm 0x00
    Quando eu guardo o valor em little-endian a partir do endereço 0x0100
    Então o endereço 0x0100 contém 0xB0
    E o endereço 0x0101 contém 0x12

  Cenário: Guardar um valor em big-endian e deve deixar o byte mais significativo no endereço menor
    Dado o valor 0x12B0
    E que os endereços 0x0100 e 0x0101 contêm 0x00
    Quando eu guardo o valor em big-endian a partir do endereço 0x0100
    Então o endereço 0x0100 contém 0x12
    E o endereço 0x0101 contém 0xB0

  Cenário: Guardar e ler com a mesma convenção e deve devolver o valor original
    Dado o valor 0x12B0
    Quando eu guardo o valor em little-endian a partir do endereço 0x0100
    E leio em little-endian a partir do endereço 0x0100
    Então o valor lido é 0x12B0

  Cenário: Ler com a convenção errada e deve devolver o valor com os bytes trocados
    Dado que o endereço 0x0100 contém 0x12
    E que o endereço 0x0101 contém 0xB0
    Quando eu leio em little-endian a partir do endereço 0x0100
    Então o valor lido é 0xB012, e não 0x12B0

Funcionalidade: Vantagens de cada convenção

  Cenário: Ler um byte no início de um valor em little-endian e deve devolver a parte menos significativa
    Dado o valor de 32 bits 0x11223344 guardado em little-endian a partir do endereço 0x0200
    Quando eu leio um único byte no endereço 0x0200
    Então o byte lido é 0x44
    E ele é igual ao valor convertido para 8 bits

  Cenário: Comparar dois valores byte a byte em big-endian e deve dar a mesma ordem da comparação numérica
    Dado o valor 0x0102 guardado em big-endian como 01 02
    E o valor 0x0201 guardado em big-endian como 02 01
    Quando eu comparo os bytes do endereço menor para o maior
    Então o primeiro valor é o menor, como na comparação numérica

  Cenário: Comparar dois valores byte a byte em little-endian e deve dar a ordem errada
    Dado o valor 0x0102 guardado em little-endian como 02 01
    E o valor 0x0201 guardado em little-endian como 01 02
    Quando eu comparo os bytes do endereço menor para o maior
    Então o primeiro valor parece o maior, ao contrário da comparação numérica

Funcionalidade: Código que não depende do computador

  Cenário: Montar um valor com operações de bits e deve dar o mesmo resultado em qualquer computador
    Dado que o endereço 0x0100 contém 0xB0
    E que o endereço 0x0101 contém 0x12
    Quando eu monto o valor com (endereço 0x0101 << 8) | endereço 0x0100
    Então o valor é 0x12B0 numa máquina little-endian
    E o valor é 0x12B0 numa máquina big-endian
```

## No Game Boy

```gherkin
# language: pt

Funcionalidade: Valores de 16 bits no Game Boy

  Regra: o SM83 é little-endian; a exceção conhecida é o checksum
  global do cabeçalho do cartucho, guardado em big-endian.

  Cenário: Ler o destino de um salto e deve montar o endereço com o primeiro byte como parte menos significativa
    Dado que a ROM contém C3 50 01 a partir do endereço 0x0101
    Quando a CPU lê o destino do salto
    Então o destino é 0x0150

  Cenário: Empilhar um par e deve deixar o byte menos significativo no endereço menor
    Dado que o SP está em 0xFFFE
    E que o par a empilhar vale 0xAFD0
    E que as caixinhas 0xFFFD e 0xFFFC contêm 0x00
    Quando eu empilho o par
    Então a caixinha 0xFFFC contém 0xD0
    E a caixinha 0xFFFD contém 0xAF

  Cenário: Gravar o ponteiro da pilha na memória e deve gravar o byte menos significativo primeiro
    Dado que o SP vale 0xFFF8
    E que as caixinhas 0xC000 e 0xC001 contêm 0x00
    Quando a CPU grava o SP a partir do endereço 0xC000
    Então a caixinha 0xC000 contém 0xF8
    E a caixinha 0xC001 contém 0xFF

  Cenário: Ler o checksum global do cartucho e deve usar big-endian
    Dado que o cabeçalho contém 0xAD no endereço 0x014E
    E que o cabeçalho contém 0xF9 no endereço 0x014F
    Quando eu leio o checksum global
    Então o checksum é 0xADF9
```

O cenário de empilhar também está no `06_STACK_POINTER.md`. Lá ele testa a pilha; aqui ele documenta a ordem dos bytes. Se o projeto tiver um executor de `.feature` um dia, vale manter só um dos dois.

## Referências

- [Pan Docs: The Cartridge Header](https://gbdev.io/pandocs/The_Cartridge_Header.html), para o checksum global em big-endian.
- `01_BITS_E_BYTES.md`, para as operações de bits usadas para separar e juntar os bytes.
