#ifndef DSF_CORE_FRAME_SCHEDULER_H
#define DSF_CORE_FRAME_SCHEDULER_H

class ScheduledTask;
class FrameSchedulerTaskBase;

class FrameScheduler {
public:
    void RegisterTask(ScheduledTask *task, float rateHz);
    void UnregisterTask(ScheduledTask *task);
    void RegisterTask(FrameSchedulerTaskBase *task, float priority);
    void UnregisterTask(FrameSchedulerTaskBase *task);
};

#endif // DSF_CORE_FRAME_SCHEDULER_H
