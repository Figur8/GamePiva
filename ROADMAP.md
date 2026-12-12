# Roadmap do gbemulator

Atualizado em 06/12/2026.

## Princípio: um módulo por peça física

O emulador é montado como o MAME: cada peça física do Game Boy vira um módulo com fronteira própria, e as peças só se falam pelos mesmos caminhos que existem no hardware. O núcleo da CPU pede, o decodificador escolhe o destino pelo endereço, e o componente responde.

- **Nada que não exista fisicamente vira módulo.** Não há um componente "memória": há chips de RAM (WRAM, VRAM, HRAM), a ROM do cartucho e registradores espalhados pelos circuitos.
- **O caminho entre as peças é o barramento.** A CPU só conhece duas operações, ler e escrever um byte num endereço. Quem decide o destino é o decodificador, como as linhas do `gameboy_map` no MAME.
- **Cada peça guarda o próprio estado.** O registrador IE mora no núcleo, a OAM no vídeo, o banco atual no MBC do cartucho.
- **O tempo vem do cristal.** Todas as peças andam no mesmo relógio de 4,194304 MHz; nenhuma roda "quando quer".
- **Primeiro o que o hardware faz, depois a otimização.** Um `if` por faixa vem antes de uma tabela de despacho.

## Glossário em palavras simples

Os termos aparecem em ordem de uso no roadmap. A coluna da direita compara cada um com algo do dia a dia.

