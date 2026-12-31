#ifndef AI_BEHAVIOUR_TREE_LEAVES_H
#define AI_BEHAVIOUR_TREE_LEAVES_H
#include "common/dsf_base.h"

class AIVehicleController;
struct AIBTCondition {
    virtual ~AIBTCondition();
    virtual bool Evaluate() = 0;
    virtual void Reserved08() = 0;
    virtual void Start() = 0;

    AIVehicleController *controller;
    void InitControllerPtr46BB00(AIVehicleController *);
    void InitIsNearEndOfRoute(AIVehicleController *);
    void InitNotPastStopTarget(AIVehicleController *);
    void InitOnRouteWithinRoadWidth(AIVehicleController *);
    void InitIsOutsideRoadBounds(AIVehicleController *);
    void InitControllerPtr54(AIVehicleController *);
    void InitControllerPtr46D8D0(AIVehicleController *);
    void InitWithinStopRadius(AIVehicleController *);
};

struct AIBTCondOffRoute : AIBTCondition {
    void InitIsOffRouteOrWrongWay(AIVehicleController *);
};

struct AIBTCondFlagMask {
    void **vftable;
    AIVehicleController *controller;
    uint32_t flagMask;
    void InitFlagMask(AIVehicleController *, uint32_t);
};

struct AIBTCondRouteTail {
    void **vftable;
    AIVehicleController *controller;
    int tailOffset;
    void InitTargetPastRouteTail(AIVehicleController *, int);
    void InitIsRouteTailNodeValid(AIVehicleController *, int);
};

struct AIBTCondRouteCount {
    void **vftable;
    AIVehicleController *controller;
    uint8_t minNodes;
    void Init(AIVehicleController *, uint8_t);
};
DSF_LAYOUT_ASSERT(offsetof(AIBTCondition, controller) == 4, aibt_controller_offset);
DSF_LAYOUT_ASSERT(offsetof(AIBTCondFlagMask, flagMask) == 8, aibt_flag_mask_offset);
DSF_LAYOUT_ASSERT(offsetof(AIBTCondRouteTail, tailOffset) == 8, aibt_tail_offset);
DSF_LAYOUT_ASSERT(offsetof(AIBTCondRouteCount, minNodes) == 8, aibt_count_offset);
enum BTStatus {
    BT_RUNNING = 0,
    BT_SUCCESS = 1,
    BT_FAILURE = 2
};
DSF_LAYOUT_ASSERT(sizeof(BTStatus) == 4, aibt_status_size);

struct AIBTNode;
struct AIBTTree {
    void **vftable;
    AIVehicleController *controller;
    AIBTNode *rootNode;
    AIBTNode *currentNode;

    bool HasNoRootNode() const;
    uint32_t IsRunning() const;
    int32_t Update(float dt);
    bool8_t Start();
    void Restart();
};
DSF_LAYOUT_ASSERT(offsetof(AIBTTree, rootNode) == 8, aibt_tree_root);

struct AIBTNode {
    virtual ~AIBTNode();
    virtual void Init(AIBTTree *tree);
    __declspec(noinline) virtual void Shutdown();
    virtual bool8_t Start();
    virtual bool8_t Stop();
    virtual void Reserved14() = 0;
    virtual BTStatus Tick(float dt) = 0;

    AIBTTree *ownerTree;
    AIBTNode * volatile parent;
    bool8_t isInitialized;
    bool8_t isActive;
};
DSF_LAYOUT_ASSERT(offsetof(AIBTTree, currentNode) == 12, aibt_tree_active);
DSF_LAYOUT_ASSERT(offsetof(AIBTNode, ownerTree) == 4, aibt_node_owner);
DSF_LAYOUT_ASSERT(offsetof(AIBTNode, parent) == 8, aibt_node_parent);
DSF_LAYOUT_ASSERT(offsetof(AIBTNode, isInitialized) == 12, aibt_node_initialized);
DSF_LAYOUT_ASSERT(offsetof(AIBTNode, isActive) == 13, aibt_node_active);

struct AIBTDecoratorNode : AIBTNode {
    AIBTNode *child;
};

struct AIBTConditionalExecNode : AIBTDecoratorNode {
    AIBTCondition *condition;
    virtual BTStatus Tick(float dt);
};

struct AIBTTimedLoopNode : AIBTDecoratorNode {
    float remainingTime;
    virtual BTStatus Tick(float dt);
};

struct AIBTSelector : AIBTNode {
    AIBTNode *children[7];
    uint32_t childCount;
    AIBTNode **currentChild;
    virtual bool8_t Start();
};

struct AIBTConditionLeafNode : AIBTNode {
    AIBTCondition *condition;
    virtual bool8_t Start();
};

