#include "common/InputFactoryLeaves.h"

#pragma intrinsic(memset)

// =========================================================================
// 1, 2, 3. InputActionMap (0x00861880, 0x008619A0, 0x00861D10)
// =========================================================================

// FUNCTION: DRIVER 0x00861880
void InputActionMap::Init(uint32_t localId, uint32_t contextClassId) {
    m_inputPadHandle = reinterpret_cast<void *>(localId);
    ClassFactoryHandle h = ClassFactory_MakeObject(contextClassId);
    IInputActionProfile *profile = static_cast<IInputActionProfile *>(h.m_ptr);
    ClassFactory_GetClassInfo(contextClassId);
    m_actionProfileObj = profile;
    profile->BindActions(InputActionMapHandle(this));
    Update();
}

// FUNCTION: DRIVER 0x008619A0
void InputActionMapExt::BindDigitalAction(DigitalEvalHandle bindingObj, int32_t actionId) {
    IDigitalInputActionEvaluator *eval = bindingObj.m_ptr;
    InputActionDigitalSlotVal val(eval, eval->IsPressed());
    (*static_cast<InputActionDigitalPoolOps *>(&m_actionPool0))[actionId] = val;
}

static __forceinline EngineServiceHandle GetEngineSlotInline(int32_t engineSlotIndex) {
    Engine *engine = g_Engine;
    if (engine == 0) {
        g_Engine = Engine_GetSingleton();
        return EngineServiceHandle(g_Engine->m_serviceSlots[engineSlotIndex]);
    }
    return EngineServiceHandle(engine->m_serviceSlots[engineSlotIndex]);
}

// FUNCTION: DRIVER 0x00861D10
void InputActionMapExt::BindEngineServiceSlot(int32_t engineSlotIndex) {
    m_actionRemapService = GetEngineSlotInline(engineSlotIndex).m_ptr;
}

// =========================================================================
// 4, 5. InputButtonBinding / InputAxisBinding (0x00862220, 0x00862260)
// =========================================================================

// FUNCTION: DRIVER 0x00862220
InputButtonBinding::InputButtonBinding(int32_t padIndex, uint32_t buttonCode)
    : m_buttonCode(buttonCode)
    , m_padIndex(padIndex)
{
    m_value = GetInputMgr()->GetButtonValue(m_padIndex, m_buttonCode);
}

// FUNCTION: DRIVER 0x00862260
InputAxisBinding::InputAxisBinding(int32_t padIndex, uint32_t axisCode)
    : m_axisCode(axisCode)
    , m_padIndex(padIndex)
{
    m_value = GetInputMgr()->GetAxisValue(m_padIndex, m_axisCode);
}

// =========================================================================
// 6, 7. ControlRemapper (0x008627D0, 0x00862820)
// =========================================================================

// FUNCTION: DRIVER 0x008627D0
const char *ControlRemapperExt::GetAssignedButton(int32_t deviceType, uint32_t rowIndex) const {
    if (rowIndex < g_ControlRemapPageRowCounts[pending_row_and_active_page[1]]) {
        return g_InputControlSetManagerA.GetActionBindingName(
            deviceType,
            g_ControlRemapPageRowTables[pending_row_and_active_page[1]][rowIndex].m_groupIndex,
            g_ControlRemapPageRowTables[pending_row_and_active_page[1]][rowIndex].m_actionId,
            g_ControlRemapPageRowTables[pending_row_and_active_page[1]][rowIndex].m_isPrimary);
    }
    return "";
}

// FUNCTION: DRIVER 0x00862820
uint32_t ControlRemapperExt::GetAssignedButtonIcon(int32_t deviceType, uint32_t rowIndex) const {
    if (rowIndex < g_ControlRemapPageRowCounts[pending_row_and_active_page[1]]) {
        return g_InputControlSetManagerA.GetActionBindingIcon(
            deviceType,
            g_ControlRemapPageRowTables[pending_row_and_active_page[1]][rowIndex].m_groupIndex,
            g_ControlRemapPageRowTables[pending_row_and_active_page[1]][rowIndex].m_actionId,
            g_ControlRemapPageRowTables[pending_row_and_active_page[1]][rowIndex].m_isPrimary);
    }
    return 0;
}

