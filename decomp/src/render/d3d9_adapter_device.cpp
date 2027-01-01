#include "render/D3D9Device.h"
#include "render/D3D9StateAndDisplayModes.h"

// FUNCTION: DRIVER 0x00BAF280
void D3D9Device::ReleaseDirect3D() {
    if (d3d9 != 0) {
        d3d9->lpVtbl->Release(d3d9);
        d3d9 = 0;
    }
}

// FUNCTION: DRIVER 0x00BAF440
int32_t D3D9Device::GetDirect3D(void **out_d3d9) {
    *out_d3d9 = d3d9;
    return 0;
}

// FUNCTION: DRIVER 0x00BAF4D0
bool D3D9Device::IsDeviceLost() {
    if (device->lpVtbl->TestCooperativeLevel(device) == static_cast<int32_t>(0x88760868u)) {
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x00BAF8E0
int32_t D3D9Device::GetDeviceType(uint32_t *out_device_type) {
    *out_device_type = device_type;
    return 0;
}

// FUNCTION: DRIVER 0x00BAFE10
void D3D9Device::BeginOcclusionQuery(int32_t query_index, int32_t query_type) {
    switch (query_type) {
    case 1:
        occlusion_queries[query_index]->lpVtbl->Issue(occlusion_queries[query_index], 2);
        active_occlusion_query_index = query_index;
        break;
    }
}

// FUNCTION: DRIVER 0x00BAFE40
void D3D9Device::EndOcclusionQuery() {
    occlusion_queries[active_occlusion_query_index]->lpVtbl->Issue(
        occlusion_queries[active_occlusion_query_index], 1);
    active_occlusion_query_index = -1;
}

// FUNCTION: DRIVER 0x00BC1AA0
uint32_t D3D9AdapterManager::GetAdapterCount(uint32_t *out_count) {
    if (!initialized) {
        adapterCount = pD3D9->lpVtbl->GetAdapterCount(pD3D9);
    }
    *out_count = adapterCount;
    return 0;
}

// FUNCTION: DRIVER 0x00BB08C0
void D3D9Device::BindVertexTexture(uint32_t stage, D3DTextureWrapper **tex_handle) {
    if (tex_handle == 0) {
        device->lpVtbl->SetTexture(device, stage, 0);
    } else {
        device->lpVtbl->SetTexture(device, stage + 0x101u, (*tex_handle)->d3d_texture);
    }
}

// FUNCTION: DRIVER 0x00BC1AD0
int32_t D3D9AdapterManager::GetAdapterIdentifier(
    const uint32_t *adapter_idx,
    void *out_ident)
{
    if (!initialized) {
        adapterCount = pD3D9->lpVtbl->GetAdapterCount(pD3D9);
    }
    int32_t hr = adapters[*adapter_idx].GetIdentifier(out_ident);
    if (hr < 0) {
        return hr;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00BC1B10
uint32_t D3D9AdapterManager::GetAdapterDescription(
    const uint32_t *adapter_idx,
    const char **out_desc)
{
    if (!initialized) {
        adapterCount = pD3D9->lpVtbl->GetAdapterCount(pD3D9);
    }
    adapters[*adapter_idx].GetDescription(out_desc);
    return 0;
}

// FUNCTION: DRIVER 0x00BC1BD0
int32_t D3D9AdapterManager::GetAdapterDisplayMode(
    const uint32_t *adapter_idx,
    const uint32_t *mode_idx,
    D3DDisplayMode *out_mode)
{
    if (!initialized) {
        adapterCount = pD3D9->lpVtbl->GetAdapterCount(pD3D9);
    }
    int32_t hr = adapters[*adapter_idx].GetDisplayMode(*mode_idx, out_mode);
    if (hr < 0) {
        return hr;
    }
    return 0;
}
