# Referências

Todas as fontes usadas no livro e no projeto, agrupadas por assunto. Quando duas fontes discordam, vale o Pan Docs, e acima dele vale o resultado de uma ROM de teste rodando em hardware real.

## Documentação do hardware

O Pan Docs é a referência principal: é mantido pela comunidade gbdev e corrigido sempre que um teste em hardware real mostra algo novo.

- [Pan Docs: Memory Map](https://gbdev.io/pandocs/Memory_Map.html): o mapa de endereços, de `0x0000` a `0xFFFF`.
- [Pan Docs: CPU Registers and Flags](https://gbdev.io/pandocs/CPU_Registers_and_Flags.html): os registradores e as flags do SM83.
- [Pan Docs: CPU Instruction Set](https://gbdev.io/pandocs/CPU_Instruction_Set.html): o que cada instrução faz.
- [Pan Docs: Power Up Sequence](https://gbdev.io/pandocs/Power_Up_Sequence.html): a boot ROM e o estado dos registradores depois dela.
- [Pan Docs: Interrupts](https://gbdev.io/pandocs/Interrupts.html): IME, IE, IF e os endereços de cada interrupção.
- [Pan Docs: Timer and Divider Registers](https://gbdev.io/pandocs/Timer_and_Divider_Registers.html): DIV, TIMA, TMA e TAC.
- [Pan Docs: Rendering Overview](https://gbdev.io/pandocs/Rendering.html): dots, linhas e quadros do vídeo.
- [Pan Docs: The Cartridge Header](https://gbdev.io/pandocs/The_Cartridge_Header.html): o cabeçalho do cartucho e os checksums.
- [Pan Docs: OAM Corruption Bug](https://gbdev.io/pandocs/OAM_Corruption_Bug.html): o bug que corrompe a memória dos sprites.
- [Tabela de opcodes do SM83 (gbdev)](https://gbdev.io/gb-opcodes/optables/): os 256 opcodes e os 256 do prefixo CB, com bytes e ciclos.
- [Game Boy CPU Manual](http://marc.rawer.de/Gameboy/Docs/GBCPUman.pdf): manual antigo feito pela comunidade. Ajuda a entender, mas tem erros conhecidos; na dúvida, vale o Pan Docs.

## O hardware físico

- [Game Boy Museum: a placa e a CPU](https://www.gameboymuseum.com/single-post/gb-hardware-part-2-mainboard-cpu): fotos e explicação da placa do DMG e do chip principal.

## Outros emuladores e guias

- [MAME](https://github.com/mamedev/mame): o modelo de "um módulo por peça física"; os arquivos `lr35902.cpp` (núcleo) e `gb.cpp` (mapa de memória) são os que mais aparecem no projeto.
- [Writing a Game Boy emulator in C (CrociDB)](https://crocidb.com/post/gameboy-emulator1/): um emulador em C puro, contado passo a passo.
- [DMG-01: How to Emulate a Game Boy](https://rylev.github.io/DMG-01/public/book/cpu/register_data_instructions.html): livro sobre um emulador em Rust, com boa explicação dos registradores e das instruções.

## Testes

- [c-sp/gameboy-test-roms](https://github.com/c-sp/gameboy-test-roms): coleção das ROMs de teste (Blargg, Mooneye, dmg-acid2 e outras), com instruções de como cada uma informa o resultado.
- [Como rodar as ROMs da Blargg](https://github.com/c-sp/gameboy-test-roms/blob/master/src/howto/blargg.md): a saída pela porta serial usada na fase 1.

## Linguagem C

- [cppreference: operadores aritméticos e de bits em C](https://en.cppreference.com/w/c/language/operator_arithmetic): `&`, `|`, `^`, `~`, `<<`, `>>` e a promoção para `int`.
