# Lexical Analyser in C

## Overview
A Lexical Analyser implemented in C that reads a source file and identifies different tokens based on their types. It scans the input character by character and classifies tokens into categories, helping understand the first phase of a compiler.

## Features
- **Keyword Identification:** Identifies C language keywords.
- **Identifier Recognition:** Detects valid identifiers.
- **Numeric Constants:** Identifies integer constants.
- **Operator Detection:** Recognizes single-character and multi-character operators.
- **Comment Detection:** Identifies single-line and multi-line comments.
- **Preprocessor Directives:** Recognizes preprocessor statements.
- **String & Character Literals:** Identifies string literals and character constants.
- **Punctuation & Separators:** Recognizes parentheses, braces, brackets, commas, semicolons, and other separators.
- **Input Validation:** Validates command-line arguments and input file accessibility.

## Technologies Used
- C Programming
- File Handling
- Pointers and Arrays
- String Handling
- Standard C Library

## Project Structure
- `main.c` – Main function and program execution.
- `lexical.c` – Core lexical analysis and token identification logic.
- `lexical.h` – Function declarations and macros.

## Compilation
```bash
gcc -Wall -Wextra main.c lexical.c -o lexer
```

## Execution
```bash
./lexer input.txt
```

## Learning Outcomes
- Understanding how lexical analysis works.
- Working with file handling in C.
- Implementing character-by-character parsing.
- Understanding token classification.
- Applying string handling and standard library functions.

## Author
Developed as part of the Advanced Embedded Systems Training Program at Emertxe.
