#ifndef DSF_RENDER_VIEW_TABLE_H
#define DSF_RENDER_VIEW_TABLE_H

#include "common/dsf_base.h"
#include "render/ShaderParamBlock.h"

struct RenderViewTable {
    uint32_t FindMatrixHandle(ShaderViewId view_id, int index);
    void SetMatrixParam(uint32_t param_hash, int32_t slot_index, const void *matrix_or_desc);
};
DSF_LAYOUT_ASSERT(sizeof(RenderViewTable) == 1, RenderViewTable_size);

extern RenderViewTable g_RenderViewTable;

#endif // DSF_RENDER_VIEW_TABLE_H
