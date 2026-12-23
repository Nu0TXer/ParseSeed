# ParseSeed

[English](README.md) | [简体中文](README.zh-CN.md)

A compact integer programming language with a Flex lexer, Bison parser, abstract syntax tree (AST), and tree-walking interpreter, written in C.

ParseSeed is designed to make the path from source text to tokens, syntax structure, and evaluation easy to explore. It uses a small C-like syntax and keeps the parsing and execution stages separate.

## Features

- Integer input, assignment, and output with `input`, `let`, and `print`
- Arithmetic expressions with `+`, `-`, `*`, and parentheses
- Variables and `//` single-line comments
- Token listing with source line numbers
- AST construction and indented tree display
- AST evaluation using a simple variable table
- Basic lexical, syntax, and runtime error reporting

## Requirements

- Linux (tested on Ubuntu x86-64)
- GCC or a compatible C11 compiler
- GNU Flex, GNU Bison, GNU Make

Install prerequisites on Ubuntu/Debian:

```bash
sudo apt update
sudo apt install -y build-essential flex bison make
```

## Build

```bash
make
```

The build generates `syntax.tab.c`, `syntax.tab.h`, and `lexical.yy.c`, then links them with the hand-written C sources into `parseseed`.

To remove generated files:

```bash
make clean
```

## Quick start

The `sample.pseed` program reads two integers, computes expressions, and prints the results:

```text
input x;
input y;
let result = x + y * 2;
print result;
print (x - y) * 3;
```

Inspect its tokens:

```bash
./parseseed --tokens sample.pseed
```

Display its AST:

```bash
./parseseed --ast sample.pseed
```

Interpret the program:

```bash
./parseseed --run sample.pseed
```

For reproducible input:

```bash
printf '4\n7\n' | ./parseseed --run sample.pseed
```

The two calculated outputs are `18` and `-9` (preceded by interactive input prompts).

## Language overview

```ebnf
program     = { statement } ;
statement   = "input", identifier, ";"
            | "let", identifier, "=", expression, ";"
            | "print", expression, ";" ;
expression  = term, { ("+" | "-"), term } ;
term        = primary, { "*", primary } ;
primary     = integer | identifier | "(", expression, ")" ;
```

Identifiers match `[A-Za-z_][A-Za-z0-9_]*`. Integer literals match `[0-9]+`. Multiplication binds more tightly than addition and subtraction; binary operators at the same precedence associate to the left. The language currently has no unary minus, division, or floating-point literals.

## How it works

1. **Lexer:** Flex turns source characters into tokens (`lexical.l`). The `--tokens` mode prints their categories, lexemes, and line numbers.
2. **Parser:** Bison reduces the token stream according to the grammar in `syntax.y`, invoking AST constructors as semantic actions.
3. **AST:** `node.h` and `node.c` define nodes for input, assignment, output, integer constants, variable references, and binary operations. Statement nodes are linked with `next`.
4. **Interpreter:** `ast_execute()` visits statements in order and recursively evaluates expressions. It uses a fixed-capacity variable table.

**Note:** `--run` interprets the AST; this project does not produce assembly or native machine code from `.pseed` files.

## Testing

```bash
bash tests/smoke.sh
```

The smoke tests cover token output, AST output, expression precedence, and failures for invalid syntax, unexpected characters, and undefined variables.

Run the samples individually:

```bash
./parseseed --run priority.pseed
./parseseed --ast invalid.pseed
./parseseed --tokens lexical_error.pseed
./parseseed --run undefined.pseed
```

The last three programs intentionally produce errors and exit with nonzero status.

## Repository layout

| File | Purpose |
| --- | --- |
| `lexical.l` | Flex token patterns and token listing |
| `syntax.y` | Bison grammar and AST semantic actions |
| `node.h`, `node.c` | AST nodes, evaluation, and memory management |
| `main.c` | CLI entry point and mode selection |
| `Makefile` | Builds the executable and generated analyzers |
| `*.pseed` | Example programs and negative tests |
| `tests/smoke.sh` | Reproducible CLI smoke tests |

## Current limitations

ParseSeed supports integer expressions and three statement forms only. The interpreter has a fixed capacity of 128 distinct variables. Numeric literal conversion and arithmetic do not fully check for integer range or overflow. The parser provides basic error messages but no sophisticated recovery.

## License

MIT. See [LICENSE](LICENSE).
