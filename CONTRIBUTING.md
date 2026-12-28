# Contributing to DriverSFDecomp

Start with a small, reviewable change. A corrected field offset, a reproducible compiler difference or a test for a verification tool is useful on its own.

## Before opening a pull request

1. Check the [progress report](progress/PROGRESS.md) and [matching notes](docs/REMATCH.md) for the subsystem you want to work on.
2. Identify the PC 1.04 address, file and build fingerprint when relevant. Describe what you observed, how to reproduce it and what remains uncertain. Use the evidence categories in [SCHEMA.md](SCHEMA.md).
3. Keep experimental builds in an ignored directory. Run the [offline checks](README.md#run-the-offline-checks) and report any skips. Keep source changes separate from bulk regeneration.
4. For a proposed match, give the compared span and compiler flags, identify any masked relocations and report the actual call targets you verified. Preserve the ABI, layout, warning, link and undefined-behavior checks. State explicitly if you could only test offline.

A byte comparison can pass even when a function calls the wrong target. A new match needs evidence for the changed function and affected callers. The [matching guide](docs/MATCHING.md) describes the reference workflow.

## What belongs in a contribution

Submit only material you have permission to share. Keep original game files, game assets, proprietary headers or SDKs, compiler binaries, raw disassembly, generated decompiler output, private captures, credentials and machine paths out of commits and issues. Use a minimal synthetic test case where possible. Check the [rights notice](NOTICE.md) before contributing.

Historical research notes describe individual experiments. If a note conflicts with current results, link the new evidence and explain the difference.
