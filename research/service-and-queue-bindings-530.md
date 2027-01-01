# Pass 530 service and queue bindings

PC 1.04, private static analysis. The trial added 55 exact functions and 3,400 bytes. All 238 new relocation fields verified. Ten old calls changed from unproven to verified. The other old sites retained their status, and every old site retained its address, target and addend. Four symbol spellings changed at existing sites.

## Service directory and storage

The singleton initializes 507 four-byte slots. The new consumers share that measured directory with its initializer. The replay memory manager occupies slot 0x8C at +0x230, adjacent to the replay system at +0x22C. The logging query uses the host at +0x1C. The two stream halves start 0x40000 bytes apart and the independent scratch area starts at +0x80000. The four allocation flags follow the dynamic buffer pointer at +0xC6000.

At 0x004D1910 the caller supplies a hidden four-byte result and the slot index. At 0x0085D6A0 the first virtual entry receives zero for factory cleanup or one for ordinary deletion. The concrete main-flow wrappers call their individual cleanup routines on both paths. Look up the directory again after cleanup. At 0x00869E80 the slot stride is 24 bytes. Capacity minus active count gives availability. The existing caller passing 0x1F now uses the same signed pool ID as the other three units.

The object slots for the chunk reader at 0x01455FC0, shader parameter cache pointer at 0x019B6440 and raise handler at 0x01224910 lie in the zero-filled tail of the data section. The cache initializer stores a pointer at 0x00BADAC0 and the lookup reads it at 0x00BAA1FA. The streaming pointer freed by graphics shutdown is the same word at 0x019BBA74 used by the sync-mode and tick calls.

## Render queue

At 0x00BB6580 the holder constructor stores the auxiliary consumer at +4 and the manager at +0. It requests 0x130158 bytes for the manager. The teardown at 0x00BB6610 releases both separately. The eight-byte holder starts at 0x019B6434 and ends at the next recorded global at 0x019B643C. The direct load at 0x00BAAEA0 reads its first word. Passing the holder address in ECX at 0x00BB8262 and loading the manager through that address in 0x00BB6490 explain the two earlier declarations.

The range call at 0x00BB6507 receives the auxiliary pointer in ECX and two stack arguments. The entry at 0x00BC4C80 saves the receiver and returns with RET 8 at 0x00BC4DEC. The frame bank reset at 0x00BB4F80 calls 0x00BAEFD0 before reading the active bank at +0x840 and clearing the count at +0x2844. Keep the reset call out of line. The marker submission at 0x00BB6490 precedes a tail jump to an empty hook at 0x00BB6510.

## Shared allocator targets

Each callee already had a machine-matched body. Independent disassembly confirms the pool receiver in ECX, one source address on the stack, the free head at +0 and a payload copy to node +8. EAX returns the node and RET 4 pops the argument. The aliases identify compatible uses of the same address. They do not establish original source names or a particular linker folding mechanism.

| Target | Payload bytes | Node bytes | Caller operand addresses |
| --- | ---: | ---: | --- |
| 0x0083B170 | 12 | 20 | 0x0072ECF9, 0x007A194C, 0x007F2886 |
| 0x0073B4A0 | 8 | 16 | 0x00684FCF, 0x00772ED7 |
| 0x008CCAA0 | 16 | 24 | 0x00668595 |
| 0x007D7F60 | 20 | 28 | 0x00760FA7, 0x008F6AB9 |

The first group links the returned node against sentinels at +0x110, +0x32C and +0x1EC. These equal a 12-byte pool header followed by 13, 40 and 24 nodes respectively. The two-word records contain the felony attribute and pinned-road pairs. The four-word record is a prop model lookup entry. The five-word records carry an under-trailer arrow or a demo path pair. Their typed links and payload offsets agree with the corresponding copy widths.

## Limits

Four low-severity audit entries correspond to single RET instructions at 0x00543BF0, 0x00862780, 0x00BB57F0 and 0x00BB6510. Their callers and raw entry bytes were checked individually. No high or critical findings were added. The shared subtitle declaration describes only the observed prefix through +0x114A. The engine directory covers the measured 0x7EC initialization span and leaves the larger 0x800 view in the type ledger unresolved.

The replay event base constructor still emits only one of eleven table entries with the current declarations. Character pool links overlap a proposed occupant field. The pending resource arrays need separate capacity analysis. These candidates remain outside this pass. The private build still has 1,672 unresolved external names, so relocation checks do not establish a fully linked image.
