/*
 * utilities.c - Shared helper functions for input, validation, and display
 */

#include "scheduler.h"

/* Clear leftover characters from stdin after scanf */
void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard */
    }
}

/* Read an integer within [minVal, maxVal]; re-prompt until valid */
int readIntInRange(const char *prompt, int minVal, int maxVal) {
    int value;
    int readOk;

    while (1) {
        printf("%s", prompt);
        readOk = scanf("%d", &value);
        clearInputBuffer();

        if (readOk != 1) {
            printf("  Invalid input. Please enter a whole number.\n");
            continue;
        }
        if (value < minVal || value > maxVal) {
            printf("  Value must be between %d and %d.\n", minVal, maxVal);
            continue;
        }
        return value;
    }
}

/* Read 1 for yes, 0 for no */
int readYesNo(const char *prompt) {
    return readIntInRange(prompt, 0, 1);
}

void pauseForEnter(void) {
    printf("\nPress Enter to continue...");
    getchar();
}

/* Print a horizontal line of repeated character */
void printLine(char ch, int width) {
    int i;
    for (i = 0; i < width; i++) {
        putchar(ch);
    }
    putchar('\n');
}

void printCenteredTitle(const char *title) {
    int len = (int)strlen(title);
    int pad = (60 - len) / 2;
    int i;

    if (pad < 0) {
        pad = 0;
    }
    printLine('=', 60);
    for (i = 0; i < pad; i++) {
        putchar(' ');
    }
    printf("%s\n", title);
    printLine('=', 60);
}

int validateProcessCount(int count) {
    return (count >= MIN_PROCESSES && count <= MAX_PROCESSES);
}

int validateBurstTime(int burst) {
    return (burst >= MIN_BURST_TIME && burst <= MAX_BURST_TIME);
}

int validateArrivalTime(int arrival) {
    return (arrival >= MIN_ARRIVAL_TIME && arrival <= MAX_ARRIVAL_TIME);
}

int validatePriority(int priority) {
    return (priority >= MIN_PRIORITY && priority <= MAX_PRIORITY);
}

/* Deep copy process array for simulation (metrics reset on working copy) */
void copyProcesses(const Process src[], Process dest[], int count) {
    int i;
    for (i = 0; i < count; i++) {
        dest[i] = src[i];
    }
}

/* Reset completion/TAT/WT/RT and preemptive fields before a new run */
void resetProcessMetrics(Process list[], int count) {
    int i;
    for (i = 0; i < count; i++) {
        list[i].remainingTime = list[i].burstTime;
        list[i].completionTime = -1;
        list[i].turnaroundTime = 0;
        list[i].waitingTime = 0;
        list[i].responseTime = -1;
        list[i].started = 0;
    }
}

/* Bubble sort by arrival time (stable enough for small n) */
void sortProcessesByArrival(Process list[], int count) {
    int i, j;
    Process temp;

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if (list[j].arrivalTime > list[j + 1].arrivalTime) {
                temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
}

/* Bubble sort by PID */
void sortProcessesByPid(Process list[], int count) {
    int i, j;
    Process temp;

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if (list[j].pid > list[j + 1].pid) {
                temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
}

/* -------------------------------------------------------------------------- */
/* Gantt timeline helpers                                                     */
/* -------------------------------------------------------------------------- */

void ganttInit(GanttTimeline *timeline) {
    timeline->length = 0;
}

int ganttAddUnit(GanttTimeline *timeline, int pid) {
    if (timeline->length >= MAX_TIMELINE) {
        return 0;
    }
    timeline->units[timeline->length] = pid;
    timeline->length++;
    return 1;
}

/* Compute TAT and WT after completion times are known */
void finalizeProcessMetrics(Process list[], int count) {
    int i;
    for (i = 0; i < count; i++) {
        list[i].turnaroundTime = list[i].completionTime - list[i].arrivalTime;
        list[i].waitingTime = list[i].turnaroundTime - list[i].burstTime;
        if (list[i].waitingTime < 0) {
            list[i].waitingTime = 0;
        }
    }
}

void buildSimulationSummary(const Process list[], int count, int totalTime,
                            int busyTime, const char *algoName,
                            SimulationSummary *summary) {
    int i;
    double sumWT = 0.0;
    double sumTAT = 0.0;
    double sumRT = 0.0;

    strncpy(summary->algorithmName, algoName, sizeof(summary->algorithmName) - 1);
    summary->algorithmName[sizeof(summary->algorithmName) - 1] = '\0';
    summary->totalSimulationTime = totalTime;

    for (i = 0; i < count; i++) {
        sumWT += list[i].waitingTime;
        sumTAT += list[i].turnaroundTime;
        sumRT += list[i].responseTime;
    }

    if (count > 0) {
        summary->avgWaitingTime = sumWT / count;
        summary->avgTurnaroundTime = sumTAT / count;
        summary->avgResponseTime = sumRT / count;
    } else {
        summary->avgWaitingTime = 0.0;
        summary->avgTurnaroundTime = 0.0;
        summary->avgResponseTime = 0.0;
    }

    if (totalTime > 0) {
        summary->cpuUtilization = (100.0 * busyTime) / totalTime;
        summary->throughput = (double)count / totalTime;
    } else {
        summary->cpuUtilization = 0.0;
        summary->throughput = 0.0;
    }
}

void displayResultTable(const Process list[], int count) {
    int i;

    printf("\n--- Process Results ---\n");
    printLine('-', 88);
    printf("| %-6s | %-6s | %-6s | %-6s | %-6s | %-6s | %-6s |\n",
           "PID", "AT", "BT", "CT", "TAT", "WT", "RT");
    printLine('-', 88);

    for (i = 0; i < count; i++) {
        printf("| %-6d | %-6d | %-6d | %-6d | %-6d | %-6d | %-6d |\n",
               list[i].pid,
               list[i].arrivalTime,
               list[i].burstTime,
               list[i].completionTime,
               list[i].turnaroundTime,
               list[i].waitingTime,
               list[i].responseTime);
    }
    printLine('-', 88);
}

void displaySimulationSummary(const SimulationSummary *summary) {
    printf("\n--- Performance Metrics (%s) ---\n", summary->algorithmName);
    printf("  Average Waiting Time (WT)     : %.2f\n", summary->avgWaitingTime);
    printf("  Average Turnaround Time (TAT) : %.2f\n", summary->avgTurnaroundTime);
    printf("  Average Response Time (RT)      : %.2f\n", summary->avgResponseTime);
    printf("  CPU Utilization               : %.2f%%\n", summary->cpuUtilization);
    printf("  Throughput                    : %.4f processes/time unit\n",
           summary->throughput);
    printf("  Total Simulation Time         : %d\n", summary->totalSimulationTime);
}
