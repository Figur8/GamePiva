# GamePiva

Um emulador do Game Boy clássico (DMG) escrito em C, como hobby de estudo.

## Por que este projeto existe

Este é um projeto de tempo livre. O objetivo não é fazer o emulador mais rápido, mais completo ou mais bonito, e sim **aprender**: entender como o hardware do Game Boy funciona, peça por peça, e praticar C no caminho.

Também vale avisar: eu não sei C. Este projeto é uma das minhas primeiras experiências com a linguagem, então ponteiros, structs, headers e o `make` estão sendo aprendidos aqui mesmo, errando bastante no caminho. Se o código parecer de quem está começando, é porque é.

Por isso, muita coisa aqui está longe do jeito "certo" ou mais eficiente de fazer. Em vários casos eu sei como fazer diferente, e às vezes melhor. Mas é o meu tempo livre: só vou melhorar alguma coisa quando melhorar for divertido. Se uma solução simples resolve e me ensina o que eu queria aprender, ela fica.

## Como o projeto é feito

A regra do projeto é uma só: **manda o quanto eu estou a fim de fazer algo e me divertindo fazendo isso.**

Na prática, a parte que eu quero aprender, o emulador em si, eu escrevo à mão: escrever, errar e entender o erro é justamente o que me interessa. Fora isso, a IA entra no projeto de três jeitos:

- **Como par de programação.** Eu escrevo o código, e ela faz o papel da pessoa sentada ao lado: tira dúvidas, revisa o que eu escrevi, aponta onde errei e explica conceitos quando eu travo.
- **Como fazedora das coisas chatas.** O `Makefile` e os documentos de estudo em Markdown (como o `livro/06_STACK_POINTER.md`, o `livro/01_BITS_E_BYTES.md`, o `livro/02_ENDIANNESS.md` e o `ROADMAP.md`) foram gerados com ajuda dela.
- **No modo "só ver rolar".** Vai haver coisas vibecodadas: ferramentas em volta do emulador e refactorings que eu esteja sem saco de fazer e ache mais divertido assistir acontecendo.

O que foi gerado foi gerado simplesmente porque, naquele momento, não tinha importância para mim: não era a parte que eu queria aprender. Com certeza vou curtir reescrever algumas dessas coisas com as minhas palavras no futuro, quando isso virar a parte divertida.

A ideia é parecida com a do MAME: cada peça física do Game Boy (o núcleo SM83, o decodificador de endereços, as memórias, o vídeo, o som, o cartucho) vira um módulo próprio, e as peças só conversam pelos mesmos caminhos que existem no hardware. Os testes são escritos antes do código (TDD), a partir de cenários descritos em Gherkin.

## Estado atual

Ainda no começo. Hoje existem:

- os registradores do núcleo SM83 (`registers.h` / `registers.c`);
- uma memória provisória de 64 KB (`memory.h` / `memory.c`);
- a operação de empilhar da pilha (`sm83.h` / `sm83.c`);
- testes para cada uma dessas partes.

O plano completo, fase por fase, está no `ROADMAP.md`.

## Como compilar e testar

Precisa de um compilador C (GCC ou Clang) e do `make`. Para o PDF do livro, também do `pandoc` e do `xelatex`.

```sh
make help     # lista os comandos disponíveis
make build    # compila o emulador
make run      # compila e roda o emulador
make test     # compila e roda todos os testes (todo arquivo test_*.c)
make pdf      # junta os capítulos da pasta livro/ num livro.pdf
make clean    # apaga os arquivos gerados
```

## Documentos de estudo

Os capítulos do livro ficam na pasta `livro/`, numerados na ordem do livro. `make pdf` junta todos num `livro.pdf`.

| Arquivo                      | Assunto                                                |
| ---------------------------- | ------------------------------------------------------ |
| `ROADMAP.md`                 | as peças físicas do Game Boy e as fases do projeto     |
| `LIVRO_ROADMAP.md`           | o plano do livro: capítulos, padrão e ordem de escrita |
| `livro/01_BITS_E_BYTES.md`   | hexadecimal e operações de bits                        |
| `livro/02_ENDIANNESS.md`     | big-endian e little-endian                             |
| `livro/04_CLOCK_E_CICLOS.md` | clock, T-cycles, M-cycles e o laço do emulador         |
| `livro/05_REGISTRADORES.md`  | os registradores, em geral e no SM83                   |
| `livro/06_STACK_POINTER.md`  | a pilha e o stack pointer, em geral e no SM83          |
| `DIVIDAS_TECNICAS.md`        | o que eu sei que precisa melhorar                      |
| `livro/99_REFERENCIAS.md`    | onde estou estudando                                   |

## Contribuições

Este é um projeto pessoal de estudo, então não estou procurando contribuições de código. Dicas, correções nos documentos e indicações de material de estudo são bem-vindas.