| Termo                     | O que é                                                                                   | Comparação                                             |
| ------------------------- | ----------------------------------------------------------------------------------------- | ------------------------------------------------------ |
| Núcleo SM83               | A parte do chip que executa o programa do jogo, uma instrução por vez                     | O cozinheiro que segue a receita linha por linha       |
| Instrução                 | Um comando pequeno: somar, copiar um byte, pular para outra parte                         | Uma linha da receita                                   |
| Opcode                    | O número que identifica cada instrução dentro da ROM                                      | O número da linha num cardápio                         |
| Registrador               | Uma gaveta pequena dentro do núcleo que guarda um número                                  | O bloco de notas ao lado do fogão                      |
| Flag                      | Um bit que lembra o resultado da última conta (deu zero? passou do limite?)               | Uma luz no painel do carro                             |
| Pilha e SP                | Área da memória para guardar coisas temporárias; o SP marca onde ela está                 | Uma pilha de pratos e o dedo apontando o de cima       |
| Disassembler              | Programa que traduz os números da ROM de volta em nomes de instruções                     | Transformar código de barras em nome do produto        |
| Trace                     | Registro de cada instrução executada e do estado depois dela                              | A caixa-preta de um avião                              |
| Endereço                  | O número de uma posição, de 0000 a FFFF                                                   | O número de uma casa na rua                            |
| Barramento                | Os fios que levam o endereço e o byte entre as peças                                      | A rua por onde passa o carteiro                        |
| Decodificador             | O circuito que olha o endereço e escolhe qual peça vai responder                          | O carteiro que lê o endereço e escolhe a casa          |
| ROM                       | Memória só de leitura onde fica o jogo                                                    | Um livro impresso                                      |
| RAM                       | Memória que pode ser lida e escrita, e apaga ao desligar                                  | Um quadro branco                                       |
| WRAM                      | A RAM principal do jogo, 8 KiB, num chip da placa                                         | O quadro branco grande da sala                         |
| HRAM                      | RAM pequena e rápida, 127 bytes, dentro do chip principal                                 | Um post-it colado no monitor                           |
| Eco                       | Faixa de endereços que leva à mesma WRAM por outro caminho                                | Duas portas para o mesmo quarto                        |
| Boot ROM                  | Programa de 256 bytes que roda ao ligar e depois some                                     | A tela de abertura antes do jogo                       |
| Hexdump                   | Lista dos bytes de uma faixa, escritos em hexadecimal                                     | Uma foto da prateleira mostrando cada caixa            |
| Interrupção               | Um aviso do hardware que faz o núcleo parar o que faz e atender                           | A campainha tocando no meio do jantar                  |
| IE e IF                   | IE diz quais avisos estão permitidos; IF diz quais estão pedindo                          | Lista de quem pode tocar a campainha, e quem tocou     |
| Vetor                     | O endereço fixo para onde o núcleo pula ao atender um aviso                               | O ramal para onde cada ligação é transferida           |
| Timer, DIV e TIMA         | Contadores que andam sozinhos; o TIMA avisa quando chega ao fim                           | Um cronômetro de cozinha                               |
| Ciclo (T-cycle e M-cycle) | A menor batida do relógio (T) e um grupo de 4 batidas (M), o tempo de um acesso à memória | Os segundos e os passos de uma marcha                  |
| Cristal                   | A peça que gera o relógio de 4,194304 MHz para todo o console                             | O metrônomo da banda                                   |
| Cartucho                  | A fita do jogo: ROM, às vezes RAM com bateria, e o MBC                                    | O disco do jogo                                        |
| Banco                     | Um pedaço de 16 KiB da ROM; só dois aparecem por vez                                      | As páginas abertas de um livro grande                  |
| MBC1                      | Chip do cartucho que troca qual banco está visível                                        | Quem vira a página do livro                            |
| Cabeçalho                 | Os bytes no começo da ROM que dizem nome, tipo e tamanho do jogo                          | A ficha técnica na contracapa                          |
| PPU                       | O circuito de vídeo que desenha a tela linha por linha                                    | O pintor que pinta uma faixa da parede por vez         |
| VRAM                      | RAM do vídeo, onde ficam os desenhos e o mapa do fundo                                    | A caixa de tintas e moldes do pintor                   |
| Tile                      | Um quadradinho de 8×8 pixels; a tela é montada com eles                                   | Um azulejo                                             |
| Sprite e OAM              | Sprite é uma figura que se move (o Kirby); a OAM guarda posição e forma dos 40 sprites    | Os bonecos de um teatro e a lista de onde cada um está |
| DMA                       | Cópia automática de 160 bytes para a OAM, sem o núcleo copiar um por um                   | Uma esteira em vez de carregar caixa por caixa         |
| VBlank                    | O intervalo entre um quadro e outro, quando o vídeo não desenha                           | O intervalo entre dois atos da peça                    |
| LCD                       | A tela de 160×144 pixels com 4 tons                                                       | O palco                                                |
| Joypad                    | Os 8 botões do console                                                                    | O controle                                             |
| Serial                    | A porta do cabo link, que envia um byte bit a bit                                         | Um telefone de lata entre dois consoles                |
| APU                       | O circuito de som, com 4 canais                                                           | Uma banda de quatro músicos                            |
| ROM de teste              | Um programa feito para verificar se o emulador acerta um comportamento                    | Uma prova com gabarito                                 |
| SDL2                      | Biblioteca em C para abrir janela, desenhar e tocar som no PC                             | O palco e as caixas de som emprestados                 |
| Cenário BDD               | Um comportamento escrito em português (Dado, Quando, Então) que vira teste                | Um exemplo de uso combinado antes de construir         |

## Inventário físico do DMG

O Game Boy clássico tem 17 peças a emular: 12 dentro do chip DMG-CPU, 3 na placa e 2 no cartucho do Kirby's Dream Land. Cada linha é um módulo do emulador.

