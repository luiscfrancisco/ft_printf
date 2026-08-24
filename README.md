*This project has been created as part of the 42 curriculum by lufranci.*

# ft_printf

## Descrição

O projeto `ft_printf` consiste em recriar a função `printf()` da biblioteca padrão da linguagem C.

O principal objetivo deste projeto é compreender o funcionamento das **funções variádicas em C**, permitindo que uma função receba um número variável de argumentos.

Durante o desenvolvimento do projeto são trabalhados conceitos como:

- funções variádicas;
- utilização de `va_list`;
- utilização de `va_start`;
- utilização de `va_arg`;
- utilização de `va_end`;
- manipulação de strings;
- conversão de números;
- representação hexadecimal;
- utilização da função `write()`;
- organização modular do código.

A função principal implementada possui o seguinte protótipo:

```c
int	ft_printf(const char *format, ...);
```

O projeto implementa as conversões obrigatórias:

- `%c` — imprime um caractere;
- `%s` — imprime uma string;
- `%p` — imprime um ponteiro em hexadecimal;
- `%d` — imprime um número decimal;
- `%i` — imprime um inteiro em base decimal;
- `%u` — imprime um número decimal sem sinal;
- `%x` — imprime um número hexadecimal em letras minúsculas;
- `%X` — imprime um número hexadecimal em letras maiúsculas;
- `%%` — imprime o caractere `%`.

O objetivo não é reproduzir o sistema interno de bufferização da função `printf()` original, mas implementar o comportamento exigido pelo projeto.

---

## Funcionalidades

A implementação suporta as seguintes conversões:

| Conversão | Função |
|-----------|--------|
| `%c` | Imprime um único caractere |
| `%s` | Imprime uma string |
| `%p` | Imprime um endereço de memória em hexadecimal |
| `%d` | Imprime um número decimal |
| `%i` | Imprime um inteiro |
| `%u` | Imprime um número decimal sem sinal |
| `%x` | Imprime um número hexadecimal em minúsculas |
| `%X` | Imprime um número hexadecimal em maiúsculas |
| `%%` | Imprime o caractere `%` |

A função `ft_printf()` também deve devolver o número de caracteres efetivamente impressos.

---

## Estrutura do Projeto

```text
ft_printf/
├── Makefile
├── ft_printf.h
├── ft_printf.c
├── ft_putchar_fd.c
├── ft_putstr_fd.c
├── ft_putnbr_fd.c
├── ft_print_hex.c
└── ft_print_ptr.c
```

### `ft_printf.c`

Contém a função principal `ft_printf()`.

É responsável por percorrer a string de formato, identificar os caracteres `%` e determinar qual conversão deve ser executada.

### `ft_printf.h`

Contém os protótipos das funções utilizadas no projeto e os headers necessários.

### `ft_putchar_fd.c`

Contém a função responsável por imprimir um único caractere através de `write()`.

### `ft_putstr_fd.c`

Percorre uma string e imprime os seus caracteres.

### `ft_putnbr_fd.c`

Responsável por imprimir números inteiros em base decimal.

A função trata números positivos e negativos e utiliza recursividade para imprimir os algarismos na ordem correta.

### `ft_print_hex.c`

Responsável pela conversão e impressão de números em hexadecimal para as conversões `%x` e `%X`.

### `ft_print_ptr.c`

Responsável pela conversão e impressão de endereços de memória para a conversão `%p`.

---

# Instruções

## Compilação

Para compilar o projeto, execute:

```bash
make
```

O `Makefile` irá compilar os ficheiros `.c` e criar a biblioteca:

```text
libftprintf.a
```

O projeto deve ser compilado com:

```text
-Wall -Wextra -Werror
```

---

## Limpeza dos ficheiros objeto

Para remover os ficheiros `.o`:

```bash
make clean
```

---

## Remover todos os ficheiros gerados

Para remover os ficheiros objeto e a biblioteca:

