#include "common/InputEvaluators.h"

// FUNCTION: DRIVER 0x00862020 SIZE 0x17
bool InputEvaluatorView::IsPressed() {
    return evaluatedValue > 0.0f;
}

// FUNCTION: DRIVER 0x00862040 SIZE 4
float InputEvaluatorView::GetValue() const {
    return evaluatedValue;
}
