#ifndef DSF_DECOMP_COMMON_INPUT_EVALUATORS_H
#define DSF_DECOMP_COMMON_INPUT_EVALUATORS_H

#include "common/InputActionMap.h"
#include "profile/InputControlSlot.h"
#include <stddef.h>

// The inherited interface supplies the vptr and defines virtual slot order.
// Update remains pure virtual until its target for each vtable is established.
class InputEvaluator_LogicalAnd : public IDigitalInputActionEvaluator {
public:
    InputControlSlot *slot_a; // +0x04
    InputControlSlot *slot_b; // +0x08

    virtual float GetValue() const;
    virtual bool IsPressed();
};

class InputEvaluatorView : public IDigitalInputActionEvaluator {
public:
    uint32_t descriptorWord0;
    uint32_t descriptorWord1;
    float evaluatedValue;
    virtual float GetValue() const;
    virtual void Update();
    virtual bool IsPressed();
};

#define INPUT_EVALUATOR_STATIC_ASSERT(cond, name) typedef char assert_input_evaluator_##name[(cond) ? 1 : -1]
INPUT_EVALUATOR_STATIC_ASSERT(offsetof(InputEvaluatorView, evaluatedValue) == 0x0C, view_value);
INPUT_EVALUATOR_STATIC_ASSERT(sizeof(InputEvaluator_LogicalAnd) == 0x0C, and_size);
INPUT_EVALUATOR_STATIC_ASSERT(offsetof(InputEvaluator_LogicalAnd, slot_a) == 0x04, and_slot_a);
INPUT_EVALUATOR_STATIC_ASSERT(offsetof(InputEvaluator_LogicalAnd, slot_b) == 0x08, and_slot_b);
#undef INPUT_EVALUATOR_STATIC_ASSERT

#endif
