#ifndef D3D9_STATE_AND_DISPLAY_MODES_H
#define D3D9_STATE_AND_DISPLAY_MODES_H

#include "common/dsf_base.h"
#include "render/GraphicsResourceMgr.h"
#include "render/D3D9Interfaces.h"
#include <stddef.h>

// ============================================================================
// Display Mode List & Vector Helpers (0x00BC07B0, 0x00BC1020, 0x00BC1320)
// ============================================================================

struct DisplayModeEntry {
    uint32_t width;  // +0x00
    uint32_t height; // +0x04
};

struct DisplayModeList {
    void             *iterProxy;          // +0x00
    uint8_t           pad_04[0x08];       // +0x04..+0x0B
    DisplayModeEntry *entriesBegin;       // +0x0C
    DisplayModeEntry *entriesEnd;         // +0x10
    DisplayModeEntry *entriesCapacityEnd; // +0x14
    uint8_t           isPopulated;        // +0x18
    uint8_t           pad_19[3];          // +0x19..+0x1B

    int32_t GetModeCount(int32_t *out_count);
    DisplayModeEntry *UninitializedCopy(
        const DisplayModeEntry *src_first,
        const DisplayModeEntry *src_last,
        DisplayModeEntry *dest);
};

void __cdecl DisplayModeVec_FillRange(
    DisplayModeEntry *first,
    DisplayModeEntry *last,
    const DisplayModeEntry *val);

#include "render/D3D9StateCaches.h"

// ============================================================================
// Transform Matrix Pool, Shader Metadata, Resource Handle (0x00BC2960, 0x00BC2980, 0x00BC3750)
// ============================================================================

struct TransformMatrixPool {
    uint32_t pad_00;
    uint32_t pad_04;
    Mat44f  *entries; // +0x08

    Mat44f *GetEntry(uint32_t packed_handle) const;
};

struct ShaderParamDesc64 {
    uint8_t  pad_00[0x10];
    uint32_t kind;          // +0x10
    uint8_t  pad_14[0x2C];
};

struct ShaderParamHeader {
    uint32_t pad_00;
    uint32_t pad_04;
    int32_t  count; // +0x08
};

int32_t __stdcall ShaderMetadata_CountTextureParams(
    const ShaderParamDesc64 *params,
    const ShaderParamHeader *hdr);

// ResourceHandlePtr consolidated from render/GraphicsResourceMgr.h

ResourceHandlePtr __cdecl ResourceHandle_ValidatePointer(const uint64_t *handle_pair);

// ============================================================================
// D3D9 Device SubState (0x00BC4150)
// NOTE: D3D9Effect / D3D9EffectSamplerMap (0x00BC4820, 0x00BC4850) HELD -
//       disputed node layout (binary uses 16x 0x14-byte nodes vs header 20x 0x10)
//       and flattened symbols/fields.jsonl representation (+0xC / +0x158).
// ============================================================================

struct D3D9DeviceSubState {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t field_10;
    uint32_t field_14;
    uint32_t field_18;
    uint32_t field_1c;
    uint32_t field_20;
    uint32_t field_24;
    uint32_t field_28;
    uint32_t field_2c;
    uint32_t field_30;
    uint32_t field_34;

    D3D9DeviceSubState();
};

// ============================================================================
// D3D9 Adapter Info & DisplayMode/Format Vector Helpers (0x00BC5A40..0x00BC5F90)
// ============================================================================

struct D3DDisplayMode {
    uint32_t width;        // +0x00
    uint32_t height;       // +0x04
    uint32_t refresh_rate; // +0x08
    uint32_t format;       // +0x0C
};

struct D3D9AdapterInfo {
    void           *pD3D9;                       // +0x000
    uint32_t        adapterOrdinal;              // +0x004
    uint8_t         initialized;                 // +0x008
    uint8_t         pad_09[0x03];                // +0x009..+0x00B
    uint8_t         identifier[0x44C];           // +0x00C..+0x457
    uint8_t         pad_458[0x0C];               // +0x458..+0x463
    D3DDisplayMode *modes_first;                 // +0x464
    D3DDisplayMode *modes_last;                  // +0x468
    uint8_t         pad_46c[0x04];               // +0x46C..+0x46F
    uint8_t         supportedFormatsVec[0x18];   // +0x470..+0x487

