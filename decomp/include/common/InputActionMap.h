#ifndef DSF_DECOMP_COMMON_INPUT_ACTION_MAP_H
#define DSF_DECOMP_COMMON_INPUT_ACTION_MAP_H

#include "dsf_decomp.h"
#include <stddef.h>

// Slots +8 and +C are inferred from the update loop at 0x00861800.
class IInputActionEvaluator {
public:
    virtual ~IInputActionEvaluator() {}
    virtual float GetValue() const = 0; // +0x04
    virtual void Update() = 0;          // +0x08
};

class IDigitalInputActionEvaluator : public IInputActionEvaluator {
public:
    virtual bool IsPressed() = 0;       // +0x0C
};

struct InputEvaluatorPtrArray {
    IInputActionEvaluator *entries[128];
    uint32_t count;

    InputEvaluatorPtrArray() : count(0) {}
    ~InputEvaluatorPtrArray();

private:
    InputEvaluatorPtrArray(const InputEvaluatorPtrArray &);
    InputEvaluatorPtrArray &operator=(const InputEvaluatorPtrArray &);
};

struct InputActionLink {
    InputActionLink *prev;
    InputActionLink *next;
};

struct InputActionUncachedNode : InputActionLink {
    int32_t key;
    IInputActionEvaluator *value;
};

struct InputActionDigitalNode : InputActionLink {
    int32_t key;
    IDigitalInputActionEvaluator *value;
    bool8_t prevPressed;
    uint8_t padding[3];
};

struct InputActionRange {
    InputActionLink *first;
    InputActionLink *second;
};

template<class Node, int Size> struct InputActionPool {
    Node *freeHead;
    uint32_t freeCount;
    uint32_t activeCount;
    Node nodes[Size];
    InputActionLink sentinel;

    InputActionPool() : freeHead(nodes), freeCount(0), activeCount(0) {
        sentinel.next = &sentinel;
        sentinel.prev = &sentinel;
    }

    InputActionRange *EqualRange(InputActionRange *out, const int32_t &key);
};
typedef InputActionPool<InputActionDigitalNode, 128> InputActionDigitalPool;
typedef InputActionPool<InputActionUncachedNode, 128> InputActionUncachedPool;

struct DigitalActionState;
struct InputActionHandle;

// ClassFactory 0x0B. The constructor at 0x00861C90 initializes the three
// pool sentinels and the counts following the two evaluator arrays.
class InputActionMap {
public:
    InputActionDigitalPool m_actionPool0;      // +0x0000
    uint8_t  m_pad_A14[4];              // +0x0A14
    InputActionUncachedPool m_actionPool1;      // +0x0A18
    uint8_t  m_pad_122C[4];             // +0x122C
    InputActionUncachedPool m_actionPool2;      // +0x1230 composite bindings (digital evaluators)
    uint8_t  m_pad_1A44[4];             // +0x1A44
    void    *m_actionProfileObj;        // +0x1A48
    void    *m_actionRemapService;      // +0x1A4C
    void    *m_inputPadHandle;          // +0x1A50
    InputEvaluatorPtrArray m_ownedDigitalEvals; // +0x1A54, count +0x1C54
    InputEvaluatorPtrArray m_ownedAnalogEvals;  // +0x1C58, count +0x1E58

    InputActionMap();
    ~InputActionMap();
    void Init(uint32_t localId, uint32_t contextClassId);
    void Update();
    DigitalActionState GetDigitalAction(uint32_t actionId);
    InputActionHandle FindAction(uint32_t actionId);
    int32_t IsActionJustReleased(uint32_t actionId);

private:
    InputActionMap(const InputActionMap &);
    InputActionMap &operator=(const InputActionMap &);
};

#define INPUT_MAP_STATIC_ASSERT(cond, name) typedef char assert_input_map_##name[(cond) ? 1 : -1]
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionDigitalNode, value) == 0x0C, digital_evaluator);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionDigitalNode, prevPressed) == 0x10, digital_state);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionUncachedNode, value) == 0x0C, analog_evaluator);
INPUT_MAP_STATIC_ASSERT(sizeof(InputActionRange) == 8, range_size);
INPUT_MAP_STATIC_ASSERT(sizeof(InputActionLink) == 0x8, link_size);
INPUT_MAP_STATIC_ASSERT(sizeof(InputActionDigitalNode) == 0x14, digital_node_size);
INPUT_MAP_STATIC_ASSERT(sizeof(InputActionUncachedNode) == 0x10, analog_node_size);
INPUT_MAP_STATIC_ASSERT(sizeof(InputActionDigitalPool) == 0xA14, digital_pool_size);
INPUT_MAP_STATIC_ASSERT(sizeof(InputActionUncachedPool) == 0x814, analog_pool_size);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionDigitalPool, nodes) == 0xC, digital_nodes);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionUncachedPool, nodes) == 0xC, analog_nodes);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionDigitalPool, sentinel) == 0xA0C, digital_sentinel);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionUncachedPool, sentinel) == 0x80C, analog_sentinel);
INPUT_MAP_STATIC_ASSERT(offsetof(InputEvaluatorPtrArray, count) == 0x200, evaluator_array_count);
INPUT_MAP_STATIC_ASSERT(sizeof(InputEvaluatorPtrArray) == 0x204, evaluator_array_size);
INPUT_MAP_STATIC_ASSERT(sizeof(InputActionMap) == 0x1E5C, size);
INPUT_MAP_STATIC_ASSERT(__alignof(InputActionMap) == 4, align);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_actionPool0) == 0x0000, pool0);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_actionPool1) == 0x0A18, pool1);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_actionPool2) == 0x1230, pool2);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_actionProfileObj) == 0x1A48, profile);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_actionRemapService) == 0x1A4C, remap);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_inputPadHandle) == 0x1A50, pad_handle);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_ownedDigitalEvals) == 0x1A54, digital);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_ownedDigitalEvals) + offsetof(InputEvaluatorPtrArray, count) == 0x1C54, digital_count);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_ownedAnalogEvals) == 0x1C58, analog);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_ownedAnalogEvals) + offsetof(InputEvaluatorPtrArray, count) == 0x1E58, analog_count);
INPUT_MAP_STATIC_ASSERT(sizeof(((InputActionMap *)0)->m_ownedDigitalEvals.entries) == 0x200, digital_storage);
INPUT_MAP_STATIC_ASSERT(sizeof(((InputActionMap *)0)->m_ownedAnalogEvals.entries) == 0x200, analog_storage);
#undef INPUT_MAP_STATIC_ASSERT

#endif // DSF_DECOMP_COMMON_INPUT_ACTION_MAP_H
