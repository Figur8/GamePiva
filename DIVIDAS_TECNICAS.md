# Dívidas técnicas do gbemulator

Lista do que precisa ser corrigido ou aprendido no projeto. Está em ordem de aprendizado: os primeiros itens são pré-requisitos para os seguintes. Não tem solução pronta de propósito: a ideia é você descobrir e corrigir, e me chamar quando travar.

Para cada item: o que é, por que importa, como verificar.

---

## 1. Macros `FLAG_*` com `;` no final

**Arquivo:** `registers.h`, linhas 17 a 20

**O que é:** as macros terminam com ponto e vírgula:
```c
#define FLAG_Z (1 << 7);
```

**Por que importa:** o pré-processador cola o texto literalmente. Quando você escreve `if (reg.F & FLAG_Z)`, o resultado vira `if (reg.F & (1 << 7);)`, que não compila. Funciona nos testes só porque eles usam `FLAG_Z` como instrução isolada.

**Como verificar:** adicione um `if (reg.F & FLAG_Z)` em qualquer lugar e rode `make build`.

**Conceito para estudar:** pré-processador e macros (`#define`).

---

## 2. Função `main.c` duplicada

**Arquivo:** `main.c`, linhas 20 a 58

**O que é:** `main.c` tem as mesmas funções `get_*_register` e `set_*_register` que `registers.c`. O projeto tem duas cópias do mesmo código.

**Por que importa:** se você tentar linkar `main.c` com `registers.c`, o compilador reclama de símbolos definidos duas vezes. Hoje o Makefile evita isso compilando `main.c` sozinho. Quando o código crescer, isso vira confusão.

**Como verificar:** rode `cc -o teste main.c registers.c` e veja o erro de "multiple definition".

**Conceito para estudar:** arquivos `.c` e `.h`, declaração versus definição, linkagem.

---

## 3. Ordem inconsistente em `set_hl_register`

**Arquivo:** `registers.c`, linha 39 (e `main.c`, linha 55)

**O que é:** os outros pares (`set_af`, `set_bc`, `set_de`) recebem primeiro o byte alto. `set_hl` recebe primeiro o byte baixo (`value_l`), depois o alto (`value_h`).

**Por que importa:** é fácil chamar a função com os argumentos na ordem errada e não perceber, porque ambos são `uint8_t`. O compilador não avisa.

**Como verificar:** olhe os nomes dos parâmetros nas três funções e compare.

**Conceito para estudar:** convenções de API (ordem de parâmetros) e endianness (byte alto e baixo).

---

## 4. Testes não falham de verdade

**Arquivo:** `test_registers.c`

**O que é:** os testes imprimem `PASS` ou `FAIL`, mas `main()` sempre retorna 0. Um teste quebrado não faz o `make test` falhar.

**Por que importa:** um teste que não bloqueia nada não serve como rede de segurança. Você pode quebrar o código e o `make test` continuar "verde".

**Como verificar:** mude um valor esperado de propósito, rode `make test` e veja que o exit code continua 0 (`echo $?` logo depois).

**Conceito para estudar:** código de saída de um programa (`return 0` e `return 1`), e `assert` de `<assert.h>`.

---

## 5. Aviso de compilação ignorado

**Arquivo:** `Makefile`

**O que é:** o Makefile usa `-Wall -Wextra`, mas não usa `-Werror`. Os avisos aparecem, mas não impedem a compilação.

**Por que importa:** avisos do compilador são pistas de bugs. Ignorá-los vira hábito.

**Como verificar:** rode `make clean && make build` e leia o que aparece. Depois teste `-Werror` no `CFLAGS` do Makefile para ver a diferença.

**Conceito para estudar:** flags de warning do compilador.

---

## 6. Variável global `system_clock_count`

**Arquivo:** `main.c`, linha 60

**O que é:** a variável é global e é alterada dentro de `cycle()`. Qualquer parte do programa pode mexer nela.

**Por que importa:** quando o emulador crescer, fica difícil saber quem mudou o valor e quando. Estado global dificulta testes.

**Como verificar:** procure onde a variável é lida e escrita. Hoje é só em `cycle()`, mas isso não vai durar.

