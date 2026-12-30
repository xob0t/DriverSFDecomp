#ifndef RENDER_D3D9_EFFECT_LEAVES_H
#define RENDER_D3D9_EFFECT_LEAVES_H

#include "common/dsf_base.h"

// D3DX9 uses string handles and 32-bit HRESULT return values.
typedef const char *D3DXHANDLE;
struct D3DXVECTOR4 { float x, y, z, w; };
struct D3DXMATRIX;
struct D3DXEffectInterface;

struct D3DXEffectVtable {
    void *reserved00[22];
    long (__stdcall *setBool)(D3DXEffectInterface *, D3DXHANDLE, int32_t); // 0x58
    void *reserved5c[7];
    long (__stdcall *setFloat)(D3DXEffectInterface *, D3DXHANDLE, float); // 0x78
    void *reserved7c;
    long (__stdcall *setFloatArray)(D3DXEffectInterface *, D3DXHANDLE, const float *, uint32_t); // 0x80
    void *reserved84;
    long (__stdcall *setVector)(D3DXEffectInterface *, D3DXHANDLE, const D3DXVECTOR4 *); // 0x88
    void *reserved8c;
    long (__stdcall *setVectorArray)(D3DXEffectInterface *, D3DXHANDLE, const D3DXVECTOR4 *, uint32_t); // 0x90
    void *reserved94;
    long (__stdcall *setMatrix)(D3DXEffectInterface *, D3DXHANDLE, const D3DXMATRIX *); // 0x98
    void *reserved9c;
    long (__stdcall *setMatrixArray)(D3DXEffectInterface *, D3DXHANDLE, const D3DXMATRIX *, uint32_t); // 0xa0
    void *reserveda4[24];
    long (__stdcall *commit)(D3DXEffectInterface *); // 0x104
    void *reserved108[3];
    long (__stdcall *lost)(D3DXEffectInterface *); // 0x114
    long (__stdcall *reset)(D3DXEffectInterface *); // 0x118
};

DSF_LAYOUT_ASSERT(offsetof(D3DXEffectVtable, setBool) == 0x58, d3dx_effect_setBool);
DSF_LAYOUT_ASSERT(offsetof(D3DXEffectVtable, setFloat) == 0x78, d3dx_effect_setFloat);
DSF_LAYOUT_ASSERT(offsetof(D3DXEffectVtable, setFloatArray) == 0x80, d3dx_effect_setFloatArray);
DSF_LAYOUT_ASSERT(offsetof(D3DXEffectVtable, setVector) == 0x88, d3dx_effect_setVector);
DSF_LAYOUT_ASSERT(offsetof(D3DXEffectVtable, setVectorArray) == 0x90, d3dx_effect_setVectorArray);
DSF_LAYOUT_ASSERT(offsetof(D3DXEffectVtable, setMatrix) == 0x98, d3dx_effect_setMatrix);
DSF_LAYOUT_ASSERT(offsetof(D3DXEffectVtable, setMatrixArray) == 0xa0, d3dx_effect_setMatrixArray);
DSF_LAYOUT_ASSERT(offsetof(D3DXEffectVtable, commit) == 0x104, d3dx_effect_commit);
DSF_LAYOUT_ASSERT(offsetof(D3DXEffectVtable, lost) == 0x114, d3dx_effect_lost);
DSF_LAYOUT_ASSERT(offsetof(D3DXEffectVtable, reset) == 0x118, d3dx_effect_reset);


struct D3DXEffectInterface { D3DXEffectVtable *vtable; };
DSF_LAYOUT_ASSERT(sizeof(D3DXEffectVtable) == 0x11C, d3dx_effect_vtable_size);
DSF_LAYOUT_ASSERT(sizeof(D3DXEffectInterface) == 4, d3dx_effect_interface_size);

// The remaining storage is opaque until the sampler-map layout is reconciled.
struct D3D9Effect {
    D3DXEffectInterface *pEffect;
    void *pErrorBuf;
    void *hTechnique;
    void *samplerMapPoolCursor;
    uint8_t m_pad_10[0x148];
    void *samplerMapSentinel[2];

    void SetVector(D3DXHANDLE parameter, const D3DXVECTOR4 *value);
    void SetFloat(D3DXHANDLE parameter, float value);
    void SetBool(D3DXHANDLE parameter, unsigned char value);
    void SetMatrix(D3DXHANDLE parameter, const D3DXMATRIX *value);
    void SetFloatArray(D3DXHANDLE parameter, const float *values, unsigned count);
    void SetMatrixArray(D3DXHANDLE parameter, const D3DXMATRIX *values, unsigned count);
    void SetVectorArray(D3DXHANDLE parameter, const D3DXVECTOR4 *values, unsigned count);
    void Lost();
    void Reset();
};
DSF_LAYOUT_ASSERT(offsetof(D3D9Effect, pEffect) == 0, effect_interface);
DSF_LAYOUT_ASSERT(offsetof(D3D9Effect, samplerMapSentinel) == 0x158, effect_sampler_end);
DSF_LAYOUT_ASSERT(sizeof(D3D9Effect) == 0x160, effect_size);

#endif
