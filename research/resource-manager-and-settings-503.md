# Pass 503 ? Resource manager, input tables and display settings

The focused gate verified 403 functions in seven translation units. The full gate matched 6,087 functions covering 491,380 bytes. The 30 new methods account for 293 bytes. All 30 have verified boundaries and no body relocations. Indexed code coverage stays at 11.5091%.

## Display settings

The 17 world marker methods take the renderer from Engine +0x768. The five float pairs span +0x18 through +0x28. The callers at 0x00662D1E and 0x00662DBE use AL for byte flags. The fade alpha at +0x64 and target buffer step count at +0x68 use full words. The unrelated flag at +0x6D remains opaque.

The 13 city lock methods use Engine +0x68C. At 0x00649F3D the caller takes a reference to the 32-bit level at +0x9F4 and reads one word through EAX. The C signature models the address as a pointer. The C++ reference versus C pointer spelling remains an uncertain ABI finding. The binding at 0x00649D40 reads and writes the minimum Zap camera velocity multiplier at +0xA70. The call at 0x0064A14F passes a single float for stripe height. The setter writes +0xA5C and pops four bytes.

The 29 missing symbol records include direct call addresses and the native instructions. The existing stripe-height entry now describes its native receiver and stack argument.

## Data and linkage

The seven read-only tables at 0x00DE0128 through 0x00DE0857 contain 230 eight-byte entries. Their token strings, device codes and glyphs are in native order. All 29 table references verify. The linked string addresses depend on string pooling.

The manager at 0x01732BF0 occupies 0x27E098 bytes of zero-initialized storage. Its initializer at 0x00BAE930 writes the free-list head at +0x27E094. The next global, g_FrameArenaOverride, begins at 0x019B0C88. The shared declaration replaces conflicting renderer and UI definitions. Both existing UnregisterRef overloads remain external. Explicit void pointer conversions preserve the original caller bindings. The nested hash map and release list have independent field records and layout checks.

The linker resolves nine additional names and 12 file/name pairs. All 24 references to the shared manager verify. There are still 1,794 unresolved names, including 22 mismatched names at matched addresses. A trial that used the embedded pending arrays directly exposed six unchecked indexing findings. It remains in scratch pending capacity evidence.

The paired reports, native input records, manager initializer, direct calls and boundary evidence are under `build/spike/integration503/`. The accepted build is `trial06`. The live and isolated checks agree.
