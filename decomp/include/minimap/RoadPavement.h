#ifndef DSF_MINIMAP_ROAD_PAVEMENT_H
#define DSF_MINIMAP_ROAD_PAVEMENT_H

#include "common/RoadLane.h"
#include "minimap/RoadLinkFields.h"

struct RoadPavement {
    RoadOffsetCurve m_offsetCurve;
    uint16_t m_endLinkStartIndex[2];
    uint16_t m_primaryCornerIndex[2];
    uint16_t m_secondaryCornerIndex[2];
    uint8_t m_endLinkCount[2];
    uint8_t m_pad1A[2];

    uint8_t GetEndLinkCount(int32_t end) const;
    RoadPavementLink * GetEndLinks(int32_t end) const;
    RoadPavementCorner * GetPrimaryCorner(int32_t end) const;
    RoadPavementCorner * GetSecondaryCorner(int32_t end) const;
};

DSF_LAYOUT_ASSERT(sizeof(RoadPavement) == 0x1C, RoadPavement_size);
DSF_LAYOUT_ASSERT(offsetof(RoadPavement, m_offsetCurve) == 0x0, RoadPavement_m_offsetCurve);
DSF_LAYOUT_ASSERT(offsetof(RoadPavement, m_endLinkStartIndex) == 0xC, RoadPavement_m_endLinkStartIndex);
DSF_LAYOUT_ASSERT(offsetof(RoadPavement, m_primaryCornerIndex) == 0x10, RoadPavement_m_primaryCornerIndex);
DSF_LAYOUT_ASSERT(offsetof(RoadPavement, m_secondaryCornerIndex) == 0x14, RoadPavement_m_secondaryCornerIndex);
DSF_LAYOUT_ASSERT(offsetof(RoadPavement, m_endLinkCount) == 0x18, RoadPavement_m_endLinkCount);

#endif