// =========================================================================
// 8, 9, 10, 11, 12. InputControlMap & InputControlSlot
// (0x00862E30, 0x00862E80, 0x00862ED0, 0x00863450, 0x00863490)
// =========================================================================

// FUNCTION: DRIVER 0x00862E30
void InputControlMap::UpdateAll() {
    const uint8_t *cursor = m_descTable->m_data;
    for (InputControlSlotOps *it = m_slots.Begin(); it != m_slots.End(); ++it) {
        it->Update(&cursor, m_contextParam);
    }
}

// FUNCTION: DRIVER 0x00862E80
void InputControlMap::LatchAllActive() {
    const uint8_t *cursor = m_descTable->m_data;
    for (InputControlSlotOps *it = m_slots.Begin(); it != m_slots.End(); ++it) {
        it->LatchIfActive(&cursor, m_contextParam);
    }
}

// FUNCTION: DRIVER 0x00862ED0
void InputControlMap::SetAllEnabled(bool8_t enabled) {
    for (InputControlSlotOps *it = m_slots.Begin(); it != m_slots.End(); ++it) {
        it->SetEnabled(enabled);
    }
}

// FUNCTION: DRIVER 0x00863450
void InputControlSlotOps::Update(const uint8_t **descCursor, uint32_t contextParam) {
    float val = InputControlDesc_Evaluate(descCursor, contextParam, m_pad00, m_sensMode);
    m_value = val;
    if (m_latched && 0.0f == val) {
        m_latched = 0;
    }
}

// FUNCTION: DRIVER 0x00863490
void InputControlSlotOps::LatchIfActive(const uint8_t **descCursor, uint32_t contextParam) {
    if (0.0f != InputControlDesc_Evaluate(descCursor, contextParam, m_pad00, 0)) {
        m_latched = 1;
    }
}

// =========================================================================
// 13. ShiftRenderService (0x00866710)
// =========================================================================

// FUNCTION: DRIVER 0x00866710
void ShiftRenderService::Stop(void * /*context*/) {
    Engine::GetSingleton()->m_shiftRenderOwner->Destruct();
    Engine_DestroyServiceSlotVirtual4(5);
    m_field04 = 0;
    Engine_DestroyServiceSlot(3);
}

// =========================================================================
// 14, 15, 16, 17. ObjectPool & ClassFactory
// (0x00869DA0, 0x00869DF0, 0x00869E30, 0x0086A4C0)
// =========================================================================

static __forceinline ObjectPoolSlot *GetObjectPoolTable() {
    if (g_ObjectPoolTable == 0) {
        g_ObjectPoolTable = ObjectPoolTable_Create();
    }
    return g_ObjectPoolTable;
}

// FUNCTION: DRIVER 0x00869DA0
void __cdecl ClassFactory_FreeObject(uint32_t classId, void *obj) {
    ObjectPoolSlot &slot = GetObjectPoolTable()[classId];
    uint8_t *base = static_cast<uint8_t *>(slot.m_buffer);
    uint32_t elemSize = slot.m_elemSize;
    uint32_t index = static_cast<uint32_t>(static_cast<uint8_t *>(obj) - base) / elemSize;
    ObjectPoolFreeNode *node = new (base + index * elemSize) ObjectPoolFreeNode;
    node->m_next = slot.m_freeHead;
    ++slot.m_freeCount;
    --slot.m_activeCount;
    slot.m_freeHead = node;
}

// FUNCTION: DRIVER 0x00869DF0
void __cdecl ObjectPool_Destroy(int32_t poolId) {
    ObjectPoolSlot &slot = GetObjectPoolTable()[poolId];
    _aligned_free(slot.m_buffer);
    memset(&slot, 0, sizeof(ObjectPoolSlot));
}

