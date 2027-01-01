#ifndef DSF_RENDER_D3D9_DEVICE_H
#define DSF_RENDER_D3D9_DEVICE_H

#include "common/dsf_base.h"
#include "render/D3D9StateCaches.h"
#include "render/D3D9Interfaces.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

struct D3DTextureWrapper;
struct TextureDesc48;

struct DisplaySettings {
    uint32_t width;               // +0x00
    uint32_t height;              // +0x04
    uint32_t refresh_hz;          // +0x08
    uint32_t bits_per_pixel;      // +0x0C
    float    gamma_rgb[3];        // +0x10
    uint8_t  vsync_enable;        // +0x1C
    uint8_t  vsync_interval_flag; // +0x1D
    uint8_t  msaa_enable;         // +0x1E
    uint8_t  pad_1f;              // +0x1F
    int32_t  tex_filter_mode;     // +0x20
    uint32_t vsync_interval;      // +0x24
    uint8_t  windowed;            // +0x28
    uint8_t  pad_29[7];           // +0x29..+0x2F (total 0x30)
};

struct IDirect3DDevice9Vtbl {
    void *slots_00_02[3];
    int32_t (__stdcall *TestCooperativeLevel)(void *device);
    void *slots_04_64[61];
    int32_t (__stdcall *SetTexture)(void *device, uint32_t stage, void *texture);
    void *slots_66_86[21];
    int32_t (__stdcall *SetVertexDeclaration)(void *device, void *decl); // +0x15C
};

struct IDirect3DDevice9Stub {
    const IDirect3DDevice9Vtbl *lpVtbl;
};

struct VertexDeclHolder {
    uint8_t pad_00[0x20];
    void   *d3d_decl; // +0x20
};

struct VertexElementDesc {
    uint32_t semantic; // +0x00
    uint32_t count;    // +0x04
    uint32_t type;     // +0x08
};

struct D3D9Device {
    IDirect3D9Stub       *d3d9;                         // +0x000
    IDirect3DDevice9Stub *device;                       // +0x004
    uint32_t              pad_008;
    uint32_t              device_type;
    uint8_t               pad_010[0x10];                // +0x010..+0x01F
    uint32_t              present_multisample_type;     // +0x020
    uint32_t              present_multisample_quality;  // +0x024
    uint8_t               pad_028[0x160];               // +0x028..+0x187
    DisplaySettings       default_settings;             // +0x188..+0x1B7
    DisplaySettings       current_settings;             // +0x1B8..+0x1E7
    uint8_t               pad_1e8[0x08];                // +0x1E8..+0x1EF
    uint32_t              msaa_max_quality;             // +0x1F0
    uint32_t              msaa_level;                   // +0x1F4
    uint8_t               pad_1f8[0x20];                // +0x1F8..+0x217
    D3D9RenderStateCache  render_state_cache;           // +0x218..+0x337
    D3D9SamplerStateCache ps_sampler_cache;             // +0x338..+0x64B
    D3D9SamplerStateCache vs_sampler_cache;             // +0x64C..+0x95F
    uint8_t               pad_960[0x09];                // +0x960..+0x968
    uint8_t               needs_device_reset;           // +0x969
    uint8_t               pad_96a[4];
    uint8_t               screenshot_pending;           // +0x96E
    uint8_t               pad_96f[0x105];
    IDirect3DQuery9Stub  *occlusion_queries[2047];
    uint32_t              occlusion_query_count;
    int32_t               active_occlusion_query_index;
    uint8_t               pad_2a78[0x74];
    uint8_t              *parent_arena_cursor;          // +0x2AEC
    uint32_t              parent_arena_remaining;       // +0x2AF0

    void ReleaseDirect3D();
    int32_t GetDirect3D(void **out_d3d9);
    bool IsDeviceLost();
    int32_t GetDeviceType(uint32_t *out_device_type);
    void BeginOcclusionQuery(int32_t query_index, int32_t query_type);
    void BindVertexTexture(uint32_t stage, D3DTextureWrapper **tex_handle);
    bool CanTakeScreenshot() const;
    void     GetDisplaySettings(DisplaySettings *out_settings);
    uint32_t ApplyDisplaySettings(const DisplaySettings *new_settings);
    uint32_t GetDisplayModeCount();
    uint32_t GetDisplayModeResolution(uint32_t index, uint32_t *out_width, uint32_t *out_height);
    void     NoOpStub_00BAFDF0(void *arg);
    void     LockPresent();
    void     FlushStateCaches();
    void     EndOcclusionQuery();
    void     NoOpStub_00BAF500();
    void     PresentFrame();
    void     NoOpStub_00BAFFB0();
    void     Shutdown();
    uint32_t CheckAndResetDevice(uint8_t flag);
    void     CreateTextureFromMemory(D3DTextureWrapper **tex_slot, const void *dds_data, const TextureDesc48 *desc, int32_t skip_mips);
    void     GraphicsParentArena_Shutdown();
    void     InitDefaultDisplaySettings();
    void     SetCachedRenderState(int32_t state_index, uint32_t value, uint8_t unused_flag);
    void     SetPixelSamplerState(int32_t sampler, int32_t state_index, uint32_t value, uint8_t force);
    void     SetVertexSamplerState(int32_t sampler, int32_t state_index, uint32_t value, uint8_t force);
    void     SetVertexDeclaration(uint32_t unused_slot, const VertexDeclHolder *vdecl);
    int32_t  SetMultisampleEnabled(uint8_t enabled);
    void    *GraphicsParentArenaSuballocate(int32_t lane, uint32_t byte_size, uint32_t flags);
    uint8_t  GetVertexUsageAndIndex(const int32_t *semantic_ptr, uint8_t *out_usage_index) const;
    uint8_t  GetVertexDeclType(const VertexElementDesc *element_desc) const;
};

