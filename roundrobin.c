/*
 * roundrobin.c - Round Robin with time quantum (preemptive)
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

static void enqueueArrivals(Process list[], int count, int currentTime,
                            int queue[], int *rear, int inQueue[], int currentIdx) {
    int i;
    for (i = 0; i < count; i++) {
        // THE FIX: Check that 'i' is not the currently executing process
        if (i != currentIdx && list[i].remainingTime > 0 && list[i].arrivalTime <= currentTime && !inQueue[i]) {
            queue[(*rear) % RR_QUEUE_SIZE] = i;
            (*rear)++;
            inQueue[i] = 1;
        }
    }
}
int runRoundRobin(Process list[], int count, int quantum,
                  SimulationSummary *summary, GanttTimeline *timeline) {
    int queue[RR_QUEUE_SIZE];
    int front = 0;
    int rear = 0;
    int inQueue[MAX_PROCESSES];
    int currentTime = 0;
    int busyTime = 0;
    int i;
    int idx;
    int slice;
    int u;
    int nextArr;
    int t;

    if (count <= 0 || quantum < MIN_TIME_QUANTUM) {
        return 0;
    }

    ganttInit(timeline);
    for (i = 0; i < count; i++) {
        inQueue[i] = 0;
    }

    while (!allCompleted(list, count)) {
        enqueueArrivals(list, count, currentTime, queue, &rear, inQueue, -1);

        if (front == rear) {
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

        idx = queue[front % RR_QUEUE_SIZE];
        front++;
        inQueue[idx] = 0;

        if (!list[idx].started) {
            list[idx].responseTime = currentTime - list[idx].arrivalTime;
            list[idx].started = 1;
        }

        slice = (list[idx].remainingTime < quantum) ?
                list[idx].remainingTime : quantum;

        for (u = 0; u < slice; u++) {
            ganttAddUnit(timeline, list[idx].pid);
            list[idx].remainingTime--;
            busyTime++;
            currentTime++;

            if (list[idx].remainingTime == 0) {
                list[idx].completionTime = currentTime;
            }

            /* New arrivals during this slice join the ready queue */
            enqueueArrivals(list, count, currentTime, queue, &rear, inQueue, idx);
        }

        if (list[idx].remainingTime > 0) {
            queue[rear % RR_QUEUE_SIZE] = idx;
            rear++;
            inQueue[idx] = 1;
        }
    }

    finalizeProcessMetrics(list, count);
    sortProcessesByPid(list, count);
    buildSimulationSummary(list, count, currentTime, busyTime,
                           "Round Robin", summary);
    return 1;
}