    uint32_t GetModeCount(int32_t *out_count);
    int32_t GetIdentifier(void *out_ident);
    uint32_t GetDescription(const char **out_desc);
    int32_t GetDisplayMode(uint32_t index, D3DDisplayMode *out_mode);
};

struct D3D9AdapterManager {
    uint8_t initialized;
    uint8_t pad_01[3];
    IDirect3D9Stub *pD3D9;
    D3D9AdapterInfo *adapters;
    uint32_t adapterCount;
    uint32_t GetAdapterCount(uint32_t *out_count);
    int32_t GetAdapterIdentifier(const uint32_t *adapter_idx, void *out_ident);
    uint32_t GetAdapterDescription(const uint32_t *adapter_idx, const char **out_desc);
    int32_t GetAdapterDisplayMode(const uint32_t *adapter_idx, const uint32_t *mode_idx, D3DDisplayMode *out_mode);
};
DSF_LAYOUT_ASSERT(offsetof(D3D9AdapterInfo, identifier) == 0x0C, D3D9AdapterInfo_identifier);
DSF_LAYOUT_ASSERT(sizeof(D3D9AdapterInfo) == 0x488, D3D9AdapterInfo_size);
DSF_LAYOUT_ASSERT(offsetof(D3D9AdapterManager, adapterCount) == 0x0C, D3D9AdapterManager_count);

D3DDisplayMode * __cdecl D3DDisplayModeVec_CopyForward(
    const D3DDisplayMode *first,
    const D3DDisplayMode *last,
    D3DDisplayMode *dest);

D3DDisplayMode * __cdecl D3DDisplayModeVec_CopyBackward(
    const D3DDisplayMode *first,
    const D3DDisplayMode *last,
    D3DDisplayMode *dest_end);

D3DDisplayMode * __cdecl D3DDisplayModeVec_UninitializedCopy(
    const D3DDisplayMode *first,
    const D3DDisplayMode *last,
    D3DDisplayMode *dest);

void __cdecl D3DDisplayModeVec_FillRange(
    D3DDisplayMode *first,
    D3DDisplayMode *last,
    const D3DDisplayMode *val);

void __cdecl D3DDisplayModeVec_UninitializedFillN(
    D3DDisplayMode *dest,
    uint32_t count,
    const D3DDisplayMode *val);

uint32_t * __cdecl D3DFormatVec_CopyBackward(
    const uint32_t *first,
    const uint32_t *last,
    uint32_t *dest_end);

// Layout assertions
DSF_LAYOUT_ASSERT(sizeof(DisplayModeEntry) == 0x08, DisplayModeEntry_size);
DSF_LAYOUT_ASSERT(offsetof(DisplayModeList, entriesBegin) == 0x0C, DisplayModeList_entriesBegin);
DSF_LAYOUT_ASSERT(offsetof(DisplayModeList, entriesEnd) == 0x10, DisplayModeList_entriesEnd);

DSF_LAYOUT_ASSERT(offsetof(TransformMatrixPool, entries) == 0x08, TransformMatrixPool_entries);
DSF_LAYOUT_ASSERT(sizeof(ShaderParamDesc64) == 0x40, ShaderParamDesc64_size);
DSF_LAYOUT_ASSERT(offsetof(ShaderParamDesc64, kind) == 0x10, ShaderParamDesc64_kind);
DSF_LAYOUT_ASSERT(offsetof(ShaderParamHeader, count) == 0x08, ShaderParamHeader_count);

DSF_LAYOUT_ASSERT(sizeof(D3D9DeviceSubState) == 0x38, D3D9DeviceSubState_size);

DSF_LAYOUT_ASSERT(sizeof(D3DDisplayMode) == 0x10, D3DDisplayMode_size);
DSF_LAYOUT_ASSERT(offsetof(D3D9AdapterInfo, initialized) == 0x008, D3D9AdapterInfo_init);
DSF_LAYOUT_ASSERT(offsetof(D3D9AdapterInfo, modes_first) == 0x464, D3D9AdapterInfo_first);
DSF_LAYOUT_ASSERT(offsetof(D3D9AdapterInfo, modes_last) == 0x468, D3D9AdapterInfo_last);

#endif // D3D9_STATE_AND_DISPLAY_MODES_H