DSF_LAYOUT_ASSERT(offsetof(D3D9Device, device_type) == 0x00C, D3D9Device_device_type);
DSF_LAYOUT_ASSERT(offsetof(D3D9Device, occlusion_queries) == 0xA74, D3D9Device_queries);
DSF_LAYOUT_ASSERT(offsetof(D3D9Device, active_occlusion_query_index) == 0x2A74, D3D9Device_active_query);
DSF_LAYOUT_ASSERT(sizeof(DisplaySettings) == 0x30, D3D9DeviceH_DisplaySettings_size);
DSF_LAYOUT_ASSERT(offsetof(DisplaySettings, width) == 0x00, D3D9DeviceH_DisplaySettings_width);
DSF_LAYOUT_ASSERT(offsetof(DisplaySettings, height) == 0x04, D3D9DeviceH_DisplaySettings_height);
DSF_LAYOUT_ASSERT(offsetof(DisplaySettings, gamma_rgb) == 0x10, D3D9DeviceH_DisplaySettings_gamma_rgb);
DSF_LAYOUT_ASSERT(offsetof(DisplaySettings, vsync_enable) == 0x1C, D3D9DeviceH_DisplaySettings_vsync_enable);
DSF_LAYOUT_ASSERT(offsetof(DisplaySettings, vsync_interval_flag) == 0x1D, D3D9DeviceH_DisplaySettings_vsync_interval_flag);
DSF_LAYOUT_ASSERT(offsetof(DisplaySettings, msaa_enable) == 0x1E, D3D9DeviceH_DisplaySettings_msaa_enable);
DSF_LAYOUT_ASSERT(offsetof(DisplaySettings, tex_filter_mode) == 0x20, D3D9DeviceH_DisplaySettings_tex_filter_mode);
DSF_LAYOUT_ASSERT(offsetof(DisplaySettings, vsync_interval) == 0x24, D3D9DeviceH_DisplaySettings_vsync_interval);
DSF_LAYOUT_ASSERT(offsetof(DisplaySettings, windowed) == 0x28, D3D9DeviceH_DisplaySettings_windowed);
DSF_LAYOUT_ASSERT(offsetof(IDirect3DDevice9Vtbl, SetVertexDeclaration) == 0x15C, D3D9DeviceH_IDirect3DDevice9Vtbl_SetVertexDeclaration);
DSF_LAYOUT_ASSERT(offsetof(IDirect3DDevice9Stub, lpVtbl) == 0x00, D3D9DeviceH_IDirect3DDevice9Stub_lpVtbl);
DSF_LAYOUT_ASSERT(offsetof(VertexDeclHolder, d3d_decl) == 0x20, D3D9DeviceH_VertexDeclHolder_d3d_decl);
DSF_LAYOUT_ASSERT(offsetof(VertexElementDesc, semantic) == 0x00, D3D9DeviceH_VertexElementDesc_semantic);
DSF_LAYOUT_ASSERT(offsetof(VertexElementDesc, count) == 0x04, D3D9DeviceH_VertexElementDesc_count);
DSF_LAYOUT_ASSERT(offsetof(VertexElementDesc, type) == 0x08, D3D9DeviceH_VertexElementDesc_type);
DSF_LAYOUT_ASSERT(offsetof(D3D9Device, device) == 0x004, D3D9DeviceH_D3D9Device_device);
DSF_LAYOUT_ASSERT(offsetof(D3D9Device, present_multisample_type) == 0x020, D3D9DeviceH_D3D9Device_present_multisample_type);
DSF_LAYOUT_ASSERT(offsetof(D3D9Device, present_multisample_quality) == 0x024, D3D9DeviceH_D3D9Device_present_multisample_quality);
DSF_LAYOUT_ASSERT(offsetof(D3D9Device, default_settings) == 0x188, D3D9DeviceH_D3D9Device_default_settings);
DSF_LAYOUT_ASSERT(offsetof(D3D9Device, current_settings) == 0x1B8, D3D9DeviceH_D3D9Device_current_settings);
DSF_LAYOUT_ASSERT(offsetof(D3D9Device, msaa_max_quality) == 0x1F0, D3D9DeviceH_D3D9Device_msaa_max_quality);
DSF_LAYOUT_ASSERT(offsetof(D3D9Device, msaa_level) == 0x1F4, D3D9DeviceH_D3D9Device_msaa_level);
DSF_LAYOUT_ASSERT(offsetof(D3D9Device, render_state_cache) == 0x218, D3D9DeviceH_D3D9Device_render_state_cache);
DSF_LAYOUT_ASSERT(offsetof(D3D9Device, ps_sampler_cache) == 0x338, D3D9DeviceH_D3D9Device_ps_sampler_cache);
DSF_LAYOUT_ASSERT(offsetof(D3D9Device, vs_sampler_cache) == 0x64C, D3D9DeviceH_D3D9Device_vs_sampler_cache);
DSF_LAYOUT_ASSERT(offsetof(D3D9Device, needs_device_reset) == 0x969, D3D9DeviceH_D3D9Device_needs_device_reset);
DSF_LAYOUT_ASSERT(offsetof(D3D9Device, parent_arena_cursor) == 0x2AEC, D3D9DeviceH_D3D9Device_parent_arena_cursor);
DSF_LAYOUT_ASSERT(offsetof(D3D9Device, parent_arena_remaining) == 0x2AF0, D3D9DeviceH_D3D9Device_parent_arena_remaining);

DSF_LAYOUT_ASSERT(offsetof(D3D9Device, screenshot_pending) == 0x96E, D3D9Device_screenshot_pending);

#endif // DSF_RENDER_D3D9_DEVICE_H
