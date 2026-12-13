# Testing and Validation

This document consolidates results recorded in the project reports. The figures below are reported results; no new test execution was performed while preparing this documentation update.

## 1. Results by development stage

| Stage | Scope | Passed | Failed |
|---|---|---:|---:|
| 1 | Initial arithmetic translator | 30 | 0 |
| 2 | Scanner and Parser integration | 64 | 0 |
| 3 | Identifiers and assignments | 84 | 0 |
| 4 | `print` statement | 97 | 0 |
| 5 | Interpreter, multiplication and division | 193 | 0 |

The five stages were recorded as technically completed and validated according to their respective reports.

## 2. Stage 5 independent validation

The Tester independently compiled the application and test harnesses on Linux x86_64 using:
- GCC 14.2.0;
- Clang 17.0.0;
- C++17;
- `-Wall -Wextra -Wconversion -Wshadow -pedantic`.

Both builds completed without errors or warnings. SHA-256 integrity checks were performed for the nine source files.

The 193 checks covered valid programs and outputs, lexical and syntax errors, file input, atomicity when lexical or syntax errors occur, runtime-error behavior, numeric edge cases, direct Scanner/Parser/Interpreter tests, diagnostics and the command-line interface.

The Tester did not independently compile the Stage 5 implementation on Windows. A later Windows 11 build using GCC 13.1.0 and a functional smoke test were reported by the Developer and must be treated as supplementary Developer verification, not independent Windows homologation.

## 3. Linux package validation

The Tester independently evaluated a Linux x86_64 distribution archive and reported **19 checks passed, 0 failed**.

The evaluated archive at that time contained the executable and `README.md`. The evaluation environment was Debian GNU/Linux 13 (trixie), x86_64, kernel 6.18.64 and GLIBC 2.41.

The checks included:
- archive integrity and structure;
- executable permission;
- ELF64 format and x86-64 architecture;
- dynamic dependency resolution;
- absence of RPATH/RUNPATH;
- terminal and file-based execution;
- arithmetic operations, precedence and associativity;
- lexical, syntax and runtime error handling;
- execution from a directory separate from the build environment.

## 4. Difference between the homologated archive and published release package

Before publication, the Linux distribution archive was adjusted to include `teste.txt` and `vazio.txt`, matching the files included in the Windows package.

The available records do not contain a separate 19-check validation report for this adjusted final Linux archive. Therefore, the 19/19 result is attributed to the archive evaluated by the Tester before that packaging adjustment. It must not be presented as a post-adjustment validation of the complete published archive.

The release communication states that both published archives include the executable, a `README`, `teste.txt` and `vazio.txt`. This documents package contents but does not establish additional behavior for the two text files.

## 5. Platform and compatibility limitations

- Stage 5 independent compilation and testing were performed on Linux x86_64.
- No independent Windows compilation was performed by the Tester for Stage 5.
- The Developer reported a supplementary Windows 11 build with GCC 13.1.0 and a functional smoke test.
- The Linux release executable was built on Ubuntu 24.04.5 / GLIBC 2.39.
- The Linux package was independently evaluated on Debian 13 / GLIBC 2.41.
- Binary inspection identified `GLIBC_2.34` as the highest required symbol version, but no execution test on GLIBC 2.34 was recorded.
- No independent evaluation on a different physical x86_64 machine was recorded.
- The Tester did not dynamically test numeric formatting under an alternative decimal locale.
- Earlier-stage regression was tested against the integrated implementation; each historical stage was not separately rebuilt.

The Developer's handoff also records a Microsoft Defender alert during a Windows execution, without conclusive identification. The available evidence does not establish that it was a false positive or that it was resolved.

## 6. Interpretation

The recorded results support the completion of the five functional stages and the independent validation of the Linux package version actually evaluated. They do not establish universal compatibility across Windows environments, Linux distributions, hardware platforms or GLIBC versions.

The final release record and downloadable artifacts are described in [Release history](release-history.md).