struct AIBTSequenceWithFallback : AIBTDecoratorNode {
    AIBTCondition *entryCondition;
    AIBTCondition *continueCondition;
    AIBTNode *fallbackChild;
    bool8_t primaryStarted;
    bool8_t fallbackActive;
    virtual bool8_t Start();
    virtual BTStatus Tick(float dt);
};

DSF_LAYOUT_ASSERT(sizeof(AIBTNode) == 0x10, aibt_node_size);
DSF_LAYOUT_ASSERT(offsetof(AIBTDecoratorNode, child) == 0x10, aibt_decorator_child);
DSF_LAYOUT_ASSERT(offsetof(AIBTConditionalExecNode, condition) == 0x14, aibt_exec_condition);
DSF_LAYOUT_ASSERT(offsetof(AIBTTimedLoopNode, remainingTime) == 0x14, aibt_loop_remaining);
DSF_LAYOUT_ASSERT(offsetof(AIBTSelector, children) == 0x10, aibt_selector_children);
DSF_LAYOUT_ASSERT(offsetof(AIBTSelector, currentChild) == 0x30, aibt_selector_cursor);
DSF_LAYOUT_ASSERT(offsetof(AIBTConditionLeafNode, condition) == 0x10, aibt_leaf_condition);
DSF_LAYOUT_ASSERT(offsetof(AIBTSequenceWithFallback, entryCondition) == 0x14, aibt_fallback_entry);
DSF_LAYOUT_ASSERT(offsetof(AIBTSequenceWithFallback, continueCondition) == 0x18, aibt_fallback_continue);
DSF_LAYOUT_ASSERT(offsetof(AIBTSequenceWithFallback, primaryStarted) == 0x20, aibt_fallback_started);
DSF_LAYOUT_ASSERT(offsetof(AIBTSequenceWithFallback, fallbackActive) == 0x21, aibt_fallback_active);

struct AIBTConditionalLoopNode : AIBTDecoratorNode {
    AIBTCondition *condition;
    bool8_t checkBeforeFirst;
    bool8_t forceOnce;
    bool8_t hasExecuted;
    bool8_t precheckFirstOnly;

    virtual BTStatus Tick(float dt);
};

struct AIBTTimerNode : AIBTNode {
    float remainingTime;
    float duration;

    virtual bool8_t Start();
};

struct AIBTUpdateDynamicPath : AIBTNode {
    void **callbackVftable;
    BTStatus asyncStatus;
    int32_t jobHandle;
    bool8_t requestFlag;

    virtual bool8_t Start();
};

struct AIBTNestedBehaviour {
    virtual ~AIBTNestedBehaviour();
    virtual void Reserved04() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved0C() = 0;
    virtual bool8_t Start() = 0;
    virtual void Stop() = 0;
};

struct AIBTExecuteBehaviour : AIBTNode {
    AIBTNestedBehaviour *behaviour;

    virtual bool8_t Start();
    virtual bool8_t Stop();
};

DSF_LAYOUT_ASSERT(offsetof(AIBTConditionalLoopNode, condition) == 0x14, loop_condition);
DSF_LAYOUT_ASSERT(offsetof(AIBTConditionalLoopNode, checkBeforeFirst) == 0x18, loop_check_first);
DSF_LAYOUT_ASSERT(offsetof(AIBTConditionalLoopNode, forceOnce) == 0x19, loop_force_once);
DSF_LAYOUT_ASSERT(offsetof(AIBTConditionalLoopNode, hasExecuted) == 0x1A, loop_executed);
DSF_LAYOUT_ASSERT(offsetof(AIBTConditionalLoopNode, precheckFirstOnly) == 0x1B, loop_precheck);
DSF_LAYOUT_ASSERT(offsetof(AIBTSequenceWithFallback, fallbackChild) == 0x1C, fallback_child);
DSF_LAYOUT_ASSERT(offsetof(AIBTTimerNode, remainingTime) == 0x10, bt_timer_remaining);
DSF_LAYOUT_ASSERT(offsetof(AIBTTimerNode, duration) == 0x14, bt_timer_duration);
DSF_LAYOUT_ASSERT(offsetof(AIBTUpdateDynamicPath, asyncStatus) == 0x14, bt_dynamic_status);
DSF_LAYOUT_ASSERT(offsetof(AIBTUpdateDynamicPath, jobHandle) == 0x18, bt_dynamic_handle);
DSF_LAYOUT_ASSERT(offsetof(AIBTExecuteBehaviour, behaviour) == 0x10, bt_nested_behaviour);

struct ActiveLifeBTComposite : AIBTNode {
    virtual void Shutdown();
    virtual void Reserved1C() = 0;
    virtual void Reserved20() = 0;
    virtual void ClearChildren() = 0;
};

#endif
