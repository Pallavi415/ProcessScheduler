/*
 * priority.c - Priority scheduling (non-preemptive and preemptive)
 * Lower priority number = higher priority.
 */

#include "scheduler.h"

static int allCompletedNP(const Process list[], int count) {
    int i;
    for (i = 0; i < count; i++) {
        if (list[i].remainingTime > 0) {
            return 0;
        }
    }
    return 1;
}

static int allCompletedP(const Process list[], int count) {
    int i;
    for (i = 0; i < count; i++) {
        if (list[i].remainingTime > 0) {
            return 0;
        }
    }
    return 1;
}

static int nextArrivalTime(const Process list[], int count, int afterTime) {
    int i;
    int next = -1;
    for (i = 0; i < count; i++) {
        if (list[i].remainingTime > 0 && list[i].arrivalTime > afterTime) {
            if (next == -1 || list[i].arrivalTime < next) {
                next = list[i].arrivalTime;
            }
        }
    }
    return next;
}

static int pickHighestPriorityNP(const Process list[], int count, int currentTime) {
    int i;
    int best = -1;

    for (i = 0; i < count; i++) {
        if (list[i].completionTime < 0 && list[i].arrivalTime <= currentTime) {
            if (best == -1 ||
                list[i].priority < list[best].priority ||
                (list[i].priority == list[best].priority &&
                 list[i].arrivalTime < list[best].arrivalTime)) {
                best = i;
            }
        }
    }
    return best;
}

static int pickHighestPriorityP(const Process list[], int count, int currentTime) {
    int i;
    int best = -1;

    for (i = 0; i < count; i++) {
        if (list[i].remainingTime > 0 && list[i].arrivalTime <= currentTime) {
            if (best == -1 ||
                list[i].priority < list[best].priority ||
                (list[i].priority == list[best].priority &&
                 list[i].arrivalTime < list[best].arrivalTime)) {
                best = i;
            }
        }
    }
    return best;
}

static void runWholeBurst(Process list[], int index, int *currentTime,
                          GanttTimeline *timeline, int *busyTime) {
    int u;
    Process *p = &list[index];

    if (!p->started) {
        p->responseTime = *currentTime - p->arrivalTime;
        p->started = 1;
    }

    for (u = 0; u < p->burstTime; u++) {
        ganttAddUnit(timeline, p->pid);
        (*currentTime)++;
    }

    p->completionTime = *currentTime;
    p->remainingTime = 0;
    *busyTime += p->burstTime;
}

int runPriorityNonPreemptive(Process list[], int count, SimulationSummary *summary,
                             GanttTimeline *timeline) {
    int currentTime = 0;
    int busyTime = 0;
    int chosen;
    int nextArr;
    int t;

    if (count <= 0) {
        return 0;
    }

    ganttInit(timeline);

    while (!allCompletedNP(list, count)) {
        chosen = pickHighestPriorityNP(list, count, currentTime);

        if (chosen == -1) {
            nextArr = nextArrivalTime(list, count, currentTime);
            if (nextArr == -1) {
                break;
            }
            for (t = currentTime; t < nextArr; t++) {
                ganttAddUnit(timeline, GANTT_IDLE_PID);
            }
            currentTime = nextArr;
            continue;
        }

        runWholeBurst(list, chosen, &currentTime, timeline, &busyTime);
    }

    finalizeProcessMetrics(list, count);
    sortProcessesByPid(list, count);
    buildSimulationSummary(list, count, currentTime, busyTime,
                           "Priority (Non-Preemptive)", summary);
    return 1;
}

int runPriorityPreemptive(Process list[], int count, SimulationSummary *summary,
                          GanttTimeline *timeline) {
    int currentTime = 0;
    int busyTime = 0;
    int chosen;
    int nextArr;
    int t;

    if (count <= 0) {
        return 0;
    }

    ganttInit(timeline);

    while (!allCompletedP(list, count)) {
        chosen = pickHighestPriorityP(list, count, currentTime);

        if (chosen == -1) {
            nextArr = nextArrivalTime(list, count, currentTime);
            if (nextArr == -1) {
                break;
            }
            for (t = currentTime; t < nextArr; t++) {
                ganttAddUnit(timeline, GANTT_IDLE_PID);
            }
            currentTime = nextArr;
            continue;
        }

        if (!list[chosen].started) {
            list[chosen].responseTime = currentTime - list[chosen].arrivalTime;
            list[chosen].started = 1;
        }

        ganttAddUnit(timeline, list[chosen].pid);
        list[chosen].remainingTime--;
        busyTime++;
        currentTime++;

        if (list[chosen].remainingTime == 0) {
            list[chosen].completionTime = currentTime;
        }
    }

    finalizeProcessMetrics(list, count);
    sortProcessesByPid(list, count);
    buildSimulationSummary(list, count, currentTime, busyTime,
                           "Priority (Preemptive)", summary);
    return 1;
}
