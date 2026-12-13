# Simples Tradutor

**Final release: [v1.0.0](https://github.com/slovich/simples-tradutor/releases/tag/v1.0.0)**

Simples Tradutor is an academic C++17 project developed for a Compilers course. It implements a small arithmetic language, analyzes source programs through a hand-written scanner and recursive-descent parser, and executes the resulting intermediate commands with a stack-based interpreter and a variable map.

The project was developed incrementally across five functional stages. Version **1.0.0** is the final published release.

## Project overview

- **Language:** C++17
- **Interface:** command-line application
- **Input modes:** terminal and source file
- **Main components:** Scanner, Parser, Command representation, Interpreter
- **External runtime dependencies:** none beyond the platform's standard C/C++ runtime libraries
- **Supported release targets:** Windows x64 and Linux x86_64
- **Release tag:** `v1.0.0`
- **Release commit:** `36297029f580d698c06f163458a9a68fe3a505d2`

## Features

The implemented language supports:

- non-negative integer literals;
- identifiers beginning with a lowercase letter;
- variable assignments using `let`;
- expression output using `print`;
- addition (`+`), subtraction (`-`), multiplication (`*`) and division (`/`);
- conventional operator precedence and left associativity;
- variables stored during one program execution;
- controlled lexical, syntax and runtime diagnostics.

Example:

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

The postfix command sequence is an internal representation and is not displayed during normal operation.

## Get the application

Download the published packages from the [Simples Tradutor 1.0.0 release](https://github.com/slovich/simples-tradutor/releases/tag/v1.0.0).

| Platform | Published asset |
|---|---|
| Windows x64 | `simples-tradutor_win_x86_x64.zip` |
| Linux x86_64 | `simples-tradutor-linux-x86_64.tar.gz` |
| Integrity manifest | `MANIFEST-SHA256.txt` |

Both distribution packages include the application executable, a `README`, `teste.txt` and `vazio.txt`. The files `teste.txt` and `vazio.txt` are listed as package contents only; this documentation does not assign them additional behavior or a guaranteed purpose.

The release manifest provides SHA-256 integrity values for both archives. See [Release history and package integrity](docs/release-history.md) before using a downloaded package.

## Documentation

| Document | Description |
|---|---|
| [User guide](docs/user-guide.md) | Running the application, entering source code and understanding results and errors. |
| [Build on Windows](docs/build-windows.md) | Requirements and GCC/MinGW build instructions. |
| [Build on Linux](docs/build-linux.md) | GCC and Clang build instructions. |
| [Windows distribution](docs/distribution-windows.md) | Downloading, checking and extracting the Windows release package. |
| [Linux distribution](docs/distribution-linux.md) | Downloading, checking and extracting the Linux release package, plus compatibility notes. |
| [Architecture](docs/architecture.md) | Processing pipeline, components and runtime model. |
| [Testing and validation](docs/testing-and-validation.md) | Recorded results from the five development stages and package validation. |
| [Release history](docs/release-history.md) | Official v1.0.0 release information, artifacts and package integrity guidance. |
| [AI-assisted development](docs/ai-assisted-development.md) | Disclosure of how AI tools supported the project. |

## Language overview

### Statements

```text
let identifier = expression;
print expression;
```

A program consists of one or more assignment and/or print statements. Each statement ends with a semicolon.

### Lexical rules

- **Integer literals:** `[0-9]+`.
- **Identifiers:** `[a-z][a-zA-Z0-9]*`.
- The first identifier character must be lowercase; subsequent characters may be uppercase or lowercase letters or digits.
- Reserved words are `let` and `print`, case-sensitive.
- Whitespace, tabs and line breaks are ignored by the scanner.

### Operators

| Precedence | Operators | Associativity |
|---|---|---|
| Higher | `*`, `/` | Left-to-right |
| Lower | `+`, `-` | Left-to-right |

Parentheses, unary operators and decimal input literals are not supported.

## Development status and validation

All five functional stages were completed. The recorded automated validation results are:

| Stage | Scope | Passed |
|---|---|---:|
| 1 | Initial arithmetic translator | 30/30 |
| 2 | Scanner and Parser integration | 64/64 |
| 3 | Identifiers and assignments | 84/84 |
| 4 | `print` statement | 97/97 |
| 5 | Interpreter, multiplication and division | 193/193 |

The Linux distribution package was independently validated with 19/19 checks in Debian 13 x86_64 / GLIBC 2.41. The published Linux archive was subsequently adjusted to include `teste.txt` and `vazio.txt`; no separate post-adjustment package-validation report was provided. See [Testing and validation](docs/testing-and-validation.md) for the exact scope and limitations.

## Limitations

The language does not implement decimal input literals, parentheses, unary operators, additional data types, conditionals, loops, functions or procedures.

Calculations use `double`, so division may produce fractional results even though source literals are integers. A runtime error stops the current program. Results printed before a runtime error remain visible; later instructions are not executed.

## Repository layout

```text
simples-tradutor/
├── README.md
├── src/
│   ├── Command.h
│   ├── Interpretador.cpp
│   ├── Interpretador.h
│   ├── Parser.cpp
│   ├── Parser.h
│   ├── Scanner.cpp
│   ├── Scanner.h
│   ├── Token.h
│   └── main.cpp
├── docs/
│   ├── architecture.md
│   ├── ai-assisted-development.md
│   ├── build-linux.md
│   ├── build-windows.md
│   ├── distribution-linux.md
│   ├── distribution-windows.md
│   ├── release-history.md
│   ├── testing-and-validation.md
│   └── user-guide.md
└── build/  # local build output; ignored by Git
```

The internal directories `docs/contexto/` and `docs/desenvolvimento/` are excluded from public version control according to the repository's `.gitignore` policy.

## Academic references

The project was based on the course materials *Definição Atividade.docx* and *Material Apoio.docx*, including the didactic exercise *Um simples tradutor*.

## License

No `LICENSE` file was present in the reviewed project materials. This README therefore does not declare a license for the source code.

---

Academic project developed for a Compilers course.
