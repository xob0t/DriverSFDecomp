#ifndef DSF_RENDER_MESHSUBMISSION_H
#define DSF_RENDER_MESHSUBMISSION_H

#include "common/dsf_base.h"

#include "fx/ProjectedQuadPool.h"

struct MeshRenderContext {
    virtual void Reserved00() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved0C() = 0;
    virtual void Reserved10() = 0;
    virtual void Submit(void *mesh, const Mat44f *world, uint32_t arg3, uint32_t arg4,
                        RenderParamStack *stack, uint32_t arg7, uint32_t arg8,
                        int32_t reserved, uint32_t arg9, uint32_t arg10) = 0;
};

DSF_LAYOUT_ASSERT(offsetof(RenderParamStack, blocks) == 4, mesh_param_blocks);
DSF_LAYOUT_ASSERT(sizeof(RenderParamStack) == 40, mesh_param_stack_size);

#endif
