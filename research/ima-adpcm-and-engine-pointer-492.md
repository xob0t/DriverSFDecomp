# Pass 492 ? IMA ADPCM decoders and shared engine pointer

The PC 1.04 landing gate matched all 341 functions in the focused build and all 5,623 functions in the full build. This adds 35,511 native bytes across 91 separately compiled instances of two routines. Coverage is 30.8245% of 18,242 functions and 476,705 of 4,117,174 bytes (11.5785%).

## Decoder evidence

The 43 block decoders start with index 1 and use the incoming index byte to skip input. The 48 stream decoders start at the stored index and keep the byte offset and nibble phase across calls. Both consume the high nibble first. The filter updates ten interior samples in place over five passes. For streams it runs only at the initial offset. Callers must supply at least twelve output samples when filtering, and a valid incoming table index for streaming.

VC9 needs the counted input skip, block phase initialized before predictor, and a signed 16-bit previous sample. The contiguous sizes of 357 and 420 include 20 and 10 bytes of internal alignment respectively. The remote boundary check measured every instance. All 273 table references and 91 references to the float 0.5 verified.

Each of 48 table pairs has its own address. Repeated imported names now carry an address suffix and retain the old spelling as an alias. The arrays are writable in the image. Const definitions incorrectly selected .rdata and allowed VC9 to fold the initial step load in 20 block instances. The definitions live in the audio subsystem unit and the decoders take read-only pointers. The saved COFF objects in both builds contain all 20,160 bytes of the 96 arrays in .data, identical to the original image.

## Engine storage and remaining issues

The core engine unit now defines the initially null Engine pointer at 0x00FE7228. All 737 references across 21 units using class Engine verified at that address. The seven units using the alternate singleton name now share g_Engine. Other directory types and the struct Engine spelling remain separate pending layout review.

The compiler accepted 529 headers and 176 units with nine existing warnings and no duplicate definitions. Unresolved names fell from 1,841 to 1,839 and file/name pairs from 2,578 to 2,557. Linking still fails and 24 matched-address mismatches remain.

The verifier covers 5,101 functions and 426,452 bytes. Of 15,445 sites, 14,136 verify, 1,010 are unproven and 299 fail. The failures remain 264 function pointers, 32 vtable entries and three calls. Raw function counts are 311 unproven and 211 failed. The dashboard classifies 291 as unproven and 231 as failed.

There are 29 confirmed and 1,127 uncertain ABI findings, 1,238 type errors and 2,681 type warnings. The UB audit reports 83 medium and 292 low findings, with none higher. All 385 size checks, 172 steering rows, 18 pointer reviews and 105 optional live tests passed. The paired evidence is in build/spike/integration492/trial03/ and the live evidence in build/spike/integration492/.
