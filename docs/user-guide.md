# User Guide

This guide explains how to run Simples Tradutor and provide source programs. To compile from source, see [Build on Windows](build-windows.md) or [Build on Linux](build-linux.md). To use a prebuilt release package, see [Windows distribution](distribution-windows.md) or [Linux distribution](distribution-linux.md).

## 1. Start the application

Run the executable produced by the build or included in the platform package. The application presents an interactive menu for entering a program through the terminal or reading it from a file. Choose the desired input mode and follow the prompts shown by the application.

The exact menu labels and option numbers are intentionally not reproduced here because they are not specified in the reviewed technical records.

## 2. Write a program

Every statement must end with a semicolon.

Assignment:

```text
let total = 10 + 5;
```

Print an expression:

```text
print total;
```

A program can contain multiple statements:

```text
let base = 12;
let height = 4;
let area = base * height;
print area;
print area / 2;
```

## 3. Identifiers and numbers

- Input numeric literals are non-negative integers, such as `0`, `7` and `123`.
- An identifier must begin with a lowercase letter.
- After the first character, uppercase letters, lowercase letters and digits are allowed.
- `let` and `print` are reserved words and are case-sensitive.
- Spaces, tabs and line breaks may separate tokens.

Valid identifier examples: `a`, `total`, `value2`, `resultFinal`.

## 4. Operators

| Operator | Operation |
|---|---|
| `+` | Addition |
| `-` | Subtraction |
| `*` | Multiplication |
| `/` | Division |

Multiplication and division have higher precedence than addition and subtraction. Operators at the same precedence level are evaluated from left to right.

```text
print 2 + 3 * 4;
print 20 / 5 * 2;
print 10 - 3 - 2;
```

Output:

```text
14
8
5
```

Parentheses are not part of the language grammar.

## 5. Read source code from a file

Create a text file, for example `program.txt`:

```text
let a = 10;
let b = 3;
print a + b;
print a / b;
```

Start the application, select the file-input mode and provide the path requested by the application. The path may be relative to the current working directory or absolute.

## 6. Output and errors

Values produced by `print` are displayed in statement order. Numeric formatting avoids unnecessary decimal places for integer values and uses a dot as the decimal separator.

Lexical and syntax errors prevent the entire program from executing. The Parser must successfully analyze the complete input before the Interpreter starts.

A runtime error stops the current program. Results printed before the error remain visible; subsequent statements are not executed.

The implementation handles conditions including:

- invalid characters;
- invalid syntax;
- references to variables without a defined value;
- division by zero;
- stack underflow;
- numeric literals that cannot be represented as finite `double` values;
- non-finite arithmetic results.

## 7. Language limitations

The language does not support decimal input literals, parentheses, unary operators, additional data types, conditionals, loops, functions or procedures. Input literals are non-negative integers, but arithmetic results may be fractional.

## 8. Complete example

Input:

```text
let a = 42 + 5;
let b = a - 10;
print a + b;
print 7 / 2;
```

Output:

```text
84
3.5
```