| Peça                        | Onde fica | O que faz                                                       | Endereços             | Módulo proposto                  | Equivalente no MAME        |
| --------------------------- | --------- | --------------------------------------------------------------- | --------------------- | -------------------------------- | -------------------------- |
| Núcleo SM83                 | DMG-CPU   | Executa instruções, guarda registradores, IME e IE              | FFFF (IE)             | `sm83.c`                         | `lr35902_cpu_device`       |
| Decodificador de endereços  | DMG-CPU   | Liga o pino de seleção do destino de cada acesso                | todos                 | `bus.c`                          | `gameboy_map` em `gb.cpp`  |
| Boot ROM                    | DMG-CPU   | 256 bytes que rodam ao ligar e somem após FF50                  | 0000–00FF             | `boot.c`                         | view `boot` + `boot_r`     |
| HRAM                        | DMG-CPU   | 127 bytes de RAM rápida                                         | FF80–FFFE             | dentro de `dmg.c`                | `.ram()`                   |
| Controlador de interrupções | DMG-CPU   | Registrador IF; junto com o IE escolhe a interrupção            | FF0F                  | `interrupts.c`                   | `set_if` / `get_if` na CPU |
| Timer e divisor             | DMG-CPU   | DIV, TIMA, TMA, TAC; pede a interrupção do timer                | FF04–FF07             | `timer.c`                        | `gb_io_w` casos 0x04–0x07  |
| Interface do joypad         | DMG-CPU   | Lê a matriz de 8 botões pelo registrador P1                     | FF00                  | `joypad.c`                       | `gb_io_w` caso 0x00        |
| Porta serial                | DMG-CPU   | Envia e recebe um byte bit a bit (cabo link)                    | FF01–FF02             | `serial.c`                       | `gb_io_w` casos 0x01–0x02  |
| PPU (vídeo)                 | DMG-CPU   | Desenha 160×144 pixels em 4 tons, linha a linha                 | FF40–FF4B             | `ppu.c`                          | `dmg_ppu_device`           |
| OAM                         | DMG-CPU   | Atributos de 40 sprites                                         | FE00–FE9F             | dentro de `ppu.c`                | `oam_r` / `oam_w`          |
| DMA da OAM                  | DMG-CPU   | Copia 160 bytes para a OAM quando se escreve em FF46            | FF46                  | dentro de `ppu.c`                | `m_oam_dma_processing`     |
| APU (som)                   | DMG-CPU   | 2 canais de onda quadrada, 1 de onda, 1 de ruído                | FF10–FF3F             | `apu.c`                          | `gameboy_sound_device`     |
| WRAM                        | Placa     | SRAM de 8 KiB; também responde no eco                           | C000–DFFF, E000–FDFF  | `wram` em `dmg.c`                | `.ram()` + `mirror`        |
| VRAM                        | Placa     | SRAM de 8 KiB no barramento de vídeo, acessada via PPU          | 8000–9FFF             | dentro de `ppu.c`                | `vram_r` / `vram_w`        |
| Cristal e LCD               | Placa     | Relógio de 4,194304 MHz; tela que recebe os pixels              | —                     | `main.c` (laço) + saída de vídeo | `screen_device`            |
| ROM do cartucho             | Cartucho  | 256 KiB em 16 bancos de 16 KiB                                  | 0000–7FFF             | `cart.c`                         | `cartslot`                 |
| MBC1                        | Cartucho  | Troca o banco visível em 4000–7FFF por escritas na faixa da ROM | escritas em 0000–7FFF | `mbc1.c`                         | `mbc1_device`              |

O cabeçalho da ROM do Kirby confirma o cartucho: tipo `0x01` (MBC1), tamanho `0x03` (256 KiB) e RAM `0x00` (nenhuma). Então RAM externa, bateria e relógio do cartucho ficam fora do primeiro jogo.

## Estado atual

Duas peças têm começo de código: os registradores do núcleo SM83 e um decodificador provisório que manda tudo para um array único de 64 KB.

| Arquivo                       | O que tem                                                           | Peça física                | Pendência                                                        |
| ----------------------------- | ------------------------------------------------------------------- | -------------------------- | ---------------------------------------------------------------- |
| `registers.h` / `registers.c` | Struct `Registers`, pares AF/BC/DE/HL, máscaras de flags            | Núcleo SM83                | Ordem dos parâmetros de `set_hl_register` (dívida 3)             |
| `memory.h` / `memory.c`       | Struct `Memory` com array de 64 KB, `mem_read` e `mem_write`        | Decodificador (provisório) | Renomear para o que é: `bus` ou decodificador                    |
| `test_registers.c`            | Testes dos pares de registradores                                   | Núcleo SM83                | Retornar 1 quando falha (dívida 4)                               |
| `test_memory.c`               | Cerca de 12 cenários: limites, volta, sobrescrita, leitura repetida | Decodificador              | Um cenário por função e contador de falhas                       |
| `main.c`                      | Laço de ciclos e cópias das funções de registradores                | Cristal (laço)             | Usar `registers.h` em vez de copiar (dívida 2)                   |
| `cpu.c`                       | Vazio                                                               | Núcleo SM83                | Vira `sm83.c`                                                    |
| `Makefile`                    | Compila todo `test_*.c` com o módulo de mesmo nome                  | —                          | Ligar cada teste a vários módulos quando o push e o pop chegarem |
| `livro/06_STACK_POINTER.md`   | Artigo: pilha em geral e no SM83, com cenários Gherkin              | Núcleo SM83                | Virar testes de `push16` / `pop16`                               |
| `DIVIDAS_TECNICAS.md`         | Lista de dívidas técnicas                                           | —                          | —                                                                |

