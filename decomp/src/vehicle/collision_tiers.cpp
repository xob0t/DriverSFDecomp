#include "vehicle/PhysicsVehicleCalls.h"

uint32_t g_CollisionFilterTableA[12] = {9, 1, 10, 9, 9, 5, 5, 4, 8, 7, 6, 1};
uint32_t g_CollisionFilterTableB[12] = {36, 36, 36, 36, 36, 36, 36, 0, 36, 36, 36, 36};

// FUNCTION: DRIVER 0x00876500
void PhysicsVehicle::ReapplyCollisionFilterTier() {
    ApplyCollisionLayerToBodies(g_CollisionFilterTableA[m_activeCollisionTier]);
    ApplyCollisionMaskToBodies(g_CollisionFilterTableB[m_activeCollisionTier]);
}

// FUNCTION: DRIVER 0x00876530
void PhysicsVehicle::SetCollisionFilterTier(uint32_t tier) {
    m_requestedCollisionTier = tier;
    if (m_forcedTier7Refcount > 0) tier = 7;
    m_activeCollisionTier = tier;
    ApplyCollisionLayerToBodies(g_CollisionFilterTableA[tier]);
    ApplyCollisionMaskToBodies(g_CollisionFilterTableB[m_activeCollisionTier]);
}

// FUNCTION: DRIVER 0x00876580
void PhysicsVehicle::ForceCollisionFilterTier7(int32_t count) {
    if (m_forcedTier7Refcount <= 0) {
        m_activeCollisionTier = 7;
        ApplyCollisionLayerToBodies(g_CollisionFilterTableA[7]);
        ApplyCollisionMaskToBodies(g_CollisionFilterTableB[m_activeCollisionTier]);
    }
    m_forcedTier7Refcount = count;
}

// FUNCTION: DRIVER 0x008765E0
void PhysicsVehicle::ReleaseForcedCollisionFilterTier7() {
    if (--m_forcedTier7Refcount == 0) {
        m_activeCollisionTier = m_requestedCollisionTier;
        ApplyCollisionLayerToBodies(g_CollisionFilterTableA[m_requestedCollisionTier]);
        ApplyCollisionMaskToBodies(g_CollisionFilterTableB[m_activeCollisionTier]);
    }
}

// FUNCTION: DRIVER 0x0087BC00
void PhysicsVehicle::UncoupleIfLinked() {
    if (m_hasCoupledTrailer) UncoupleTowedTrailer();
    else if (m_isCoupledTrailer) m_coupledPartnerPhysics->UncoupleTowedTrailer();
}
