# Pass 451 | Road scoring and direct calls

The accepted batch contains 20 functions and 2,201 bytes. All 25 new relocation sites verified. Four previously unresolved references now have definitions at the observed addresses.

| Caller relocation | Definition | Target | Evidence |
| --- | --- | --- | --- |
| 0x007309E8 | StdCopyBackward_ParticleSound_Ext | 0x00845EE0 | Same translation unit |
| 0x0076C077 | BinkPlayer::SetEndFrame | 0x0084EB00 | Same translation unit |
| 0x007A3262 | NetBitStream::SkipReadBits | 0x004EC2B0 | Cross-unit |
| 0x00BAB82A | D3D9_MapPrimitiveType | 0x00BBC9D0 | Cross-unit |

The road and chase batch uses the supplied 000F0813 source. The ring scorer relies on the caller to set a positive result count within its ten-point capacity. The shared driving parameters retain their 0xD4 size. The sign-specific arccosine calculation and the spline target matrix copy come from 000F081E. The other spline helper, GetSegmentStartDist, would add a call to the unresolved GetSourceLane at 0x0090E330. It remains out of the accepted build. The primitive mapping and three other providers come from 000F081F and 000F0820.

The extra low UB finding records the primitive switch table. Registry warnings increased by eight to 2,626 with 1,367 errors. The ABI audit has 39 confirmed, nine safe and 978 uncertain findings. The full relocation verifier still exits 1 because of 546 existing failures. The comparison with pass 450 found no new failed or unproven observations. Private evidence is in `build/spike/integration451/trial02/` and `build/spike/integration451/`.
