# Reference environment

The [offline checks](../README.md#run-the-offline-checks) are the supported starting point. They work from a clean checkout. Live compilation requires additional inputs and a build host you control. The project does not provide a hosted compiler.

## Local inputs

| Path or variable | Purpose |
| --- | --- |
| `orig/Driver.exe` | Your own PC 1.04 executable with the large-address-aware flag. Check its SHA-256 against the [manifest](../builds/pc-1.04.json). |
| `work/aot/index.json` | Optional ahead-of-time analysis index used for original function sizes. |
| `work/exports/functions.jsonl` | Ghidra function export for tools that consult the index. |
| `GHIDRA_INSTALL_DIR`, `JAVA_HOME`, `DSF_GHIDRA_PROJECT` | Ghidra installation, JDK and project directory for the [headless runner](../ghidra/run-headless.ps1). The reference analysis used Ghidra 12.1.4 and JDK 21. |
| `DSF_BUILD_HOST` | Your SSH alias for live checks. The default alias is `dsf-build`. |

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\orig\Driver.exe
$env:DSF_BUILD_HOST = 'my-build-host'
```

The headless runner expects a pre-analyzed project named `DriverSF` containing `Driver.exe`. Use a working copy. Specify the repository directory as the first script argument when importing types. Historical preparation scripts refer to external research corpora and can rewrite data. They are unnecessary for the offline suite.

## Live build host

The [reference flags](../builds/compiler-flags.json) describe the x86 MSVC 2008 SP1 compiler, version 15.00.30729.01. Live checks expect a Linux host with noninteractive SSH, a Linux Python environment with Capstone and pefile under `/opt/dsf-re/venv`, and local compiler and linker wrappers at `/opt/dsf-re/bin/cl9.sh` and `/opt/dsf-re/bin/link9.sh`. The reference setup ran the Windows tools using wibo. The remote binary is read from `/opt/dsf-re/bin/Driver.exe`. These wrappers, toolchains and inputs are not included. Live runs send source and headers to your configured host.

Use [the matching guide](MATCHING.md) only once you have provisioned those dependencies. Do not change compiler flags to make a comparison pass.

## Evidence boundaries

The recorded compiler manifest, symbol evidence and two pinned Python measurement scripts are part of the original proof. Their historical host label and Ghidra cache locations are retained because their file hashes identify the capture. The public clients use `DSF_BUILD_HOST` and repository-relative inputs instead. No account, host address or private access is provided.

Dashboard validation reads the compact snapshots and checks their consistency against the current sources. Replaying the original raw compiler artifacts or regenerating all historical milestones requires material outside this public snapshot. Older notes may refer to those unavailable files. Read the [current results](../progress/PROGRESS.md) before interpreting historical measurements.
