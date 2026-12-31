#ifndef DSF_UI_PREVIEWICONS_H
#define DSF_UI_PREVIEWICONS_H

#include "common/dsf_base.h"

struct PreviewIconList {
    struct Link { Link *prev; Link *next; };
    struct Node : Link { uint32_t field08; int32_t iconId; };
    uint8_t pad00[0x1E0];
    Link sentinel;

    bool8_t Contains(int32_t id) const;
};

DSF_LAYOUT_ASSERT(sizeof(PreviewIconList::Link) == 8, icon_link);
DSF_LAYOUT_ASSERT(offsetof(PreviewIconList::Node, iconId) == 0x0C, icon_id);
DSF_LAYOUT_ASSERT(offsetof(PreviewIconList, sentinel) == 0x1E0, preview_list);

#endif
