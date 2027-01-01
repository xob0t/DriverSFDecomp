# Pass 518 factory and streaming storage

The ten globals below had verified address references but no definitions in the landed objects. Each address lies in the zero-filled portion of the PC 1.04 data section, from 0x00FE7400 to 0x01D760D8 exclusive. The section bounds come from the PE manifest. The global ledger supplies names, types and usage evidence. No executable bytes were changed.

| Global | PC address | Bytes | Verified sites |
| --- | --- | ---: | ---: |
| g_ControlRemapPageRowTables | 0x014474CC | 8 | 2 |
| g_ActiveErrorSink | 0x0144B860 | 4 | 5 |
| g_ObjectPoolTable_Storage | 0x01447764 | 0x888 | 2 |
| g_ObjectPoolTable | 0x01448BF8 | 4 | 8 |
| g_VehicleSpecAllocator | 0x0144BCFC | 4 | 2 |
| g_SpoolStaticBuffer | 0x0145A7D0 | 0x280000 | 1 |
| g_ActiveSpoolSlotOwner | 0x016DA7D0 | 4 | 6 |
| g_SpoolOverflowBuffer | 0x016DA7D4 | 4 | 5 |
| g_SpoolOverflowCapacity | 0x016DA7D8 | 4 | 3 |
| g_SpoolBufferCritSec | 0x016DA7DC | 0x18 | 8 |

The input factory owns the control row pointers and active sink. The chunk and pool unit owns the other eight definitions. The spool buffer has explicit 16-byte alignment. Its end coincides with the original owner slot. The compiled objects can order separate globals differently. Each reference uses its own symbol.

Both the isolated and live VC9 object inventories showed exactly one external data definition per name in a non-COMDAT BSS section. Each definition had sufficient space up to the next definition or section end. The spool buffer offset and section alignment both satisfy the 16-byte requirement. All 42 relocation sites kept their verified targets.

The diagnostic link lost exactly those ten unresolved names and gained none. The remaining 1,720 consist of 1,392 native names, 273 imports or library names and 55 synthetic names. The link is still incomplete. All 6,673 function matches and per-function relocation verdicts are unchanged from Pass 517. The quality audit rechecked the two unchanged pointer expressions in the chunk unit after its file digest changed.