## Fases por peça física

São sete fases até o Kirby rodar com som; cada uma termina num portão verificável por uma ROM de teste ou por um cenário BDD. A ordem segue a dependência física: o núcleo antes de tudo, o vídeo só depois de interrupções e cartucho.

```
Fase 1  Núcleo SM83 (agora)          ── portão: cpu_instrs, exceto 02
   │    meta: disassembler e trace da ROM do Kirby
   ▼
Fase 2  Decodificador real e memórias ── portão: cenários BDD do decodificador
   │    meta: hexdump que mostra qual peça respondeu
   ▼
Fase 3  Interrupções e timer          ── portão: 02-interrupts e instr_timing
   │    meta: trace de interrupções e contador de ciclos
   ▼
Fase 4  Cartucho com MBC1             ── portão: Mooneye MBC1, Kirby no laço
   │    meta: inspetor de cartucho e dos 16 bancos
   ▼
Fase 5  PPU, VRAM, OAM e DMA          ── portão: dmg-acid2, tela de título
   │    meta: primeira imagem e visualizador de tiles e sprites
   ▼
Fase 6  Joypad e serial completa      ── portão: Kirby jogável
   │    meta: jogar o Kirby e gravar replays
   ▼
Fase 7  APU                           ── portão: dmg_sound, música do Kirby
        meta: som e visualizador dos quatro canais
```

Cada portão é o teste que precisa passar para seguir para a próxima fase.

### Fase 1 — Núcleo SM83

Peças: núcleo SM83, decodificador provisório (array de 64 KB), porta serial mínima.

**Meta:** um disassembler que lista as instruções da ROM do Kirby com endereço e bytes, e um trace que mostra registradores e flags a cada instrução executada. A mesma tabela de opcodes que executa também dá nome a cada instrução.

