/*
 * sjf.c - Shortest Job First (non-preemptive)
 * Among arrived processes, run the one with smallest burst time.
 */

#include "scheduler.h"

static int allCompleted(const Process list[], int count) {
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

static int pickShortestJob(const Process list[], int count, int currentTime) {
    int i;
    int best = -1;

    for (i = 0; i < count; i++) {
        if (list[i].remainingTime > 0 && list[i].arrivalTime <= currentTime) {
            if (best == -1 ||
                list[i].burstTime < list[best].burstTime ||
                (list[i].burstTime == list[best].burstTime &&
                 list[i].arrivalTime < list[best].arrivalTime)) {
                best = i;
            }
        }
    }
    return best;
}

static void runChosen(Process list[], int index, int *currentTime,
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

int runSJF(Process list[], int count, SimulationSummary *summary,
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

    while (!allCompleted(list, count)) {
        chosen = pickShortestJob(list, count, currentTime);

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

        runChosen(list, chosen, &currentTime, timeline, &busyTime);
    }

    finalizeProcessMetrics(list, count);
    sortProcessesByPid(list, count);
    buildSimulationSummary(list, count, currentTime, busyTime,
                           "SJF (Non-Preemptive)", summary);
    return 1;
}
