# Roadmap do livro

O plano de um livro sobre como o Game Boy clássico funciona por dentro, escrito enquanto o GamePiva é construído. Cada capítulo nasce de uma peça que acabou de ser estudada, e é escrito no mesmo padrão dos artigos que já estão no projeto (`livro/06_STACK_POINTER.md`, `livro/01_BITS_E_BYTES.md`, `livro/02_ENDIANNESS.md`).

**Título:** *Emulação de Game Boy clássico, especificada por exemplificação.*

**A abordagem:** o livro estuda a emulação a partir do comportamento. Cada peça do Game Boy é descrita pelo que ela faz e pode ser observado de fora, e esse comportamento é escrito como exemplos concretos (cenários BDD) antes de virar código. O título faz referência ao livro *Specification by Example*, de Gojko Adzic: especificação por exemplificação é a visão de BDD que guia o livro.

**Para quem é:** alguém que sabe programar um pouco, mas não sabe C nem eletrônica, e quer entender como um console funciona construindo um emulador. É o leitor que o autor era no começo do projeto.

---

## O padrão de cada capítulo

Todo capítulo segue a mesma estrutura. Os artigos já escritos são o modelo.

| Parte                | O que tem                                                                                                                                   |
| -------------------- | ------------------------------------------------------------------------------------------------------------------------------------------- |
| Abertura             | Duas linhas dizendo o que é a Parte 1 e o que é a Parte 2, e a frase de controle: "se a Parte 1 citar X, está no lugar errado"              |
| Parte 1: em geral    | O conceito em qualquer máquina, sem nenhum número do Game Boy; comparação com outras CPUs; riscos e confusões comuns; um resumo em diagrama |
| Parte 2: no Game Boy | Como o DMG faz; endereços, instruções e ciclos reais; uma tabela "o que muda em relação ao caso geral"; um resumo em diagrama               |
| Cenários Gherkin     | Comportamentos em `# language: pt`, no padrão `[Ação ou condição] e deve [resultado]`, prontos para virar teste                             |

## Regras de escrita

1. **Comportamento primeiro.** O capítulo explica o que a peça faz e mostra isso em exemplos práticos que viram cenários. Não lista tudo o que existe: tabelas completas (todos os opcodes, todos os registradores de hardware) ficam no `90_NOMENCLATURA.md` ou nas referências.
2. **Um assunto por vez.** O conceito, depois como ele aparece no Game Boy, depois os cenários. Detalhes de outra peça ou de outra fase não entram só porque apareceram no exemplo.
3. **Sempre o porquê.** Toda afirmação de "é assim" vem com o motivo de ser assim. Se algo parece contraintuitivo, o texto diz isso e explica antes de seguir.
4. **Um nome por coisa.** Depois que um termo foi apresentado, o livro usa sempre esse termo. A comparação do dia a dia (a caixinha, a pilha de pratos) serve só para apresentar a ideia; dali em diante vale o nome técnico (endereço, pilha).
5. **Português simples.** Um termo técnico só aparece depois de explicado com uma comparação do dia a dia (a pilha de pratos, a bancada do cozinheiro, o metrônomo).
6. **Geral antes do específico.** O leitor entende a ideia antes de ver o endereço.
7. **Desenhos em texto.** Diagramas ASCII, que funcionam no terminal, no nvim e no GitHub.
8. **Tabelas alinhadas no texto puro**, para serem legíveis sem renderizar.
9. **Valores concretos.** Nada de "um valor qualquer": sempre `0x1234`, com os dois bytes diferentes.
10. **Sem implementação.** O livro não mostra como implementar nem o código do projeto. Cada capítulo é explicação geral, funcionamento no Game Boy clássico e cenários. Para explicar como algo funciona, no máximo um diagrama. Também não usa linguagem de programação como exemplo: nada de "em C funciona assim". As operações de bits aparecem como operações (`>>`, `&`, `|`), não como código.
11. **Fatos com fonte.** Todo número do hardware vem do Pan Docs ou de uma ROM de teste. As fontes ficam todas juntas no fim do livro (`99_REFERENCIAS.md`), nunca dentro dos capítulos.
12. **Citar capítulos pelo nome.** Dentro do livro, um capítulo é citado pelo título e, se preciso, pela seção: "seção 3 do capítulo *Nomenclatura*", nunca pelo nome do arquivo (`90_NOMENCLATURA.md`). O leitor do PDF não vê arquivos.
13. **Diagramas cabem na página.** Nenhuma linha de diagrama passa de 88 caracteres; acima disso o PDF quebra a linha e o desenho se desfaz. Os cenários Gherkin podem passar, porque o PDF quebra a linha deles e continua legível.
14. **Diagrama no lugar certo.** Um diagrama que vale para qualquer CPU fica na Parte 1. Na Parte 2 entra só o que é do Game Boy, como os T-cycles de cada etapa.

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

