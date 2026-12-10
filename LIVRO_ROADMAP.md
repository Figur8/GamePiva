# Roadmap do livro

O plano de um livro sobre como o Game Boy clássico funciona por dentro, escrito enquanto o GamePiva é construído. Cada capítulo nasce de uma peça que acabou de ser estudada e programada, e é escrito no mesmo padrão dos artigos que já estão no projeto (`livro/06_STACK_POINTER.md`, `livro/01_BITS_E_BYTES.md`, `livro/02_ENDIANNESS.md`).

**Título provisório:** *Do bit ao Kirby: o Game Boy por dentro, peça por peça.*

**Para quem é:** alguém que sabe programar um pouco, mas não sabe C nem eletrônica, e quer entender como um console funciona construindo um emulador. É o leitor que o autor era no começo do projeto.

---

## O padrão de cada capítulo

Todo capítulo segue a mesma estrutura. Os artigos já escritos são o modelo.

| Parte                 | O que tem                                                                                                                                   |
| --------------------- | ------------------------------------------------------------------------------------------------------------------------------------------- |
| Abertura              | Duas linhas dizendo o que é a Parte 1 e o que é a Parte 2, e a frase de controle: "se a Parte 1 citar X, está no lugar errado"              |
| Parte 1: em geral     | O conceito em qualquer máquina, sem nenhum número do Game Boy; comparação com outras CPUs; riscos e confusões comuns; um resumo em diagrama |
| Parte 2: no Game Boy  | Como o DMG faz; endereços, instruções e ciclos reais; uma tabela "o que muda em relação ao caso geral"; um resumo em diagrama               |
| Como ficou no projeto | O código real do GamePiva, o que está certo, o que falta, e a dívida técnica ligada                                                         |
| Cenários Gherkin      | Comportamentos em `# language: pt`, no padrão `[Ação ou condição] e deve [resultado]`, prontos para virar teste                             |
| Referências           | Pan Docs primeiro, depois as outras fontes                                                                                                  |

## Regras de escrita

1. **Português simples.** Um termo técnico só aparece depois de explicado com uma comparação do dia a dia (a pilha de pratos, a bancada do cozinheiro, o metrônomo).
2. **Geral antes do específico.** O leitor entende a ideia antes de ver o endereço.
3. **Desenhos em texto.** Diagramas ASCII, que funcionam no terminal, no nvim e no GitHub.
4. **Tabelas alinhadas no texto puro**, para serem legíveis sem renderizar.
5. **Valores concretos.** Nada de "um valor qualquer": sempre `0x1234`, com os dois bytes diferentes.
6. **Código real.** O capítulo mostra o código como ele está no projeto, inclusive os erros e o que ainda falta.
7. **Fatos com fonte.** Todo número do hardware aponta para o Pan Docs ou para uma ROM de teste.

---

## Capítulos

Status: **escrito** (já existe no padrão), **rascunho** (existe, mas fora do padrão), **a escrever**.

A coluna "Fase" liga o capítulo à fase do `ROADMAP.md` em que a peça é programada.

### Parte I — Fundamentos

| Nº  | Capítulo                        | Arquivo                      | Fase | Status   |
| --- | ------------------------------- | ---------------------------- | ---- | -------- |
| 1   | Bits, bytes e operações de bits | `livro/01_BITS_E_BYTES.md`   | 1    | escrito  |
| 2   | Big-endian e little-endian      | `livro/02_ENDIANNESS.md`     | 1    | escrito  |
| 3   | Ponteiros, `.` e `->` em C      | doc "Estudos de C"           | 1    | rascunho |
| 4   | Clock e ciclos                  | `livro/04_CLOCK_E_CICLOS.md` | 1    | escrito  |

### Parte II — O núcleo SM83

| Nº  | Capítulo                                     | Arquivo                     | Fase | Status     |
| --- | -------------------------------------------- | --------------------------- | ---- | ---------- |
| 5   | Registradores                                | `livro/05_REGISTRADORES.md` | 1    | escrito    |
| 6   | A pilha e o stack pointer                    | `livro/06_STACK_POINTER.md` | 1    | escrito    |
| 7   | Buscar, decodificar, executar                | —                           | 1    | a escrever |
| 8   | Instruções de carga (LD)                     | —                           | 1    | a escrever |
| 9   | Contas e flags (ALU, meio-transporte)        | —                           | 1    | a escrever |
| 10  | Saltos, CALL e RET                           | —                           | 1    | a escrever |
| 11  | O prefixo CB: bits, rotações e deslocamentos | —                           | 1    | a escrever |
| 12  | Disassembler e trace                         | —                           | 1    | a escrever |

### Parte III — Barramento e memória

