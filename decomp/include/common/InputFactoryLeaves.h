#ifndef DSF_COMMON_INPUT_FACTORY_LEAVES_H
#define DSF_COMMON_INPUT_FACTORY_LEAVES_H

#include "dsf_decomp.h"
#include "common/ClassFactoryHandle.h"
#include "common/ClassFactoryPtr.h"
#include "common/CoreUtilsLeaves.h"
#include "common/EngineServiceSlot.h"
#include "common/ObjectPool.h"
#include "network/ObjPtrHandle.h"
#include "vehicle/VehicleSpecManager.h"
#include <new>
#include "common/FixedContainerOperations.h"
#include "common/InputActionMap.h"
#include "common/ServiceSlotRef.h"
#include "profile/ControlRemapper.h"
#include "profile/InputControlSetManager.h"
#include "profile/InputControlSlot.h"
#include <malloc.h>
#include <stddef.h>
#include <string.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// =========================================================================
// Shared Non-Trivial 4-Byte Handle Wrapper (matches 000F1848/spike.h)
// =========================================================================



// =========================================================================
// Engine Directory View (TU-26 slots: +0x000 array, +0x014, +0x068)
// =========================================================================

class ShiftRenderOwner {
public:
    void Destruct(); // 0x00698560
};

class InputMgr {
public:
    float GetAxisValue(int32_t padIndex, uint32_t axisCode);     // 0x008503B0
    float GetButtonValue(int32_t padIndex, uint32_t buttonCode); // 0x00851210
};

class Engine {
public:
    union {
        void *m_serviceSlots[27];
        struct {
            uint8_t           m_pad_000[0x14];
            ShiftRenderOwner *m_shiftRenderOwner; // +0x14 (slot 5)
            uint8_t           m_pad_018[0x50];
            InputMgr         *m_inputMgr;         // +0x68 (slot 26)
        };
    };

    static Engine *GetSingleton();
};

extern Engine *g_Engine; // 0x00FE7228
extern Engine * __cdecl Engine_GetSingleton(); // 0x0040A690

inline Engine *Engine::GetSingleton() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

inline ServiceSlotRef<InputMgr> GetInputMgr() {
    ServiceSlotRef<InputMgr> ref;
    ref.ptr = Engine::GetSingleton()->m_inputMgr;
    return ref;
}

DSF_LAYOUT_ASSERT(offsetof(Engine, m_serviceSlots) == 0x00, Engine_serviceSlots);
DSF_LAYOUT_ASSERT(offsetof(Engine, m_shiftRenderOwner) == 0x14, Engine_shiftRenderOwner);
DSF_LAYOUT_ASSERT(offsetof(Engine, m_inputMgr) == 0x68, Engine_inputMgr);

// =========================================================================
// 1, 2, 3. InputActionMap (0x00861880, 0x008619A0, 0x00861D10)
// Layout matches decomp/include/common/InputActionMap.h (sizeof == 0x1E5C)
// =========================================================================

extern ClassFactoryHandle __cdecl ClassFactory_MakeObject(uint32_t classId); // 0x0086A360
extern const char * __cdecl ClassFactory_GetClassInfo(uint32_t classId);     // 0x0086A400

typedef ObjPtrHandle<InputActionMap> InputActionMapHandle;
DSF_LAYOUT_ASSERT(sizeof(InputActionMapHandle) == 0x04, InputActionMapHandle_size);

class IInputActionProfile {
public:
    virtual ~IInputActionProfile() {}
    virtual void BindActions(InputActionMapHandle actionMap) = 0; // +0x04
};

struct DigitalEvalHandle {
    IDigitalInputActionEvaluator *m_ptr;
};

DSF_LAYOUT_ASSERT(sizeof(DigitalEvalHandle) == 0x04, DigitalEvalHandle_size);

struct InputActionDigitalSlotVal {
    IDigitalInputActionEvaluator *m_eval;        // +0x00 (node +0x0C)
    bool8_t                       m_prevPressed; // +0x04 (node +0x10)
    uint8_t                       m_pad[3];      // +0x05..+0x07

    __forceinline InputActionDigitalSlotVal(IDigitalInputActionEvaluator *eval, bool8_t prevPressed)
        : m_eval(eval), m_prevPressed(prevPressed) {}
};

DSF_LAYOUT_ASSERT(offsetof(InputActionDigitalSlotVal, m_eval) == 0x00, IADSV_eval);
DSF_LAYOUT_ASSERT(offsetof(InputActionDigitalSlotVal, m_prevPressed) == 0x04, IADSV_prevPressed);
DSF_LAYOUT_ASSERT(sizeof(InputActionDigitalSlotVal) == 0x08, IADSV_size);

struct InputActionDigitalPoolOps : public InputActionDigitalPool {
    InputActionDigitalSlotVal *FindOrInsertSlot(const int32_t *actionId); // 0x00861FB0