| Nº  | Capítulo                                     | Arquivo                                   | Fase | Status     |
| --- | -------------------------------------------- | ----------------------------------------- | ---- | ---------- |
| 5   | Registradores                                | `livro/05_REGISTRADORES.md`               | 1    | escrito    |
| 6   | A pilha e o stack pointer                    | `livro/06_STACK_POINTER.md`               | 1    | escrito    |
| 7   | Buscar, decodificar, executar                | `livro/07_BUSCAR_DECODIFICAR_EXECUTAR.md` | 1    | escrito    |
| 8   | Instruções de carga (LD)                     | —                                         | 1    | a escrever |
| 9   | Contas e flags (ALU, meio-transporte)        | —                                         | 1    | a escrever |
| 10  | Saltos, CALL e RET                           | —                                         | 1    | a escrever |
| 11  | O prefixo CB: bits, rotações e deslocamentos | —                                         | 1    | a escrever |
| 12  | Disassembler e trace                         | —                                         | 1    | a escrever |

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

| Nº  | Capítulo          | Arquivo                         | Fase  | Status  |
| --- | ----------------- | ------------------------------- | ----- | ------- |
| 90  | Nomenclatura      | `livro/90_NOMENCLATURA.md`      | todas | escrito |
| 91  | Tabela de opcodes | `livro/91_TABELA_DE_OPCODES.md` | todas | escrito |
| 99  |                   |                                 |       |         |
O 90 é o capítulo de consulta com os nomes e as notações dos manuais (opcode, operando, `n8`, `a16`, `r8`, `cc`...). O 91 é a tabela completa dos opcodes, com o tamanho e os T-cycles de cada um, e a tabela do prefixo CB. O 99 garante que as referências fiquem sempre no fim do PDF, depois de qualquer capítulo novo. Toda fonte nova citada num capítulo entra também nele.

---

## Gerar o PDF

`make pdf` junta todos os `.md` da pasta `livro/`, em ordem de nome, num `livro.pdf` com sumário. Cada capítulo começa numa página nova. Precisa do `pandoc` e do `xelatex` instalados. Um capítulo novo entra no PDF só por existir na pasta com o número certo no nome.

## Ordem de escrita

O livro é escrito na ordem em que o emulador é construído, não na ordem dos capítulos. Um capítulo só é escrito depois que a peça foi estudada e os cenários dela fazem sentido.

```
   agora ──> 8, 9, 10, 11 conforme os opcodes forem implementados
         ──> 12 quando o disassembler sair (meta da fase 1)
         ──> 3 revisado para o padrão (sai do rascunho)
         ──> Parte III, seguindo as fases 2 a 4
         ──> Parte IV, seguindo as fases 5 a 7
         ──> Parte V por último, olhando para trás
```

## Revisões pendentes nos capítulos escritos

- **Capítulo 6 (`livro/06_STACK_POINTER.md`):** um cenário de `POP AF` mostrando os 4 bits baixos do F descartados quando o byte vem da pilha.

## Decisões em aberto

- [ ] **Formato final:** continuar em Markdown no repositório, ou montar um livro (mdBook, Pandoc para PDF/EPUB) quando houver capítulos suficientes.
- [ ] **Língua:** só português, ou uma versão em inglês depois.
- [x] **Onde ficam os capítulos:** na pasta `livro/`, com o número do capítulo no começo do nome (`05_REGISTRADORES.md`). O número define a ordem no PDF.
- [ ] **Exercícios:** se cada capítulo termina com exercícios, ou se os cenários Gherkin já cumprem esse papel.
