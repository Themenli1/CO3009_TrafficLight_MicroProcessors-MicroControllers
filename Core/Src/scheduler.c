#include "scheduler.h"

static sTask    SCH_tasks_G[SCH_MAX_TASKS];
static uint32_t SCH_count = 0;
static uint32_t next_task_id = 1;

void SCH_Init(void) {
    SCH_count = 0;
    next_task_id = 1;
    for (uint32_t i = 0; i < SCH_MAX_TASKS; i++) {
        SCH_tasks_G[i].pTask  = 0;
        SCH_tasks_G[i].Delay  = 0;
        SCH_tasks_G[i].Period = 0;
        SCH_tasks_G[i].RunMe  = 0;
        SCH_tasks_G[i].TaskID = 0;
    }
}

uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD) {
    if (pFunc == 0 || SCH_count >= SCH_MAX_TASKS) {
        return 0;
    }

    uint32_t idx = 0;
    uint32_t sum_delay = 0;

    while (idx < SCH_count && (sum_delay + SCH_tasks_G[idx].Delay) <= DELAY) {
        sum_delay += SCH_tasks_G[idx].Delay;
        idx++;
    }

    uint32_t rel_delay = DELAY - sum_delay;

    for (uint32_t i = SCH_count; i > idx; i--) {
        SCH_tasks_G[i] = SCH_tasks_G[i - 1];
    }

    if (idx < SCH_count) {
        SCH_tasks_G[idx + 1].Delay -= rel_delay;
    }

    uint32_t id = next_task_id++;
    if (next_task_id == 0) next_task_id = 1;

    SCH_tasks_G[idx].pTask  = pFunc;
    SCH_tasks_G[idx].Delay  = rel_delay;
    SCH_tasks_G[idx].Period = PERIOD;
    SCH_tasks_G[idx].RunMe  = (rel_delay == 0) ? 1 : 0;
    SCH_tasks_G[idx].TaskID = id;

    SCH_count++;
    return id;
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    for (uint32_t idx = 0; idx < SCH_count; idx++) {
        if (SCH_tasks_G[idx].TaskID == taskID) {
            if (idx + 1 < SCH_count) {
                SCH_tasks_G[idx + 1].Delay += SCH_tasks_G[idx].Delay;
            }
            for (uint32_t i = idx; i + 1 < SCH_count; i++) {
                SCH_tasks_G[i] = SCH_tasks_G[i + 1];
            }
            SCH_count--;
            SCH_tasks_G[SCH_count].pTask  = 0;
            SCH_tasks_G[SCH_count].Delay  = 0;
            SCH_tasks_G[SCH_count].Period = 0;
            SCH_tasks_G[SCH_count].RunMe  = 0;
            SCH_tasks_G[SCH_count].TaskID = 0;
            return 1;
        }
    }
    return 0;
}

void SCH_Update(void) {
    if (SCH_count == 0) return;
    if (SCH_tasks_G[0].Delay > 0) SCH_tasks_G[0].Delay--;
    if (SCH_tasks_G[0].Delay == 0) SCH_tasks_G[0].RunMe = 1;
}

void SCH_Dispatch_Tasks(void) {
    while (SCH_count > 0 && SCH_tasks_G[0].RunMe == 1) {
        sTask current = SCH_tasks_G[0];

        /* Remove head task */
        for (uint32_t i = 0; i + 1 < SCH_count; i++) {
            SCH_tasks_G[i] = SCH_tasks_G[i + 1];
        }
        SCH_count--;

        if (current.pTask != 0) {
            current.pTask();
        }

        if (current.Period > 0) {
            SCH_Add_Task(current.pTask, current.Period, current.Period);
        }
    }
}
