# Lexical Analyzer in C

A command line program that reads a C source file and prints its lexemes and token types. It recognizes a subset of C keywords, identifiers, operators, punctuation, and numeric, character, and string literals. It skips whitespace and preprocessor lines.

## Build and run

Use GCC from the project folder.

```sh
gcc main.c lexer.c -o lexer
./lexer sample.txt
```

Replace `sample.txt` with the path to your C source file. The output is a table with one row per token.

## Project files

| File | Purpose |
| --- | --- |
| `main.c` | Reads the input path and displays the token table |
| `lexer.c` and `lexer.h` | Implement token scanning and classification |
| `sample.txt` | Example C input |
| `document.txt` | Project notes and algorithm details |

Author: Aviraje Bhosale
