# Lexical Analyzer in C

A C-based Lexical Analyzer that scans C source files, tokenizes code into keywords, identifiers, operators, and literals, and validates common syntax and number-format errors.

---

## Project Structure

* **`main.c`** — Handles command-line arguments, initializes the lexer, and prints formatted token output.
* **`lexer.h`** — Defines token types (`TokenType`), the `Token` structure, and function prototypes.
* **`lexer.c`** — Implements file scanning, tokenization logic, and error validation rules.
* **`test.txt`** — Sample input file containing C code to be analyzed.

---

## Features & Error Validations

The analyzer categorizes tokens into **Keyword**, **Identifier**, **Operator**, and **Literal**, while enforcing 8 lexical and syntax validation rules:

1. **Invalid Identifier Start:** Flags variables starting with digits (e.g., `int 2age;`).
2. **Binary Number Validation:** Validates `0b` / `0B` literals and flags invalid digits (e.g., `0b102`).
3. **Octal Number Validation:** Validates leading-zero octal literals and flags digits outside `0–7` (e.g., `089`).
4. **Hexadecimal Number Validation:** Validates `0x` / `0X` literals and flags non-hex characters (e.g., `0x1G`).
5. **Decimal Number Validation:** Flags numeric literals containing alphabetic characters (e.g., `123abc`).
6. **Curly Braces Matching:** Ensures all `{` and `}` braces are properly closed.
7. **Parentheses Matching:** Ensures all `(` and `)` parentheses are properly closed.
8. **Single-Line Square Brackets:** Ensures `[` and `]` brackets open and close on the same line.

---

## Compilation & Execution

### 1. Compile the Project
```bash
gcc *.c
```

### 2. Run the Analyzer
```bash
./a.out test.txt
```

---

## Sample Input & Output

### Input (`test.txt`)
```c
int main()
{
    printf("Hello World\n");
    return 0;
}
```

### Terminal Output
```text
Open   : test.txt : Success
Parsing : test.txt : Started

Keyword      : int
Identifier   : main
Operator     : (
Operator     : )
Operator     : {
Identifier   : printf
Operator     : (
Literal      : "Hello World\n"
Operator     : )
Operator     : ;
Keyword      : return
Literal      : 0
Operator     : ;
Operator     : }

Parsing : test.txt : Done
```
