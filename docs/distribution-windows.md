# Windows Distribution — x64

## 1. Published release asset

The final v1.0.0 Windows package is:

`simples-tradutor_win_x86_x64.zip`

Download it from the [GitHub v1.0.0 release](https://github.com/slovich/simples-tradutor/releases/tag/v1.0.0).

The release communication identifies the package contents as:
- the application executable;
- a `README`;
- `teste.txt`;
- `vazio.txt`.

The release target is Windows x64. The `x86_x64` text in the archive filename is preserved exactly as published and is not, by itself, a statement that a 32-bit Windows build is provided.

## 2. Extract the archive

In File Explorer, use **Extract All** on the downloaded ZIP archive. Alternatively, in PowerShell:

```powershell
Expand-Archive -Path .\simples-tradutor_win_x86_x64.zip -DestinationPath .\simples-tradutor
```

Open the extracted directory and follow the included README to locate and run the executable.

## 3. Verify archive integrity

The release includes `MANIFEST-SHA256.txt`, which provides SHA-256 integrity values for both distribution archives.

Calculate the digest of the downloaded Windows archive:

```powershell
Get-FileHash .\simples-tradutor_win_x86_x64.zip -Algorithm SHA256
```

Compare the result with the Windows archive entry in the downloaded release manifest. Do not substitute a checksum from another build or package.

## 4. Validation evidence and limitations

The Developer reported a supplementary Windows 11 build using GCC 13.1.0 and a functional smoke test with the program `let a=10; print a;`, which produced `10`.

The Tester did not independently compile the Stage 5 implementation on Windows. The available records therefore do not establish independent Windows homologation of the final release package.

The Developer's handoff also records a Microsoft Defender alert during a Windows execution, without conclusive identification. The available evidence does not establish that it was a false positive or that it was resolved. Do not disable security protection as a routine workaround.