| Nº  | Capítulo                                     | Arquivo | Fase | Status     |
| --- | -------------------------------------------- | ------- | ---- | ---------- |
| 13  | Mapa de memória e decodificador de endereços | —       | 2    | a escrever |
| 14  | Ligar o console: reset, boot ROM e FF50      | —       | 2    | a escrever |
| 15  | Interrupções, IME, HALT e STOP               | —       | 3    | a escrever |
| 16  | Timer e divisor                              | —       | 3    | a escrever |
| 17  | O cartucho, o cabeçalho e o MBC1             | —       | 4    | a escrever |

### Parte IV — Imagem, controle e som

| Nº  | Capítulo                     | Arquivo | Fase | Status     |
| --- | ---------------------------- | ------- | ---- | ---------- |
| 18  | PPU: como a tela é desenhada | —       | 5    | a escrever |
| 19  | Tiles, fundo e janela        | —       | 5    | a escrever |
| 20  | Sprites, OAM e DMA           | —       | 5    | a escrever |
| 21  | Joypad                       | —       | 6    | a escrever |
| 22  | Serial e cabo link           | —       | 6    | a escrever |
| 23  | APU: os quatro canais de som | —       | 7    | a escrever |

### Parte V — Método

| Nº  | Capítulo                                               | Arquivo | Fase  | Status     |
| --- | ------------------------------------------------------ | ------- | ----- | ---------- |
| 24  | TDD e BDD num emulador                                 | —       | todas | a escrever |
| 25  | Validar com ROMs de teste (Blargg, Mooneye, dmg-acid2) | —       | 1 a 7 | a escrever |
| 26  | Olhando o MAME: um módulo por peça física              | —       | todas | a escrever |

### Fim do livro

| Nº  | Capítulo    | Arquivo                   | Fase  | Status  |
| --- | ----------- | ------------------------- | ----- | ------- |
| 99  | Referências | `livro/99_REFERENCIAS.md` | todas | escrito |

O 99 garante que as referências fiquem sempre no fim do PDF, depois de qualquer capítulo novo. Toda fonte nova citada num capítulo entra também nele.

---

## Gerar o PDF

`make pdf` junta todos os `.md` da pasta `livro/`, em ordem de nome, num `livro.pdf` com sumário. Cada capítulo começa numa página nova. Precisa do `pandoc` e do `xelatex` instalados. Um capítulo novo entra no PDF só por existir na pasta com o número certo no nome.

## Ordem de escrita

O livro é escrito na ordem em que o emulador é construído, não na ordem dos capítulos. Um capítulo da Parte II só é escrito depois que a peça passou nos testes, para que a seção "Como ficou no projeto" mostre código que funciona.

```
   agora ──> 7 (buscar, decodificar, executar) junto com o cpu_step
         ──> 8, 9, 10, 11 conforme os opcodes forem implementados
         ──> 12 quando o disassembler sair (meta da fase 1)
         ──> 3 revisado para o padrão (sai do rascunho)
         ──> Parte III, seguindo as fases 2 a 4
         ──> Parte IV, seguindo as fases 5 a 7
         ──> Parte V por último, olhando para trás
```

## Revisões pendentes nos capítulos escritos

- **Capítulo 1 (`livro/01_BITS_E_BYTES.md`):** quando a dívida 1 (`;` nos `#define`) for corrigida, tirar o aviso "hoje isso não compila" da seção 10.
- **Capítulo 4 (`livro/04_CLOCK_E_CICLOS.md`):** reescrever a seção "Como ficou no projeto" quando o `cpu_step` substituir o laço com busy-wait.
- **Capítulo 5 (`livro/05_REGISTRADORES.md`):** atualizar a seção 15.2 quando a máscara do F entrar no `set_af_register` e os testes de BC, DE e HL existirem.
- **Capítulo 6 (`livro/06_STACK_POINTER.md`):** ganhar uma seção "Como ficou no projeto" com o `stack_push`, o `stack_pop` e o tipo `PairSetter` (hoje o código aparece só na seção 11.1 do `livro/01_BITS_E_BYTES.md`), e um cenário de `POP AF` usando o `set_af_register` com a máscara.

## Decisões em aberto

- [ ] **Formato final:** continuar em Markdown no repositório, ou montar um livro (mdBook, Pandoc para PDF/EPUB) quando houver capítulos suficientes.
- [ ] **Língua:** só português, ou uma versão em inglês depois.
- [x] **Onde ficam os capítulos:** na pasta `livro/`, com o número do capítulo no começo do nome (`05_REGISTRADORES.md`). O número define a ordem no PDF.
- [ ] **Exercícios:** se cada capítulo termina com exercícios, ou se os cenários Gherkin já cumprem esse papel.