- Registradores e flags (já iniciado), com os valores pós-boot do DMG: A=01, F=B0, B=00, C=13, D=00, E=D8, H=01, L=4D, SP=FFFE, PC=0100 ([Pan Docs](https://gbdev.io/pandocs/Power_Up_Sequence.html)).
- `push16` e `pop16`, a partir dos cenários do `livro/06_STACK_POINTER.md`.
- Busca de instrução: cada byte lido avança o PC.
- As 245 instruções principais e as 256 com prefixo CB, cada uma com sua contagem de ciclos.
- IME, `EI` (liga só depois da instrução seguinte), `DI`, `HALT` e `STOP`.
- Serial mínima: guardar o byte escrito em FF01 quando FF02 recebe 0x81, só para ler a saída das ROMs de teste.
- Carregar uma ROM de 32 KiB em 0000–7FFF do array.

Pronto quando: o emulador passa numa prova pronta, feita pela comunidade. Existe um pacote de programas de teste chamado `cpu_instrs`, escrito por um programador conhecido como Blargg. Cada programa testa um grupo de instruções e, no fim, escreve "Passed" (passou) ou "Failed" (falhou). A fase 1 termina quando todos escrevem "Passed". A única exceção é o programa `02-interrupts`, que testa os avisos do hardware (interrupções); ele só consegue passar depois da fase 3.

#### Como rodar os testes da Blargg só com o núcleo

Os testes não precisam de tela: além de desenhar, cada programa escreve o resultado na porta serial (a do cabo link), um caractere por vez. Com o núcleo e o array de 64 KB, faltam quatro peças pequenas.

1. **Colocar a ROM no array.** As ROMs individuais do `cpu_instrs` (`01-special.gb`, `03-op sp,hl.gb`...) cabem em 32 KiB, então basta copiar o arquivo para o começo do array, sem MBC:

    ```c
    FILE* f = fopen("01-special.gb", "rb");
    fread(mem.data, 1, 0x8000, f);   // 0000–7FFF
    fclose(f);
    ```

2. **Começar como se o boot já tivesse rodado.** Sem boot ROM, os registradores começam com os valores pós-boot da lista acima, com o PC em 0100.

3. **Uma porta serial de mentira.** O teste escreve o caractere em `FF01` e depois `0x81` em `FF02`, que significa "envie". O `mem_write` intercepta isso:

    ```c
    if (address == 0xFF02 && value == 0x81) {
        putchar(mem->data[0xFF01]);   // imprime o caractere
        fflush(stdout);
    }
    mem->data[address] = value;
    ```

4. **O laço.** Executar uma instrução atrás da outra:

    ```c
    while (1) {
        cpu_step(&reg, &mem);
    }
    ```

Rodando `./gbemulator 01-special.gb`, o terminal mostra o nome do teste e, no fim, `Passed` ou `Failed` com o código das instruções que erraram. Como cada ROM cobre um grupo de instruções, dá para implementar um grupo e rodar a ROM dele.

Se o teste travar sem imprimir nada: alguns programas esperam o vídeo chegar ao fim da tela lendo a linha atual em `FF44`. Sem vídeo, essa leitura fica em 0 para sempre. Emuladores em fase inicial costumam fazer a leitura de `FF44` devolver `0x90` (linha 144, início do intervalo entre quadros). Não foi confirmado se o `cpu_instrs` precisa disso.

Para achar a instrução com bug quando um teste falha, compare o trace do emulador (registradores a cada instrução) com o de um emulador que já funciona; a primeira linha diferente aponta o erro. A comunidade tem ferramentas para isso, como o *gameboy-doctor* (não conferido).

### Fase 2 — Decodificador real e memórias

Peças: decodificador, WRAM, HRAM, boot ROM, ROM do cartucho sem MBC.

**Meta:** um hexdump de qualquer faixa de endereços que mostra, ao lado de cada byte, qual peça respondeu (ROM, WRAM, eco, HRAM, Not Usable ou barramento vazio).

- `bus_read` / `bus_write` com um `if` por faixa, chamando cada componente.
- WRAM de 8 KiB com o eco em E000–FDFF; HRAM de 127 bytes.
- ROM somente leitura: escrita em 0000–7FFF não altera nada.
- Not Usable: leitura devolve 00, escrita ignorada. Faixa sem dono devolve 0xFF.
- Boot ROM opcional: sobrepõe 0000–00FF até uma escrita em FF50. Sem boot ROM, começar direto nos valores pós-boot.

Pronto quando: os cenários BDD do guia "Do endereço ao chip" para eco, ROM, área não utilizável e barramento vazio passam, e o `cpu_instrs` continua passando.

### Fase 3 — Interrupções e timer

Peças: controlador de interrupções (IF), IE no núcleo, timer e divisor.

**Meta:** um trace de interrupções com o ciclo exato de cada uma (qual pediu, quando foi atendida, para qual vetor saltou) e um contador de ciclos confiável para medir trechos do jogo.

- Despacho: com IME ligado e `IE & IF` diferente de zero, empilha o PC e salta para 0040, 0048, 0050, 0058 ou 0060; o bit mais baixo vence.
- DIV conta a 16384 Hz e zera com qualquer escrita; TIMA conta na frequência escolhida em TAC (4096, 262144, 65536 ou 16384 Hz) e, ao passar de FF, recarrega com TMA e pede a interrupção ([Pan Docs](https://gbdev.io/pandocs/Timer_and_Divider_Registers.html)).
- `HALT` acorda com interrupção pendente.

Pronto quando: `02-interrupts` do `cpu_instrs` e o `instr_timing` passam.

### Fase 4 — Cartucho com MBC1

Peças: ROM do cartucho e MBC1.

**Meta:** um inspetor de cartucho que lê o cabeçalho (título, tipo, tamanhos, checksum) e navega pelos 16 bancos do Kirby; o disassembler passa a mostrar o banco de cada endereço.

- Ler o cabeçalho: tipo (0147), tamanho da ROM (0148), tamanho da RAM (0149).
- Banco fixo em 0000–3FFF e banco trocado em 4000–7FFF.
- Escritas: 2000–3FFF escolhem o banco (o valor 0 vira 1), 4000–5FFF e 6000–7FFF ficam para cartuchos maiores; 0000–1FFF libera a RAM, que o Kirby não tem.

Pronto quando: os testes de MBC1 da suíte Mooneye passam e o Kirby chega ao laço principal sem travar.

### Fase 5 — PPU, VRAM, OAM e DMA

Peças: PPU, VRAM, OAM, DMA da OAM, LCD.

**Meta:** a primeira imagem na tela e visualizadores da VRAM e da OAM: todos os tiles, o mapa de fundo e os 40 sprites com seus atributos.

- Registradores LCDC, STAT, SCY, SCX, LY, LYC, BGP, OBP0, OBP1, WY e WX.
- Tempo por linha: 456 dots, nos modos 2 (80 dots), 3 (172 a 289) e 0 (o resto); 144 linhas visíveis e 10 de VBlank, 70.224 dots por quadro, cerca de 59,7 quadros por segundo ([Pan Docs](https://gbdev.io/pandocs/Rendering.html)).
- Fundo, janela e sprites (até 10 por linha, 8×8 ou 8×16).
- Interrupções de VBlank e STAT; travas de VRAM no modo 3 e de OAM nos modos 2 e 3.
- DMA: escrever em FF46 copia 160 bytes para a OAM.
- Saída de 160×144 pixels para uma janela no PC.

Pronto quando: o `dmg-acid2` desenha a imagem esperada e o Kirby mostra a tela de título.

### Fase 6 — Joypad e serial completa

Peças: interface do joypad, porta serial.

**Meta:** jogar o Kirby pelo teclado e gravar as entradas quadro a quadro, para repetir uma partida igual e usá-la como teste de regressão.

- P1 (FF00): o jogo escolhe a linha (direções ou botões) e lê 4 bits; interrupção de joypad ao apertar.
- Serial com relógio interno e interrupção ao fim do byte.

Pronto quando: o Kirby é jogável do começo ao fim da primeira fase.

### Fase 7 — APU

Peças: APU e saída de áudio.

**Meta:** o som do jogo e um visualizador dos quatro canais, com a opção de silenciar cada um para ouvir as partes da música separadas.

- Quatro canais: dois de onda quadrada (um com sweep), um de onda (wave RAM em FF30–FF3F) e um de ruído.
- Sequenciador que controla duração, envelope e sweep; mixer e NR52 (liga e desliga o som).

Pronto quando: o `dmg_sound` da Blargg passa e o Kirby toca a música.

## Relógio e sincronização

Todas as peças andam no mesmo cristal: 1 T-cycle = 1 dot do vídeo, e 4 T-cycles = 1 M-cycle, que é o tempo de um acesso ao barramento ([Pan Docs](https://gbdev.io/pandocs/Rendering.html)). Não é preciso thread nem sistema de eventos: cada peça avança pelo número de ciclos que a CPU gastou, numa thread só.

### Os dois relógios

- **Tempo emulado:** um contador de ciclos. Ele não é uma peça do hardware, é só a anotação que ordena o andamento e que os testes conferem. Dentro do emulador, "o tempo passar" é somar nesse contador; nunca se espera nada.
- **Tempo real:** o relógio do computador. Ele só entra depois que o vídeo fecha um quadro e a tela é desenhada. É ali que o laço dorme.

O tempo real que cada instrução leva para ser calculada varia e não é controlado. Isso não afeta a emulação, porque nenhuma peça olha o relógio do computador: elas só recebem ciclos.

### Decisões tomadas

1. **Os ciclos são somados na execução de cada opcode.** Cada `case` do `cpu_step` soma o custo da instrução, tirado da [tabela de opcodes do gbdev](https://gbdev.io/gb-opcodes/optables/), e o `cpu_step` devolve o total. O custo da tabela já inclui a busca do opcode, a busca dos operandos, as leituras e escritas de dados e os passos internos. É o mesmo jeito do [gb.teensy](https://github.com/blazer82/gb.teensy/blob/master/lib/CPU/CPU.cpp) (`cyclesDelta`).
2. **A unidade é o T-cycle em todo o projeto.** NOP = 4, `JP a16` = 16. Nunca misturar com M-cycles, que é o erro mais fácil de cometer quando o número é escrito à mão.
3. **Instruções condicionais somam um valor por caminho.** Exemplo: `JR C, e8` soma 12 se saltar e 8 se não saltar. Os testes cobrem os dois caminhos.
4. **O HALT também soma.** Com a CPU parada, cada volta do laço conta 4 T-cycles, para o timer e o vídeo continuarem andando.
5. **Toda leitura e escrita de dado passa por `ler8` e `gravar8`.** Hoje elas não contam ciclos; existem para que a etapa 2 (abaixo) mude só elas, sem tocar nos opcodes.
6. **O tempo real é alinhado uma vez por quadro, contra um alvo absoluto.** O alvo é `início + ciclos_totais × 238,4 ns`, contado desde que a emulação começou. Se o laço estiver adiantado, dorme até o alvo (`clock_nanosleep` com `CLOCK_MONOTONIC` e `TIMER_ABSTIME`); se estiver atrasado, segue sem dormir. Como o alvo vem do total, um quadro lento é compensado no seguinte e o atraso não se acumula.
7. **A `cycle()` do `main.c` sai.** A espera em tempo real a cada batida, com busy-wait (dívida 7), e o contador global (dívida 6) são substituídos pelo contador de ciclos e pela espera por quadro.

### Etapas de precisão

| Etapa            | Como o tempo anda                                                                                          | Quando adotar                          | Custo                                             |
| ---------------- | ---------------------------------------------------------------------------------------------------------- | -------------------------------------- | ------------------------------------------------- |
| 1. Por instrução | Cada opcode soma seus ciclos; `cpu_step` devolve o total; o laço chama `timer_step` e `ppu_step` com ele   | Fases 1 a 6                            | Baixo; erra alguns ciclos dentro de uma instrução |
| 2. Por acesso    | `ler8`, `gravar8` e a busca avançam 4 T-cycles nas outras peças na hora, como o `cycles_passed(4)` do MAME | Quando ROMs como `mem_timing` falharem | Médio; muda só as funções de acesso               |
| 3. Por T-cycle   | Timer e vídeo andam dot a dot dentro do M-cycle                                                            | Quando os testes do Mooneye exigirem   | Alto                                              |

O limite da etapa 1: se uma instrução lê o timer no meio dela (por exemplo, `LDH A, (0xFF04)`), ela vê o timer alguns ciclos atrasado, porque ele só anda no fim da instrução. Jogos e os `cpu_instrs` não percebem isso; os testes de timing mais finos percebem.

### O laço na etapa 1

```
inicio = agora_real()
ciclos_totais = 0
ciclos_do_quadro = 0

repete:
    ciclos = cpu_step()            <- executa a instrução (ou o HALT) e devolve os T-cycles
    timer_step(ciclos)
    ppu_step(ciclos)
    ciclos_totais += ciclos
    ciclos_do_quadro += ciclos

    se ciclos_do_quadro >= 70224:  <- o vídeo fechou um quadro
        ciclos_do_quadro -= 70224
        desenha a tela
        alvo = inicio + ciclos_totais × 238,4 ns
        se agora_real() < alvo: dorme até alvo
```

### Como testar

- **Ciclos por opcode:** o cenário coloca o contador num valor, executa um passo e confere o contador no fim, com o valor da tabela. Um teste que percorre todos os opcodes e compara com a tabela pega um ciclo esquecido.
- **Quadro:** com o contador do quadro em 70216, uma instrução de 16 T-cycles fecha o quadro e sobram 8.
- **Espera em tempo real:** fica fora dos testes de unidade. Se um dia precisar testar, o relógio do computador entra como parâmetro (um par de funções `agora` e `dormir_ate`), e o teste passa um relógio falso que só anota o alvo pedido.

## Marcos de validação

Cada fase fecha com uma ROM de teste pública, e o Kirby é o teste final. A coleção [c-sp/gameboy-test-roms](https://github.com/c-sp/gameboy-test-roms) reúne as suítes abaixo; para cada ROM é preciso saber o modelo de console que ela espera e como ela informa o resultado.

| ROM ou suíte                    | Autor             | O que verifica                                                         | Fase                  |
| ------------------------------- | ----------------- | ---------------------------------------------------------------------- | --------------------- |
| `cpu_instrs` (ROMs individuais) | Blargg            | Resultado e flags de cada grupo de instruções                          | 1 e 3                 |
| `instr_timing`                  | Blargg            | Ciclos de cada instrução, medidos pelo timer                           | 3                     |
| `mem_timing`                    | Blargg            | Em que ciclo cada acesso à memória acontece                            | Sincronização etapa 2 |
| Mooneye Test Suite              | Joonas Javanainen | Comportamentos finos de CPU, timer, interrupções e MBC1                | 3 e 4                 |
| `dmg-acid2`                     | Matt Currie       | Fundo, janela, sprites e prioridades do PPU, comparando com uma imagem | 5                     |
| `dmg_sound`                     | Blargg            | Canais e registradores da APU                                          | 7                     |
| Kirby's Dream Land              | —                 | Jogo real com MBC1, 256 KiB, sem RAM                                   | 4 a 7                 |

A coleção confere os testes da Blargg comparando a tela com capturas esperadas, depois de um tempo de execução definido ([como verificar](https://github.com/c-sp/gameboy-test-roms/blob/master/src/howto/blargg.md)). Antes de ter vídeo, a saída pela porta serial é o atalho usado na comunidade; vale confirmar no readme de cada ROM.

## Decisões em aberto e riscos

Quatro decisões precisam ser tomadas antes das fases em que pesam; nenhuma bloqueia a fase 1.

- [ ] **Nome e fronteira do decodificador** (antes da fase 2): `bus`, `address_decoder` ou outro nome fiel ao hardware, e se ele recebe uma struct `GameBoy` com todas as peças.
- [ ] **Boot ROM** (fase 2): rodar um dump próprio do console ou começar direto nos valores pós-boot. O arquivo da boot ROM não deve ir para o repositório.
- [ ] **Biblioteca de janela e áudio** (fase 5): SDL2 é a escolha comum em C; precisa entrar no `Makefile`.
- [ ] **Executor de `.feature`** (qualquer fase): construir o runner de Gherkin em C antes ou depois do núcleo. Enquanto ele não existe, um cenário por função de teste com Dado, Quando e Então em comentários facilita a migração.

Riscos:

- **Escopo crescer para fora do emulador:** o runner de Gherkin e o framework de testes podem parar o núcleo. Uma saída é deixar o ferramental crescer puxado por uma necessidade real de cada fase.
- **Tempo errado dentro das instruções:** a sincronização por instrução pode fazer o `mem_timing` e alguns efeitos do PPU falharem; a etapa 2 corrige mudando só `ler8`, `gravar8` e a busca.
- **Ciclo escrito errado à mão:** um opcode com o custo errado, ou em M-cycles em vez de T-cycles, faz o timer andar errado. O teste que compara todos os opcodes com a tabela pega isso.
- **Detalhe físico não confirmado:** a ligação exata do pino de seleção da WRAM não foi conferida num esquema elétrico; não muda o comportamento emulado.

## Referências

- [Pan Docs: Memory Map](https://gbdev.io/pandocs/Memory_Map)
- [Pan Docs: Rendering](https://gbdev.io/pandocs/Rendering.html)
- [Pan Docs: Timer and Divider Registers](https://gbdev.io/pandocs/Timer_and_Divider_Registers.html)
- [Pan Docs: Power Up Sequence](https://gbdev.io/pandocs/Power_Up_Sequence.html)
- [c-sp/gameboy-test-roms](https://github.com/c-sp/gameboy-test-roms) e o [guia de verificação da Blargg](https://github.com/c-sp/gameboy-test-roms/blob/master/src/howto/blargg.md)
- [MAME](https://github.com/mamedev/mame), commit 888b5d7: `src/devices/cpu/lr35902/lr35902.cpp`, `src/mame/nintendo/gb.cpp`, `src/devices/video/gb_lcd.cpp`, `src/devices/bus/gameboy/`
- Guia "Do endereço ao chip" e artigo `livro/06_STACK_POINTER.md` do projeto
