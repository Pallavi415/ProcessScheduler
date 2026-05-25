/*
 * srtf.c - Shortest Remaining Time First (preemptive SJF)
 * At each time unit, run the arrived process with smallest remaining time.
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

static int pickShortestRemaining(const Process list[], int count, int currentTime) {
    int i;
    int best = -1;

    for (i = 0; i < count; i++) {
        if (list[i].remainingTime > 0 && list[i].arrivalTime <= currentTime) {
            if (best == -1 ||
                list[i].remainingTime < list[best].remainingTime ||
                (list[i].remainingTime == list[best].remainingTime &&
                 list[i].arrivalTime < list[best].arrivalTime)) {
                best = i;
            }
        }
    }
    return best;
}

int runSRTF(Process list[], int count, SimulationSummary *summary,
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
        chosen = pickShortestRemaining(list, count, currentTime);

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
                           "SRTF (Preemptive SJF)", summary);
    return 1;
}