// FUNCTION: DRIVER 0x00869E30
uint32_t __cdecl ClassFactory_ClassOf(void *obj) {
    ObjectPoolSlot *table = GetObjectPoolTable();
    ObjectPoolSlot *slot = table;
    for (uint32_t i = 0; i < 0x5Bu; ++i, ++slot) {
        if (slot->Contains(obj)) {
            return i;
        }
    }
    return 0x5Bu;
}

// FUNCTION: DRIVER 0x0086A4C0
ClassFactoryHandle __cdecl ClassFactory_CreateService(uint32_t classId) {
    if (g_ServiceCreatorTable == 0) {
        g_ServiceCreatorTable = ServiceCreatorTable_Create();
    }
    return CreatorTable_InvokeSlot(g_ServiceCreatorTable->entries, classId);
}

// =========================================================================
// 18, 19, 20. ErrorService (0x0086A760, 0x0086A7B0, 0x0086A800)
// =========================================================================

static __forceinline AssertHandlerFn *GetAssertHandlerSlot() {
    if (g_AssertHandlerCallbackSlotPtr == 0) {
        g_AssertHandlerCallbackSlotPtr = NetworkController_GetAssertHandlerSlot();
    }
    return g_AssertHandlerCallbackSlotPtr;
}

static __forceinline IErrorSink *GetDefaultErrorSink() {
    if (g_DefaultErrorSink == 0) {
        g_DefaultErrorSink = DefaultErrorSink_GetSingleton();
    }
    return g_DefaultErrorSink;
}

// FUNCTION: DRIVER 0x0086A760
void ErrorService::Shutdown() {
    if (m_isInitialized != 0) {
        AssertHandlerFn saved = m_savedAssertHook;
        *GetAssertHandlerSlot() = saved;
        g_ActiveErrorSink->Shutdown();
        g_ActiveErrorSink = 0;
        m_savedAssertHook = 0;
        m_isInitialized = 0;
    }
}

// FUNCTION: DRIVER 0x0086A7B0
ErrorService::~ErrorService() {
    m_vftable = g_ErrorService_Vtable;
    Shutdown();
}

// FUNCTION: DRIVER 0x0086A800
void ErrorService::InitDefault() {
    IErrorSink *sink = GetDefaultErrorSink();
    g_ActiveErrorSink = sink;
    m_isInitialized = sink->Init();
    if (m_isInitialized != 0) {
        AssertHandlerFn *slot = GetAssertHandlerSlot();
        AssertHandlerFn prev = *slot;
        *slot = &ErrorService_AssertHandler;
        m_savedAssertHook = prev;
    }
}

// =========================================================================
// 21. VehicleProviderEF (0x0086B420)
// =========================================================================

// FUNCTION: DRIVER 0x0086B420
void *VehicleProviderEF::FindBySpid(int32_t spid) {
    ModelAudioIndex::Range r;
    m_spidMap.EqualRange(&r, &spid);
    uint32_t count = (r.first != r.last) ? 1u : 0u;
    if (count < 1u) {
        return 0;
    }
    return *m_spidMap.OperatorIndex(&spid);
}

// =========================================================================
// 22. VehicleSpecManager (0x0086B980)
// =========================================================================

// FUNCTION: DRIVER 0x0086B980
int32_t VehicleSpecManager::IsModelAvailable(int32_t modelId) {
    VehicleSpecIndex::Link *node = m_specMap.Find(&modelId);
    if (node != m_specMap.End() && static_cast<VehicleSpecNode *>(node)->m_lockCount <= 0) {
        return 1;
    }
    return 0;
}

// PC 1.04 zero-initialized control and error-service state.
ControlRemapRowEntry *g_ControlRemapPageRowTables[2]; // 0x014474CC
IErrorSink *g_ActiveErrorSink;                       // 0x0144B860

AssertHandlerFn *g_AssertHandlerCallbackSlotPtr;    // 0x0118F93C
ServiceCreatorTable *g_ServiceCreatorTable;           // 0x01449848
IErrorSink *g_DefaultErrorSink;                     // 0x0144B878
