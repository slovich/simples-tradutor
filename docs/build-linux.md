# Build on Linux

This guide describes how to compile Simples Tradutor on Linux x86_64 using GCC or Clang.

For the published prebuilt Linux x86_64 package, see [Linux distribution](distribution-linux.md).

## 1. Requirements

- Linux x86_64;
- a C++ compiler with C++17 support;
- GCC/G++ or Clang/Clang++;
- terminal access to the repository root.

Check the installed compiler:

```bash
g++ --version
# or
clang++ --version
```

## 2. Required source files

```text
src/
├── Command.h
├── Interpretador.cpp
├── Interpretador.h
├── Parser.cpp
├── Parser.h
├── Scanner.cpp
├── Scanner.h
├── Token.h
└── main.cpp
```

## 3. Build with GCC

From the repository root:

```bash
mkdir -p build
g++ -std=c++17 -Wall -Wextra -Wconversion -Wshadow -pedantic -Isrc \
  src/main.cpp src/Parser.cpp src/Scanner.cpp src/Interpretador.cpp \
  -o build/simples-tradutor
```

## 4. Build with Clang

Alternatively:

```bash
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wconversion -Wshadow -pedantic -Isrc \
  src/main.cpp src/Parser.cpp src/Scanner.cpp src/Interpretador.cpp \
  -o build/simples-tradutor
```

The independent Stage 5 builds were performed on Linux x86_64 using GCC 14.2.0 and Clang 17.0.0, with C++17 and the warning flags shown above. The recorded builds completed without errors or warnings.

## 5. Release-style build

The Linux release executable was built on Ubuntu 24.04.5 LTS using GCC/G++ 13.3.0, C++17, Release optimization (`-O2 -DNDEBUG`) and the warning flags listed above.

A matching build command for the current source layout is:

```bash
mkdir -p build
g++ -std=c++17 -O2 -DNDEBUG -Wall -Wextra -Wconversion -Wshadow -pedantic -Isrc \
  src/main.cpp src/Parser.cpp src/Scanner.cpp src/Interpretador.cpp \
  -o build/simples-tradutor
```

This is a reproducible command aligned with the recorded compiler options and source files. The available record does not preserve the exact literal command used to produce the published executable.

## 6. Run

```bash
./build/simples-tradutor
```

The application presents an interactive menu for terminal input or file input. See the [User Guide](user-guide.md).

## 7. Compatibility notes

The distributed executable was built on Ubuntu 24.04.5 / GLIBC 2.39. The independent package evaluation was performed on Debian 13 / GLIBC 2.41.

The binary inspection identified `GLIBC_2.34` as the highest required symbol version. This inspection does not replace an execution test on a system running GLIBC 2.34. Do not infer tested compatibility with distributions or GLIBC versions that were not actually evaluated.