    __forceinline InputActionDigitalSlotVal &operator[](const int32_t &actionId) {
        return *FindOrInsertSlot(&actionId);
    }
};

class InputActionMapExt : public InputActionMap {
public:
    void BindDigitalAction(DigitalEvalHandle bindingObj, int32_t actionId); // 0x008619A0
    void BindEngineServiceSlot(int32_t engineSlotIndex);                    // 0x00861D10
};

DSF_LAYOUT_ASSERT(sizeof(InputActionMapExt) == 0x1E5C, InputActionMapExt_size);

// =========================================================================
// 4, 5. InputButtonBinding / InputAxisBinding (0x00862220, 0x00862260)
// =========================================================================

class InputButtonBinding {
public:
    uint32_t m_buttonCode; // +0x00
    int32_t  m_padIndex;   // +0x04
    float    m_value;      // +0x08

    InputButtonBinding(int32_t padIndex, uint32_t buttonCode); // 0x00862220
};

class InputAxisBinding {
public:
    uint32_t m_axisCode;   // +0x00
    int32_t  m_padIndex;   // +0x04
    float    m_value;      // +0x08

    InputAxisBinding(int32_t padIndex, uint32_t axisCode); // 0x00862260
};

DSF_LAYOUT_ASSERT(offsetof(InputButtonBinding, m_buttonCode) == 0x00, IBB_code);
DSF_LAYOUT_ASSERT(offsetof(InputButtonBinding, m_padIndex) == 0x04, IBB_pad);
DSF_LAYOUT_ASSERT(offsetof(InputButtonBinding, m_value) == 0x08, IBB_val);
DSF_LAYOUT_ASSERT(sizeof(InputButtonBinding) == 0x0C, IBB_size);

DSF_LAYOUT_ASSERT(offsetof(InputAxisBinding, m_axisCode) == 0x00, IAB_code);
DSF_LAYOUT_ASSERT(offsetof(InputAxisBinding, m_padIndex) == 0x04, IAB_pad);
DSF_LAYOUT_ASSERT(offsetof(InputAxisBinding, m_value) == 0x08, IAB_val);
DSF_LAYOUT_ASSERT(sizeof(InputAxisBinding) == 0x0C, IAB_size);

// =========================================================================
// 6, 7. ControlRemapper (0x008627D0, 0x00862820)
// Layout matches decomp/include/profile/ControlRemapper.h & 000F1848/spike.h
// =========================================================================

struct ControlRemapRowEntry {
    uint32_t m_labelOrFlags; // +0x00
    int32_t  m_groupIndex;   // +0x04
    int32_t  m_actionId;     // +0x08
    bool     m_isPrimary;    // +0x0C
    uint8_t  m_pad_0D[3];    // +0x0D..+0x0F
};

DSF_LAYOUT_ASSERT(offsetof(ControlRemapRowEntry, m_groupIndex) == 0x04, CRRE_groupIndex);
DSF_LAYOUT_ASSERT(offsetof(ControlRemapRowEntry, m_actionId) == 0x08, CRRE_actionId);
DSF_LAYOUT_ASSERT(offsetof(ControlRemapRowEntry, m_isPrimary) == 0x0C, CRRE_isPrimary);
DSF_LAYOUT_ASSERT(sizeof(ControlRemapRowEntry) == 0x10, CRRE_size);

extern ControlRemapRowEntry *g_ControlRemapPageRowTables[2]; // 0x014474CC
extern InputControlSetManager g_InputControlSetManagerA;     // 0x01209E98

struct ControlRemapperExt : public ControlRemapper {
    const char *GetAssignedButton(int32_t deviceType, uint32_t rowIndex) const;     // 0x008627D0
    uint32_t GetAssignedButtonIcon(int32_t deviceType, uint32_t rowIndex) const;    // 0x00862820
};

DSF_LAYOUT_ASSERT(sizeof(ControlRemapperExt) == 0x20, ControlRemapperExt_size);

// =========================================================================
// 8, 9, 10, 11, 12. InputControlMap & InputControlSlot
// (0x00862E30, 0x00862E80, 0x00862ED0, 0x00863450, 0x00863490)
// Layout matches decomp/include/world/WorldStreaming.h & InputControlSlot.h
// =========================================================================

extern float __cdecl InputControlDesc_Evaluate(
    const uint8_t **descCursor, uint32_t contextParam, int32_t padHandle, int32_t sensitivityMode); // 0x00863350

struct InputControlSlotOps : public InputControlSlot {
    __declspec(noinline) void Update(const uint8_t **descCursor, uint32_t contextParam);        // 0x00863450
    __declspec(noinline) void LatchIfActive(const uint8_t **descCursor, uint32_t contextParam); // 0x00863490
};

DSF_LAYOUT_ASSERT(sizeof(InputControlSlotOps) == 0x14, ICSO_size);

struct InputControlSlotArray {
    InputControlSlotOps m_items[256]; // +0x0000..+0x13FF
    uint32_t            m_count;      // +0x1400

