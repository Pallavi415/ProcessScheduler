/*
 * scheduler.h - Core definitions for CPU Process Scheduler
 * All scheduling modules include this header.
 */

#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

/* -------------------------------------------------------------------------- */
/* Limits and constants                                                       */
/* -------------------------------------------------------------------------- */

#define MAX_PROCESSES       50
#define MIN_PROCESSES       1
#define MAX_BURST_TIME      100
#define MIN_BURST_TIME      1
#define MAX_ARRIVAL_TIME    100
#define MIN_ARRIVAL_TIME    0
#define MAX_PRIORITY        10   /* Lower number = higher priority */
#define MIN_PRIORITY        1
#define MAX_TIME_QUANTUM    50
#define MIN_TIME_QUANTUM    1
#define MAX_RANDOM_BURST    20
#define MIN_RANDOM_BURST    1

#define PROGRAM_TITLE       "CPU Process Scheduler Simulator"
#define RESULTS_FILENAME    "scheduler_results.txt"
#define MAX_TIMELINE        10000   /* Max Gantt time units recorded          */
#define GANTT_IDLE_PID      0       /* 0 = CPU idle in Gantt chart            */
#define RR_QUEUE_SIZE       (MAX_PROCESSES * MAX_BURST_TIME)

/* -------------------------------------------------------------------------- */
/* Process structure                                                          */
/* -------------------------------------------------------------------------- */

typedef struct {
    int pid;              /* Process ID (auto-generated)              */
    int arrivalTime;      /* Time when process arrives in ready queue */
    int burstTime;        /* Total CPU time required                  */
    int remainingTime;  /* Remaining CPU time (preemptive algorithms) */
    int completionTime; /* Time when process finishes execution     */
    int turnaroundTime; /* CT - arrivalTime                         */
    int waitingTime;      /* TAT - burstTime                          */
    int responseTime;     /* First run start - arrivalTime            */
    int priority;         /* Lower value = higher priority            */
    int started;          /* 1 after process has received CPU once    */
} Process;

/* -------------------------------------------------------------------------- */
/* Scheduling algorithm identifiers                                           */
/* -------------------------------------------------------------------------- */

typedef enum {
    ALGO_FCFS = 1,
    ALGO_SJF_NON_PREEMPTIVE,
    ALGO_SRTF,
    ALGO_ROUND_ROBIN,
    ALGO_PRIORITY_NON_PREEMPTIVE,
    ALGO_PRIORITY_PREEMPTIVE,
    ALGO_COMPARE_ALL
} Algorithm;

/* -------------------------------------------------------------------------- */
/* Simulation result summary (for comparison / file output)                   */
/* -------------------------------------------------------------------------- */

typedef struct {
    char algorithmName[64];
    double avgWaitingTime;
    double avgTurnaroundTime;
    double avgResponseTime;
    double cpuUtilization;   /* Percentage 0-100 */
    double throughput;       /* Processes per unit time */
    int totalSimulationTime;
} SimulationSummary;

/* One CPU time unit per entry; pid 0 means idle */
typedef struct {
    int units[MAX_TIMELINE];
    int length;
} GanttTimeline;

/* -------------------------------------------------------------------------- */
/* Global process list (defined in scheduler.c)                               */
/* -------------------------------------------------------------------------- */

extern Process processes[MAX_PROCESSES];
extern Process workingCopy[MAX_PROCESSES];
extern int processCount;
extern int nextPid;

/* -------------------------------------------------------------------------- */
/* scheduler.c - Menu and process management                                  */
/* -------------------------------------------------------------------------- */

void runMainMenu(void);
void resetProcessList(void);
int inputProcessesManually(void);
int generateRandomProcesses(void);
void displayInputTable(const Process list[], int count);
void displayResultTable(const Process list[], int count);
void displaySimulationSummary(const SimulationSummary *summary);
int hasValidProcesses(void);
void runAlgorithmSubMenu(void);

/* -------------------------------------------------------------------------- */
/* utilities.c - Input, validation, formatting                                */
/* -------------------------------------------------------------------------- */

void clearInputBuffer(void);
int readIntInRange(const char *prompt, int minVal, int maxVal);
int readYesNo(const char *prompt);
void pauseForEnter(void);
void printLine(char ch, int width);
void printCenteredTitle(const char *title);
int validateProcessCount(int count);
int validateBurstTime(int burst);
int validateArrivalTime(int arrival);
int validatePriority(int priority);
void copyProcesses(const Process src[], Process dest[], int count);
void resetProcessMetrics(Process list[], int count);
int getNextPid(void);
void sortProcessesByArrival(Process list[], int count);
void sortProcessesByPid(Process list[], int count);
void finalizeProcessMetrics(Process list[], int count);
void buildSimulationSummary(const Process list[], int count, int totalTime,
                            int busyTime, const char *algoName,
                            SimulationSummary *summary);
void ganttInit(GanttTimeline *timeline);
int ganttAddUnit(GanttTimeline *timeline, int pid);

/* -------------------------------------------------------------------------- */
/* Algorithm modules (implemented in later phases)                            */
/* -------------------------------------------------------------------------- */

int runFCFS(Process list[], int count, SimulationSummary *summary,
            GanttTimeline *timeline);
int runSJF(Process list[], int count, SimulationSummary *summary,
           GanttTimeline *timeline);
int runSRTF(Process list[], int count, SimulationSummary *summary,
            GanttTimeline *timeline);
int runRoundRobin(Process list[], int count, int quantum,
                  SimulationSummary *summary, GanttTimeline *timeline);
int runPriorityNonPreemptive(Process list[], int count, SimulationSummary *summary,
                             GanttTimeline *timeline);
int runPriorityPreemptive(Process list[], int count, SimulationSummary *summary,
                          GanttTimeline *timeline);

/* -------------------------------------------------------------------------- */
/* gantt.c - Gantt chart display                                              */
/* -------------------------------------------------------------------------- */

void printGanttChart(const GanttTimeline *timeline);

/* -------------------------------------------------------------------------- */
/* File output and comparison (Phase 8)                                       */
/* -------------------------------------------------------------------------- */

int saveResultsToFile(const char *algorithmName, const Process list[], int count,
                      const SimulationSummary *summary, const GanttTimeline *timeline);
void runComparisonMode(void);
int executeAlgorithm(Algorithm algo, Process list[], int count, int quantum,
                     SimulationSummary *summary, GanttTimeline *timeline);

#endif /* SCHEDULER_H */