```bash
make fclean
```

---

## Recompilar o projeto

Para limpar e recompilar:

```bash
make re
```

---

## Utilização

Para utilizar a biblioteca num programa, deve-se incluir o header:

```c
#include "ft_printf.h"
```

Depois, o programa pode ser compilado juntamente com a biblioteca:

```bash
cc main.c -L. -lftprintf
```

Exemplo:

```c
#include "ft_printf.h"

int	main(void)
{
	ft_printf("Olá %s!\n", "42");
	ft_printf("Número: %d\n", 42);
	ft_printf("Hexadecimal: %x\n", 255);
	return (0);
}
```

---

# Algoritmo e Estrutura de Dados

## Análise da string de formato

A função `ft_printf()` percorre a string de formato um caractere de cada vez.

Quando encontra um caractere normal, ele é impresso diretamente.

Quando encontra `%`, o próximo caractere é analisado para determinar qual conversão deve ser utilizada.

O processo pode ser representado da seguinte forma:

```text
                 String de formato
                        |
                        v
                 Ler um caractere
                        |
                 É um '%'?
                   /       \
                 NÃO        SIM
                 |           |
                 v           v
             imprimir    ler conversão
             caractere        |
                         +----+----+----+
                         |    |    |    |
                        %c   %s   %d   %x ...
```

Esta abordagem permite separar a análise do formato da implementação de cada conversão.

## Funções variádicas

Como `ft_printf()` pode receber diferentes quantidades de argumentos, utilizamos as funcionalidades fornecidas por:

```c
#include <stdarg.h>
```

As principais ferramentas utilizadas são:

```c
va_list
va_start
va_arg
va_end
```

### `va_list`

É utilizada para armazenar o estado necessário para percorrer os argumentos variáveis.

### `va_start`

Inicializa a lista de argumentos.

### `va_arg`

Obtém o próximo argumento com o tipo especificado.

Por exemplo:

```c
va_arg(args, int)
```

obtém um argumento do tipo `int`.

### `va_end`

Finaliza a utilização da lista de argumentos.

---

## Conversão de números decimais

Para imprimir números decimais, utilizamos operações matemáticas.

Para obter o último algarismo de um número:

```text
n % 10
```

Por exemplo:

```text
1234 % 10 = 4
```

Para remover o último algarismo:

```text
n / 10
```

Por exemplo:

```text
1234 / 10 = 123
```

A função `ft_putnbr_fd()` utiliza recursividade.

Para o número:

```text
1234
```

as chamadas são:

```text
1234
 ↓
123
 ↓
12
 ↓
1
```

Depois, durante o retorno da recursividade, os algarismos são impressos:

```text
1 → 2 → 3 → 4
```

produzindo:

```text
1234
```

Para números negativos, o sinal `-` é impresso separadamente.

A função utiliza uma variável `long` internamente para permitir o tratamento correto de valores como:

```text
-2147483648
```

---

## Conversão hexadecimal

O sistema hexadecimal utiliza a base 16.

Os algarismos disponíveis são:

```text
0123456789abcdef
```

para `%x`, e:

```text
0123456789ABCDEF
```

para `%X`.

A conversão utiliza divisão e resto por 16.

Por exemplo:

```text
255 / 16 = 15
255 % 16 = 15
```

O valor `15` corresponde a:

```text
f
```

em hexadecimal minúsculo, ou:

```text
F
```

em hexadecimal maiúsculo.

---

## Conversão de ponteiros

A conversão `%p` recebe um endereço de memória.

Esse endereço é tratado como um valor que deve ser apresentado em hexadecimal.

A função responsável pela conversão de ponteiros separa essa responsabilidade da função principal, mantendo o código modular.

---

## Estrutura de dados

Este projeto não necessita de estruturas de dados complexas.

As principais estruturas utilizadas são:

