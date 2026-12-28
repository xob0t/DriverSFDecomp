# Working on this research snapshot

Read [CONTRIBUTING.md](CONTRIBUTING.md) first. The target is the PC 1.04 fingerprint in [the build manifest](builds/pc-1.04.json).

* Keep each experimental build in a separate ignored directory under `build/spike/`. Do not run live compiler or Ghidra operations unless the owner has configured their own environment.
* Give concurrent workers separate tasks. Review changes together before editing shared declarations or updating accepted results.
* Keep matches with unknown relocation targets distinct from verified matches. Preserve strict ABI, linker, warning, layout and undefined-behavior checks.
* Keep proprietary build inputs, scratch work and generated captures outside Git. Use the documented offline suite for proposals that do not need the original binary.
