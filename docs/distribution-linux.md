# Linux Distribution — x86_64

## 1. Published release asset

The final v1.0.0 Linux archive is:

`simples-tradutor-linux-x86_64.tar.gz`

Download it from the [GitHub v1.0.0 release](https://github.com/slovich/simples-tradutor/releases/tag/v1.0.0).

The release communication identifies the archive contents as:
- the application executable;
- a `README`;
- `teste.txt`;
- `vazio.txt`.

The exact executable filename and internal layout should be taken from the downloaded archive and its bundled README; they are not inferred here.

## 2. Extract

From a terminal in the directory containing the downloaded archive:

```bash
tar -xzf simples-tradutor-linux-x86_64.tar.gz
```

List the extracted files and follow the bundled README to locate and run the executable.

## 3. Verify archive integrity

The release includes `MANIFEST-SHA256.txt`, which provides SHA-256 integrity values for both distribution archives.

Calculate the digest of the downloaded Linux archive:

```bash
sha256sum simples-tradutor-linux-x86_64.tar.gz
```

Compare the result with the Linux archive entry in the downloaded release manifest. Do not substitute a checksum from an earlier build or package.

## 4. Build environment

The Linux executable was produced in:
- Ubuntu 24.04.5 LTS;
- x86_64 architecture;
- GCC/G++ 13.3.0;
- GLIBC 2.39;
- C++17;
- Release configuration using `-O2 -DNDEBUG`;
- warning options `-Wall -Wextra -Wconversion -Wshadow -pedantic`.

The executable was identified as ELF64 PIE for x86-64 and dynamically linked.

## 5. Independent package evaluation

The Tester evaluated a Linux archive before the final packaging adjustment and reported 19 checks passed, 0 failed. The evaluated archive contained the executable and `README.md`.

The final release communication states that the Linux package was subsequently adjusted to include `teste.txt` and `vazio.txt`, matching the Windows package. No separate post-adjustment 19-check report is available in the reviewed materials. See [Testing and validation](testing-and-validation.md).

The independent evaluation environment was Debian GNU/Linux 13 (trixie), x86_64, kernel 6.18.64 and GLIBC 2.41. No missing dynamic dependencies were reported in that environment.

## 6. Compatibility limitations

Binary inspection identified `GLIBC_2.34` as the highest required symbol version. However:
- the independent execution evaluation was performed on GLIBC 2.41;
- no execution on GLIBC 2.34 was recorded;
- no independent Tester execution on the Ubuntu 24.04.5 / GLIBC 2.39 build environment was recorded;
- no validation on older distributions or other GLIBC versions was documented.

The available evidence therefore does not support a universal Linux compatibility guarantee. Use the published package only on a compatible x86_64 Linux environment and evaluate it in the target environment as appropriate.
