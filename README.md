# DriverSFDecomp

An unofficial matching decompilation and reverse-engineering project for **Driver: San Francisco, PC 1.04**. This research preview collects C++ code that compiles to matching x86 instructions, a map of the native engine, and tools for checking both. The project is incomplete and does not produce a playable game.

**[Explore the dashboard](https://xob0t.github.io/DriverSFDecomp/)** · [Read the progress report](progress/PROGRESS.md) · [Browse C++ sources](decomp/src/) · [Contribute](CONTRIBUTING.md)

## What matches today

The scope is the Reflections engine in the PC executable. The [code atlas](research/tu-atlas.md) separates its 18,242 functions from middleware, runtime libraries and compiler-generated code.

| Measurement | Verified snapshot |
| --- | ---: |
| Functions matching with relocation fields masked | 7,687 / 18,242 (42.14%) |
| Matching code spans | 594,197 / 4,117,174 bytes (14.43%) |
| Functions that also pass relocation verification | 7,464 (575,088 bytes) |
| C++ translation units compiled | 271 |
| Standalone headers compiled | 627 |
| Unresolved external names in the link probe | 1,645 |

**Why two match counts?** A compiler can emit the expected instructions but leave the linker to fill in an address. A call can therefore match while pointing to the wrong function. The stricter count includes only functions whose tracked relocations also check out. The link probe still fails. Naming a function or assigning it to a subsystem does not count as recovering its implementation.

## Explore the research

- [Symbols](symbols/) and [Lua bindings](bindings/lua.jsonl) connect addresses to names, evidence and confidence levels. The [schema](SCHEMA.md) explains the records.
- [C++ headers](decomp/include/) describe shared layouts. [Standalone C tests](tests/test_reconstructions.c) exercise individual behaviors without loading the game.
- [Verification checkpoints](research/shared-build-checkpoint.md) document accepted and rejected changes. The latest accepted snapshot is **pass 534**.
- [Ghidra scripts](ghidra/scripts/) and the [matching guide](docs/MATCHING.md) describe the analysis workflow.

## Run the offline checks

Use Windows PowerShell, 64-bit Python 3.12 or newer, Git and GCC with C11 support on your PATH. The release was checked with Python 3.14. No game files, SSH connection or commercial compiler are needed for these checks.

```powershell
git clone https://github.com/xob0t/DriverSFDecomp.git
Set-Location DriverSFDecomp
python -m venv .venv
$env:Path = "$PWD\.venv\Scripts;$env:Path"
python -m pip install -r requirements.txt
python tools/generate_dashboard.py --validate
.\tests\run_all.ps1
```

The dashboard command checks the saved evidence. The suite validates the research database, compiles the standalone C tests and runs the Python checks. Live-only tests are skipped. To reduce memory use, run ` .\tests\run_all.ps1 -PythonJobs 1 `.

## Live matching

Reproducing the original compiler run requires your own copy of the [identified executable](builds/pc-1.04.json), the matching VC9 toolchain and a separately configured build environment. See [environment setup](docs/ENVIRONMENT.md) for the inputs and limitations. The original game, assets, compiler and raw analysis archives are excluded.

The preview starts with a clean public history. Older commit IDs and local evidence references in research notes refer to the original analysis workspace. Historical reports record the results at the time they were written. Use the [current dashboard](progress/PROGRESS.md) for totals.

## Project status and rights

This is an independent community research project with no affiliation to Ubisoft. The work includes AI-assisted analysis and verification. Check the evidence for a specific claim before relying on it. See the [rights and attribution notice](NOTICE.md) and [contribution guide](CONTRIBUTING.md).