- a string de formato;
- `va_list` para os argumentos variáveis;
- variáveis inteiras para contadores;
- ponteiros para strings e endereços de memória.

A escolha de dividir o projeto em várias funções pequenas permite que cada função tenha uma responsabilidade específica.

Por exemplo:

```text
ft_printf()
    |
    +---- %c ----> ft_putchar_fd()
    |
    +---- %s ----> ft_putstr_fd()
    |
    +---- %d/%i -> ft_putnbr_fd()
    |
    +---- %x/%X -> ft_print_hex()
    |
    +---- %p ----> ft_print_ptr()
```

Esta organização torna o código mais simples de compreender, testar e corrigir.

---

# Valor de Retorno

A função `ft_printf()` deve devolver o número de caracteres impressos.

Por exemplo:

```c
ft_printf("Hello");
```

imprime:

```text
Hello
```

e deve devolver:

```text
5
```

O contador é atualizado durante o processamento da string e das diferentes conversões.

---

# Testes

Durante o desenvolvimento, a implementação deve ser comparada com a função original `printf()`.

Exemplo:

```c
#include <stdio.h>
#include "ft_printf.h"

int	main(void)
{
	printf("Caractere: %c\n", 'A');
	ft_printf("Caractere: %c\n", 'A');

	printf("String: %s\n", "Hello");
	ft_printf("String: %s\n", "Hello");

	printf("Decimal: %d\n", -42);
	ft_printf("Decimal: %d\n", -42);

	printf("Inteiro: %i\n", 42);
	ft_printf("Inteiro: %i\n", 42);

	printf("Unsigned: %u\n", 42);
	ft_printf("Unsigned: %u\n", 42);

	printf("Hexadecimal: %x\n", 255);
	ft_printf("Hexadecimal: %x\n", 255);

	printf("HEX: %X\n", 255);
	ft_printf("HEX: %X\n", 255);

	printf("Percentagem: %%\n");
	ft_printf("Percentagem: %%\n");
}
```

Também devem ser testados casos importantes como:

- `0`;
- números positivos;
- números negativos;
- `INT_MAX`;
- `INT_MIN`;
- strings vazias;
- ponteiros;
- valores hexadecimais;
- várias conversões na mesma string.

Além de verificar a saída, deve-se verificar se o valor devolvido por `ft_printf()` corresponde ao número de caracteres impressos.

---

# Recursos

Durante o desenvolvimento do projeto foram utilizados recursos relacionados com:

- documentação da linguagem C;
- documentação da função `printf()`;
- documentação de `write()`;
- documentação de `stdarg.h`;
- documentação sobre funções variádicas;
- documentação sobre representação hexadecimal;
- subject oficial do projeto `ft_printf` da 42.

## Utilização de Inteligência Artificial

A Inteligência Artificial foi utilizada como ferramenta de apoio ao estudo e desenvolvimento do projeto.

Foi utilizada principalmente para:

- compreender conceitos da linguagem C;
- compreender funções variádicas;
- estudar `va_list`, `va_start`, `va_arg` e `va_end`;
- compreender ponteiros e tipos de dados;
- analisar erros de compilação;
- compreender algoritmos de conversão decimal e hexadecimal;
- criar e analisar casos de teste;
- esclarecer dúvidas sobre a implementação das funções;
- organizar e documentar o projeto.

A IA foi utilizada como apoio ao processo de aprendizagem. O código foi escrito, compilado e testado durante o desenvolvimento, procurando compreender o funcionamento de cada parte da implementação.

---

# Conclusão

O projeto `ft_printf` permite aprofundar conhecimentos fundamentais da linguagem C, principalmente no que diz respeito a funções variádicas, manipulação de strings, ponteiros, conversão de números, representação hexadecimal e organização modular de código.

A implementação foi dividida em funções com responsabilidades específicas, permitindo que cada tipo de conversão seja tratado de forma independente e facilitando a compreensão, manutenção e realização dos testes.
