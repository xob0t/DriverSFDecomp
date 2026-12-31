#include "render/D3D9TextureAndVertexDecl.h"

static __forceinline const uint32_t &MaxU32(const uint32_t &a, const uint32_t &b) {
    return (a < b) ? b : a;
}

static const uint32_t g_VertexElementUsageTable[21] = {
    0u, 1u, 2u, 3u, 4u, 5u, 6u, 7u, 8u, 9u, 10u,
    11u, 12u, 13u, 14u, 15u, 16u, 17u, 18u, 19u, 20u
};

static const uint32_t g_VertexElementTypeTable[6] = {
    1u, 5u, 2u, 6u, 8u, 9u
};

// FUNCTION: DRIVER 0x00BBFDE0
void __cdecl VertexElementList_ConvertEngineToDeclDesc(
    const EngineVertexLayout *src,
    VertexElementDescList *dst) {
    const EngineVertexElement *it = src->elements;
    const EngineVertexElement *end = src->elements + src->count;
    while (it != end) {
        VertexElementDesc desc;
        desc.type = g_VertexElementTypeTable[it->type];
        desc.usage_index = it->usage_index;
        desc.usage = g_VertexElementUsageTable[it->usage];
        desc.stream_or_offset = 0xFFFFFFFFu;
        dst->PushBack(desc);
        ++it;
    }
}

// FUNCTION: DRIVER 0x00BC04E0
uint32_t __cdecl DDS_CalcTotalFileSize(const DdsSurfaceDesc *dds_header) {
    uint32_t pf_flags = dds_header->pixel_format.flags;
    bool is_compressed = false;
    uint32_t bytes_per_unit = 1;
    if ((pf_flags & 0x4u) != 0) {
        switch (dds_header->pixel_format.fourcc) {
        case 0x31545844u: // DXT1
            is_compressed = true;
            bytes_per_unit = 8;
            break;
        case 0x32545844u: // DXT2
        case 0x33545844u: // DXT3
        case 0x34545844u: // DXT4
        case 0x35545844u: // DXT5
            is_compressed = true;
            bytes_per_unit = 16;
            break;
        case 0x71u:
            is_compressed = false;
            bytes_per_unit = 8;
            break;
        case 0x74u:
            is_compressed = false;
            bytes_per_unit = 16;
            break;
        default:
            break;
        }
    } else if ((pf_flags & 0x20000u) != 0 || (pf_flags & 0x40u) != 0) {
        is_compressed = false;
        bytes_per_unit = dds_header->pixel_format.rgb_bit_count >> 3;
    }

    uint32_t mips = 1;
    if ((dds_header->flags & 0x20000u) != 0) {
        mips = dds_header->mip_map_count;
    }

    uint32_t w = dds_header->width;
    uint32_t h = dds_header->height;
    uint32_t total = 0;
    if (is_compressed) {
        for (uint32_t i = 0; i < mips; ++i) {
            uint32_t bw = MaxU32(w >> 2, 1u);
            uint32_t bh = MaxU32(h >> 2, 1u);
            total += bw * bh * bytes_per_unit;
            w = MaxU32(w >> 1, 1u);
            h = MaxU32(h >> 1, 1u);
        }
    } else {
        for (uint32_t i = 0; i < mips; ++i) {
            total += w * h * bytes_per_unit;
            w = MaxU32(w >> 1, 1u);
            h = MaxU32(h >> 1, 1u);
        }
    }

    if ((dds_header->caps2 & 0x200u) != 0) {
        total *= 6u;
    } else if ((dds_header->caps2 & 0x200000u) != 0) {
        total *= dds_header->depth;
    }
    return total + 0x80u;
}

// FUNCTION: DRIVER 0x00BC1F60
void D3D9VertexDeclaration::GetElement(int32_t index, VertexElementDesc *out_desc) const {
    *out_desc = element_descs[index];
}

// FUNCTION: DRIVER 0x00BC1F90
bool D3D9VertexDeclaration::Equals(const D3D9VertexDeclaration *other) const {
    uint32_t count = element_count;
    if (count == other->element_count && vertex_stride == other->vertex_stride) {
        for (uint32_t i = 0; i < count; ++i) {
            VertexElementDesc a;
            VertexElementDesc b;
            GetElement(static_cast<int32_t>(i), &a);
            other->GetElement(static_cast<int32_t>(i), &b);
            if (a.type != b.type || a.usage != b.usage) {
                return false;
            }
        }
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x00BC3BE0
void __cdecl DDS_GetD3DFormatInfo(D3DFormatInfo *out_info, const DdsSurfaceDesc *dds_header) {
    uint32_t pf_flags = dds_header->pixel_format.flags;
    out_info->d3d_format = 0x15u;
    if ((pf_flags & 0x4u) != 0) {
        switch (dds_header->pixel_format.fourcc) {
        case 0x31545844u: // DXT1
            out_info->d3d_format = 0x31545844u;
            out_info->bytes_per_unit = 8;
            out_info->is_compressed = 1;
            return;
        case 0x32545844u: // DXT2
            out_info->d3d_format = 0x32545844u;
            out_info->bytes_per_unit = 16;
            out_info->is_compressed = 1;
            return;
        case 0x33545844u: // DXT3
            out_info->d3d_format = 0x33545844u;
            out_info->bytes_per_unit = 16;
            out_info->is_compressed = 1;
            return;
        case 0x34545844u: // DXT4
            out_info->d3d_format = 0x34545844u;
            out_info->bytes_per_unit = 16;
            out_info->is_compressed = 1;
            return;
        case 0x35545844u: // DXT5
            out_info->d3d_format = 0x35545844u;
            out_info->bytes_per_unit = 16;
            out_info->is_compressed = 1;
            return;
        case 0x71u:
            out_info->d3d_format = 0x71u;
            out_info->bytes_per_unit = 8;
            out_info->is_compressed = 0;
            return;
        case 0x74u:
            out_info->d3d_format = 0x74u;
            out_info->bytes_per_unit = 16;
            out_info->is_compressed = 0;
            return;
        default:
            return;
        }
    }
    if ((pf_flags & 0x20000u) != 0) {
        out_info->d3d_format = 0x32u;
        out_info->bytes_per_unit = 1;
        out_info->is_compressed = 0;
        return;
    }
    if ((pf_flags & 0x40u) != 0) {
        if (dds_header->pixel_format.rgb_bit_count == 16u) {
            out_info->d3d_format = 0x17u;
            out_info->bytes_per_unit = 2;
            out_info->is_compressed = 0;
            return;
        }
        out_info->d3d_format = 0x15u;
        out_info->bytes_per_unit = 4;
        out_info->is_compressed = 0;
    }
}

extern void __cdecl GameAllocator_Free(void *ptr);

// FUNCTION: DRIVER 0x00BBFB50
D3D9VertexDeclaration *D3D9VertexDeclaration::ScalarDeletingDtor(uint8_t flags) {
    this->D3D9VertexDeclaration::~D3D9VertexDeclaration();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00BC29B0
void Shader::SetVertexDeclaration(const VertexElementDescSpan *desc_list) {
    pVertexDecl = g_VertexDeclarationCache.GetOrCreate(desc_list);
}
