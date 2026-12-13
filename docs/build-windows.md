# Build on Windows

This guide describes how to compile Simples Tradutor from source on Windows using GCC/MinGW. The project uses C++17 and does not require third-party libraries.

For the published prebuilt Windows x64 package, see [Windows distribution](distribution-windows.md).

## 1. Requirements

- Windows environment;
- GCC/MinGW with C++17 support;
- `g++` available on `PATH`;
- PowerShell;
- project source files under `src/`.

Check the compiler:

```powershell
g++ --version
```

The Developer recorded a supplementary build on Windows 11 using GCC 13.1.0. The Tester did not independently compile the Stage 5 implementation on Windows. The recorded Windows build is therefore a Developer verification, not an independent Windows homologation.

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

## 3. Compile

Open PowerShell in the repository root and run:

```powershell
New-Item -ItemType Directory -Force .\build
g++ -std=c++17 -Wall -Wextra -Wconversion -Wshadow -pedantic -I.\src .\src\main.cpp .\src\Parser.cpp .\src\Scanner.cpp .\src\Interpretador.cpp -o .\build\simples-tradutor.exe
```

The command creates `build/` if it does not exist and writes `simples-tradutor.exe` there.

## 4. Run

```powershell
.\build\simples-tradutor.exe
```

The application presents an interactive menu for terminal input or file input. See the [User Guide](user-guide.md) for language syntax and examples.

## 5. Evidence and limitations

The available project records document:
- a supplementary build on Windows 11 using GCC 13.1.0;
- a functional smoke test using `let a=10; print a;`, which produced `10`;
- no independent Windows compilation by the Tester during Stage 5 homologation.

The Developer's handoff also records a Microsoft Defender alert during a Windows execution, without a conclusive identification. The available evidence does not establish that it was a false positive or that it was resolved. Do not disable security protection as a routine workaround.
