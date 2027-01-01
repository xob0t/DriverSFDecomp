#include "world/ChunkProvidersPropBill.h"

// FUNCTION: DRIVER 0x0048C020 SIZE 0x24
void BillResourceWrapper::UnloadAndDispatchRemove() {
    Engine::GetSingleton()->m_billProvider->DispatchRemove(ObjectHandle<BillResourceWrapper>(this));
}
