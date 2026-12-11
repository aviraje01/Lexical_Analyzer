
# Lexical Analyzer in C

![Language](https://img.shields.io/badge/Language-C-blue)
![Compiler](https://img.shields.io/badge/Compiler-GCC-green)
![Domain](https://img.shields.io/badge/Domain-Compiler_Design-orange)
![Interface](https://img.shields.io/badge/Interface-CLI-purple)

## 📌 Project Overview

The Lexical Analyzer is a C programming project that implements the fundamental concepts of the lexical analysis phase of a compiler.

It reads a C source file, scans its contents character by character, identifies individual lexemes, and classifies them into their corresponding token categories.

The project demonstrates practical knowledge of string manipulation, file handling, pointers, modular programming, and compiler design fundamentals.

## 🎯 Objectives

- Understand the lexical analysis phase of a compiler.
- Identify and classify tokens from C source code.
- Implement character processing and pattern recognition.
- Develop a modular application using C programming.
- Understand source code processing and tokenization.

## ✨ Key Features

- Reads source code using file handling.
- Identifies supported C keywords.
- Recognizes identifiers and variable names.
- Detects operators and special symbols.
- Identifies numeric constants.
- Recognizes string and character literals.
- Skips whitespace and preprocessor lines.
- Displays lexemes and token types in a structured table.
- Supports command line arguments.
- Uses a modular programming approach.

## 🛠️ Technologies Used

| Technology | Purpose |
|---|---|
| C Programming | Core implementation |
| GCC Compiler | Compilation |
| File Handling | Reading source code |
| String Manipulation | Token identification |
| Pointers | Character and data processing |
| Command Line Arguments | Input file selection |
| Git and GitHub | Version control |

## 📂 Project Structure

```text
Lexical_Analyzer/
│
├── main.c          # Main program and input handling
├── lexer.c         # Token scanning and classification
├── lexer.h         # Function declarations
├── lexer           # Compiled executable
├── sample.txt      # Sample source code
├── document.txt    # Project documentation
└── README.md       # Project overview
```

## ⚙️ Working Principle

1. Accept the source file through command line arguments.
2. Open the source file in read mode.
3. Read the source code character by character.
4. Skip whitespace and preprocessor lines.
5. Identify individual lexemes.
6. Classify each lexeme into its corresponding token category.
7. Display the lexeme and token type.
8. Continue scanning until the end of the file.
9. Close the source file.

## 🔄 Project Workflow

```mermaid
flowchart TD
    A([Start]) --> B[Accept Source File]
    B --> C[Open Source File]
    C --> D{File Opened?}
    D -->|No| E[Display Error]
    E --> Z([End])
    D -->|Yes| F[Read Character]
    F --> G{End of File?}
    G -->|Yes| H[Close File]
    H --> Z
    G -->|No| I{Whitespace or Preprocessor Line?}
    I -->|Yes| F
    I -->|No| J[Identify Lexeme]
    J --> K[Classify Token]
    K --> L[Display Token]
    L --> F
```

## 📋 Token Classification

| Token Type | Examples |
|---|---|
| Keyword | int, char, float, return |
| Identifier | main, num, total |
| Operator | +, -, *, = |
| Numeric Constant | 10, 25, 100 |
| String Literal | "Hello World" |
| Character Literal | 'A', 'B' |
| Special Symbol | ;, (, ), {, } |

## 🚀 Installation and Execution

### Prerequisites

- GCC Compiler
- Linux or Windows with WSL
- Git (optional)

### Step 1: Clone the Repository

```bash
git clone https://github.com/aviraje01/Lexical_Analyzer.git
cd Lexical_Analyzer
```

### Step 2: Compile the Program

```bash
gcc main.c lexer.c -o lexer
```

### Step 3: Execute the Program

```bash
./lexer sample.txt
```

## 💻 Sample Input

```c
int main()
{
    int num = 10;
    return 0;
}
```

## 📊 Illustrative Output

```text
Lexeme          Token Type
--------------------------------
int             Keyword
main            Identifier
(               Special Symbol
)               Special Symbol
{               Special Symbol
int             Keyword
num             Identifier
=               Operator
10              Numeric Constant
;               Special Symbol
return          Keyword
0               Numeric Constant
;               Special Symbol
}               Special Symbol
```

## 📈 Applications

- Compiler development
- Source code analysis
- Syntax highlighting
- Programming language processing
- Static code analysis
