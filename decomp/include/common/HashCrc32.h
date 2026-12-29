#ifndef DSF_DECOMP_COMMON_HASHCRC32_H
#define DSF_DECOMP_COMMON_HASHCRC32_H

#include "common/dsf_integer_types.h"

extern uint32_t __cdecl Hash_ComputeCrc32(const uint8_t *data, uint32_t len, uint32_t crc);
extern uint32_t __cdecl Hash_ComputeCrc32DefaultSeed(const void *data, uint32_t length);

#endif // DSF_DECOMP_COMMON_HASHCRC32_H
