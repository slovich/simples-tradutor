# Release History and Package Integrity

## 1. Final release — Simples Tradutor 1.0.0

| Field | Value |
|---|---|
| Version | `1.0.0` |
| Git tag | `v1.0.0` |
| Release title | `Simples Tradutor 1.0.0` |
| Publication date | 13 December 2026 |
| Reference commit | `36297029f580d698c06f163458a9a68fe3a505d2` |
| Repository | [slovich/simples-tradutor](https://github.com/slovich/simples-tradutor) |
| GitHub release | [Simples Tradutor 1.0.0](https://github.com/slovich/simples-tradutor/releases/tag/v1.0.0) |
| Status | Final release published |

Version 1.0.0 is the official final release and the publication milestone following completion of the five functional development stages and preparation of the distribution packages.

## 2. Published assets

The release provides the following three project assets:

| Asset | Target / purpose |
|---|---|
| `simples-tradutor_win_x86_x64.zip` | Windows x64 distribution |
| `simples-tradutor-linux-x86_64.tar.gz` | Linux x86_64 distribution |
| `MANIFEST-SHA256.txt` | SHA-256 integrity values for both distribution archives |

GitHub may also display automatically generated source-code archives for the tag. Those are separate from the three project assets listed above.

The release communication states that both platform packages include:
- the application executable;
- a `README`;
- `teste.txt`;
- `vazio.txt`.

The two text files are recorded as package contents only. No additional function or behavior is assigned to them by this document.

## 3. Integrity verification

Download `MANIFEST-SHA256.txt` from the same release as the archive being checked.

On Linux, calculate the archive digest with:

```bash
sha256sum simples-tradutor-linux-x86_64.tar.gz
```

On Windows PowerShell, calculate it with:

```powershell
Get-FileHash .\simples-tradutor_win_x86_x64.zip -Algorithm SHA256
```

Compare the calculated digest with the corresponding entry in the downloaded manifest. The final published archive hashes are not duplicated in this document because the manifest is the release-provided source of truth and its contents were not part of the documentation source package reviewed for this update.

A SHA-256 value recorded for an earlier pre-release package must not be used to verify the final published archive.

## 4. Validation status and packaging chronology

The five functional development stages have recorded results of 30/30, 64/64, 84/84, 97/97 and 193/193 checks passed, respectively.

The Linux distribution archive evaluated by the Tester received 19/19 checks passed. That evaluated archive contained the executable and `README.md`.

Before publication, the Linux package was adjusted to include `teste.txt` and `vazio.txt`, matching the Windows package. The available records do not include a separate post-adjustment 19-check report for the final published Linux archive. The 19/19 result is therefore attributed to the earlier evaluated archive, not presented as a new homologation of the complete final release archive.

The Developer reported a supplementary Windows 11 build using GCC 13.1.0 and a functional smoke test. This is not an independent Windows homologation by the Tester.

## 5. Project completion

The publication of v1.0.0 marks the official final release of the project. The five planned functional stages and the documented Linux distribution activity were technically completed. The release establishes the published version and downloadable distribution artifacts.

This release record does not expand the language scope or add technical guarantees beyond the evidence recorded in the project reports.
