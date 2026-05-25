/*
 * fcfs.c - First Come First Serve (non-preemptive)
 * Processes run in order of arrival time.
 */

#include "scheduler.h"

static void addIdleSlice(GanttTimeline *timeline, int fromTime, int toTime) {
    int t;
    for (t = fromTime; t < toTime; t++) {
        ganttAddUnit(timeline, GANTT_IDLE_PID);
    }
}

static void runProcessSlice(Process list[], int index, int *currentTime,
                            GanttTimeline *timeline) {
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
}

int runFCFS(Process list[], int count, SimulationSummary *summary,
            GanttTimeline *timeline) {
    int currentTime = 0;
    int i;
    int busyTime = 0;

    if (count <= 0) {
        return 0;
    }

    ganttInit(timeline);
    sortProcessesByArrival(list, count);

    for (i = 0; i < count; i++) {
        if (currentTime < list[i].arrivalTime) {
            addIdleSlice(timeline, currentTime, list[i].arrivalTime);
            currentTime = list[i].arrivalTime;
        }
        runProcessSlice(list, i, &currentTime, timeline);
        busyTime += list[i].burstTime;
    }

    finalizeProcessMetrics(list, count);
    sortProcessesByPid(list, count);
    buildSimulationSummary(list, count, currentTime, busyTime,
                           "FCFS (First Come First Serve)", summary);
    return 1;
}