**Conceito para estudar:** escopo de variáveis e variáveis globais versus passagem por parâmetro.

---

## 7. Loop de tempo com busy-wait

**Arquivo:** `main.c`, função `cycle()`, linhas 62 a 74

**O que é:** a função espera em um `while` checando `clock()` até passar o tempo. Isso consome 100% da CPU enquanto espera. Além disso, o `printf` roda a cada ciclo, então o terminal fica inundado.

**Por que importa:** o emulador precisa rodar em velocidade real (4.194304 MHz), mas o correto é contar ciclos da CPU, não esperar tempo real. Esse loop é um placeholder.

**Como verificar:** rode `make run` por um segundo e veja a quantidade de linhas no terminal. Pare com Ctrl+C.

**Conceito para estudar:** `clock()` e `time.h`, e a diferença entre tempo de parede e contagem de ciclos.

---

## 8. `cpu.c` vazio

**Arquivo:** `cpu.c`

**O que é:** o arquivo existe mas não tem nada. Não há CPU, memória nem barramento implementados.

**Por que importa:** esse é o núcleo do emulador. Sem ele, o projeto ainda não executa nenhuma instrução de Game Boy.

**Como verificar:** `wc -c cpu.c` retorna 0.

**Conceito para estudar:** ciclo fetch, decode, execute.

---

## 9. Sem módulo de memória nem de cartucho

**O que é:** não existe nada para representar a memória de 64 KB nem para carregar a ROM (`.gb`).

**Por que importa:** toda instrução lê e escreve na memória. Sem isso, não há como testar nada além dos registradores.

**Como verificar:** procure por `memory`, `fopen` ou `fread` no projeto. Não há ocorrências.

**Conceito para estudar:** arrays, `uint8_t`, leitura de arquivo binário (`fopen`, `fread`).

---

## 10. Stack Pointer ainda não representado

**O que é:** o `Registers` tem o campo `SP`, mas não existe nenhuma memória nem função de `push` e `pop` para usá-lo.

**Por que importa:** é o próximo passo planejado. Antes de testar `CALL` e `RET`, é preciso entender e implementar a pilha.

**Como verificar:** procure por `push` ou `pop` no código. Não há ocorrências.

**Conceito para estudar:** ponteiros, aritmética de endereço e a região da pilha na memória.

---

## 11. Estado pós-boot montado no `main`

**Arquivo:** `main.c`

**O que é:** como o emulador pula a boot ROM, o `main` coloca os registradores direto no estado em que ela deixaria o console: A=01, B=00, C=13, D=00, E=D8, H=01, L=4D, SP=FFFE, PC=0100 ([Pan Docs, Power Up Sequence](https://gbdev.io/pandocs/Power_Up_Sequence.html)). O F tem Z=1 e N=0; H e C ficam ligados se o checksum do cabeçalho (0x014D) for diferente de 0, e desligados se for 0. Por isso costuma dar 0xB0, mas não é fixo.

**Por que importa:** isso não corresponde a nenhuma peça física. No hardware, o reset só põe o PC do núcleo em 0x0000, e o decodificador mostra a boot ROM nesse endereço até alguém escrever em FF50. O atalho finge que a boot ROM já rodou e mistura núcleo, decodificador e cartucho num lugar só.

**Como verificar:** procure onde os valores pós-boot são escritos e veja que nenhum módulo de peça física é dono deles.

**Quando resolver:** na fase 2, junto com a decisão sobre a boot ROM. Provavelmente vai pedir separar o conceito de *device* como o MAME faz: cada peça com seu próprio reset (`device_reset`), e o "ligar o console" chamando o reset de cada uma.

**Conceito para estudar:** sequência de reset, boot ROM e o registrador FF50, e o ciclo de vida de um device no MAME.

---

## Ordem sugerida

1. Itens 1 e 3: macros e ordem de parâmetros (pequenos e concretos)
2. Item 4 e 5: fazer os testes e os avisos de fato servirem
3. Item 2: resolver a duplicação
4. Item 6 e 7: estado global e timing
5. Itens 8, 9 e 10: memória, cartucho e pilha
6. Só então `cpu.c`