    __forceinline InputControlSlotOps *Begin() { return m_items; }
    __forceinline InputControlSlotOps *End() { return m_items + m_count; }
};

DSF_LAYOUT_ASSERT(offsetof(InputControlSlotArray, m_count) == 0x1400, ICSA_count);
DSF_LAYOUT_ASSERT(sizeof(InputControlSlotArray) == 0x1404, ICSA_size);

struct InputControlDescTable {
    int32_t m_count;   // +0x00
    uint8_t m_data[1]; // +0x04
};

DSF_LAYOUT_ASSERT(offsetof(InputControlDescTable, m_data) == 0x04, ICDT_data);

class InputControlMap {
public:
    uint32_t               m_field00;       // +0x0000
    uint32_t               m_field04;       // +0x0004
    InputControlDescTable *m_descTable;     // +0x0008
    uint32_t               m_contextParam;  // +0x000C
    InputControlSlotArray  m_slots;         // +0x0010..+0x1413

    void UpdateAll();                       // 0x00862E30
    void LatchAllActive();                  // 0x00862E80
    void SetAllEnabled(bool8_t enabled);    // 0x00862ED0
};

DSF_LAYOUT_ASSERT(offsetof(InputControlMap, m_descTable) == 0x0008, ICM_descTable);
DSF_LAYOUT_ASSERT(offsetof(InputControlMap, m_contextParam) == 0x000C, ICM_contextParam);
DSF_LAYOUT_ASSERT(offsetof(InputControlMap, m_slots) == 0x0010, ICM_slots);
DSF_LAYOUT_ASSERT(sizeof(InputControlMap) == 0x1414, ICM_size);

// =========================================================================
// 13. ShiftRenderService (0x00866710)
// =========================================================================

extern void __cdecl Engine_DestroyServiceSlotVirtual4(int32_t slotIndex); // 0x008665C0

class ShiftRenderService {
public:
    void **m_vftable; // +0x00
    void  *m_field04; // +0x04

    void Stop(void *context); // 0x00866710
};

DSF_LAYOUT_ASSERT(offsetof(ShiftRenderService, m_field04) == 0x04, SRS_field04);
DSF_LAYOUT_ASSERT(sizeof(ShiftRenderService) == 0x08, SRS_size);

// =========================================================================
// 14, 15, 16, 17. ObjectPool & ClassFactory
// (0x00869DA0, 0x00869DF0, 0x00869E30, 0x0086A4C0)
// Layout matches build/spike/000F1854/spike.h (ObjectPoolSlot sizeof == 0x18)
// =========================================================================

extern ClassCreatorTable *g_ServiceCreatorTable;          // 0x01449848
extern ClassCreatorTable * __cdecl ServiceCreatorTable_Create(); // 0x0086A420


// =========================================================================
// 18, 19, 20. ErrorService (0x0086A760, 0x0086A7B0, 0x0086A800)
// Layout matches symbols/fields.jsonl (dsf_ErrorService sizeof == 0x0C)
// =========================================================================

class IErrorSink {
public:
    virtual ~IErrorSink() {}
    virtual bool8_t Init() = 0;   // +0x04
    virtual void Shutdown() = 0;  // +0x08
};

typedef void (__cdecl *AssertHandlerFn)();

extern IErrorSink *g_ActiveErrorSink;             // 0x0144B860
extern IErrorSink *g_DefaultErrorSink;            // 0x0144B878
extern AssertHandlerFn *g_AssertHandlerCallbackSlotPtr; // 0x0118F93C

extern IErrorSink * __cdecl DefaultErrorSink_GetSingleton();         // 0x0086A8C0
extern AssertHandlerFn * __cdecl NetworkController_GetAssertHandlerSlot(); // 0x004EAB90
extern void __cdecl ErrorService_AssertHandler();                    // 0x0086A5E0

extern void *g_ErrorService_Vtable[];                                // 0x00E39558

class ErrorService {
public:
    void          **m_vftable;         // +0x00
    AssertHandlerFn m_savedAssertHook; // +0x04
    bool8_t         m_isInitialized;   // +0x08
    uint8_t         m_pad_09[3];       // +0x09..+0x0B

    ~ErrorService();                   // 0x0086A7B0
    void Shutdown();                   // 0x0086A760
    void InitDefault();                // 0x0086A800
};

DSF_LAYOUT_ASSERT(offsetof(ErrorService, m_vftable) == 0x00, ES_vftable);
DSF_LAYOUT_ASSERT(offsetof(ErrorService, m_savedAssertHook) == 0x04, ES_savedHook);
DSF_LAYOUT_ASSERT(offsetof(ErrorService, m_isInitialized) == 0x08, ES_isInit);
DSF_LAYOUT_ASSERT(sizeof(ErrorService) == 0x0C, ES_size);

#endif // DSF_COMMON_INPUT_FACTORY_LEAVES_H
