/*
 * scheduler.c - Global state, menus, process input, simulation control
 */

#include "scheduler.h"

Process processes[MAX_PROCESSES];
Process workingCopy[MAX_PROCESSES];
int processCount = 0;
int nextPid = 1;

int getNextPid(void) {
    return nextPid++;
}

void resetProcessList(void) {
    processCount = 0;
    nextPid = 1;
    memset(processes, 0, sizeof(processes));
    memset(workingCopy, 0, sizeof(workingCopy));
}

int hasValidProcesses(void) {
    return processCount > 0;
}

void displayInputTable(const Process list[], int count) {
    int i;

    if (count <= 0) {
        printf("\nNo processes loaded.\n");
        return;
    }

    printf("\n--- Process Input ---\n");
    printLine('-', 72);
    printf("| %-6s | %-10s | %-10s | %-10s |\n",
           "PID", "Arrival", "Burst", "Priority");
    printLine('-', 72);

    for (i = 0; i < count; i++) {
        printf("| %-6d | %-10d | %-10d | %-10d |\n",
               list[i].pid,
               list[i].arrivalTime,
               list[i].burstTime,
               list[i].priority);
    }
    printLine('-', 72);
    printf("Total processes: %d\n", count);
}

int inputProcessesManually(void) {
    int count;
    int i;
    int arrival;
    int burst;
    int priority;

    resetProcessList();

    count = readIntInRange(
        "\nHow many processes (1-50)? ",
        MIN_PROCESSES,
        MAX_PROCESSES
    );

    for (i = 0; i < count; i++) {
        printf("\n--- Process %d of %d ---\n", i + 1, count);

        arrival = readIntInRange(
            "  Arrival time: ",
            MIN_ARRIVAL_TIME,
            MAX_ARRIVAL_TIME
        );

        burst = readIntInRange(
            "  Burst time: ",
            MIN_BURST_TIME,
            MAX_BURST_TIME
        );

        priority = readIntInRange(
            "  Priority (1=highest, 10=lowest): ",
            MIN_PRIORITY,
            MAX_PRIORITY
        );

        processes[i].pid = getNextPid();
        processes[i].arrivalTime = arrival;
        processes[i].burstTime = burst;
        processes[i].remainingTime = burst;
        processes[i].priority = priority;
        processes[i].completionTime = -1;
        processes[i].responseTime = -1;
        processes[i].started = 0;
    }

    processCount = count;
    sortProcessesByPid(processes, processCount);

    printf("\nProcesses saved successfully.\n");
    displayInputTable(processes, processCount);
    return 1;
}

int generateRandomProcesses(void) {
    int count;
    int i;

    srand((unsigned int)time(NULL));
    resetProcessList();

    count = readIntInRange(
        "\nHow many random processes (1-50)? ",
        MIN_PROCESSES,
        MAX_PROCESSES
    );

    for (i = 0; i < count; i++) {
        processes[i].pid = getNextPid();
        processes[i].arrivalTime = rand() % (MAX_ARRIVAL_TIME + 1);
        processes[i].burstTime = MIN_RANDOM_BURST +
            (rand() % (MAX_RANDOM_BURST - MIN_RANDOM_BURST + 1));
        processes[i].remainingTime = processes[i].burstTime;
        processes[i].priority = MIN_PRIORITY +
            (rand() % (MAX_PRIORITY - MIN_PRIORITY + 1));
        processes[i].completionTime = -1;
        processes[i].responseTime = -1;
        processes[i].started = 0;
    }

    processCount = count;
    sortProcessesByPid(processes, processCount);

    printf("\nRandom processes generated:\n");
    displayInputTable(processes, processCount);
    return 1;
}

/* Dispatch to the correct algorithm implementation */
int executeAlgorithm(Algorithm algo, Process list[], int count, int quantum,
                     SimulationSummary *summary, GanttTimeline *timeline) {
    switch (algo) {
        case ALGO_FCFS:
            return runFCFS(list, count, summary, timeline);
        case ALGO_SJF_NON_PREEMPTIVE:
            return runSJF(list, count, summary, timeline);
        case ALGO_SRTF:
            return runSRTF(list, count, summary, timeline);
        case ALGO_ROUND_ROBIN:
            return runRoundRobin(list, count, quantum, summary, timeline);
        case ALGO_PRIORITY_NON_PREEMPTIVE:
            return runPriorityNonPreemptive(list, count, summary, timeline);
        case ALGO_PRIORITY_PREEMPTIVE:
            return runPriorityPreemptive(list, count, summary, timeline);
        default:
            return 0;
    }
}

static void showSimulationOutput(const Process list[], int count,
                                 const SimulationSummary *summary,
                                 const GanttTimeline *timeline) {
    displayInputTable(processes, processCount);
    displayResultTable(list, count);
    displaySimulationSummary(summary);
    printGanttChart(timeline);
}

static int runSingleSimulation(Algorithm algo) {
    SimulationSummary summary;
    GanttTimeline timeline;
    int quantum = 2;
    int ok;

    if (!hasValidProcesses()) {
        printf("\nNo processes loaded. Enter or generate processes first.\n");
        return 0;
    }

    if (algo == ALGO_ROUND_ROBIN) {
        quantum = readIntInRange(
            "\nEnter time quantum: ",
            MIN_TIME_QUANTUM,
            MAX_TIME_QUANTUM
        );
    }

    copyProcesses(processes, workingCopy, processCount);
    resetProcessMetrics(workingCopy, processCount);

    ok = executeAlgorithm(algo, workingCopy, processCount, quantum,
                          &summary, &timeline);
    if (!ok) {
        printf("\nSimulation failed.\n");
        return 0;
    }

    showSimulationOutput(workingCopy, processCount, &summary, &timeline);

    if (readYesNo("\nSave results to file? (1=Yes, 0=No): ")) {
        saveResultsToFile(summary.algorithmName, workingCopy, processCount,
                          &summary, &timeline);
    }

    return 1;
}

void runAlgorithmSubMenu(void) {
    int algoChoice;
    int running = 1;
    Algorithm algo;

    if (!hasValidProcesses()) {
        printf("\nNo processes loaded. Enter or generate processes first.\n");
        return;
    }

    while (running) {
        printf("\n--- Scheduling Algorithms ---\n");
        printf("  1. FCFS (First Come First Serve)\n");
        printf("  2. SJF Non-Preemptive\n");
        printf("  3. SRTF (Preemptive SJF)\n");
        printf("  4. Round Robin\n");
        printf("  5. Priority Non-Preemptive\n");
        printf("  6. Priority Preemptive\n");
        printf("  0. Back to main menu\n");

        algoChoice = readIntInRange("\nSelect algorithm: ", 0, 6);

        if (algoChoice == 0) {
            running = 0;
            continue;
        }

        algo = (Algorithm)algoChoice;
        runSingleSimulation(algo);

        if (!readYesNo("\nRestart simulation with same processes? (1=Yes, 0=No): ")) {
            running = 0;
        }
    }
}

int saveResultsToFile(const char *algorithmName, const Process list[], int count,
                      const SimulationSummary *summary,
                      const GanttTimeline *timeline) {
    FILE *fp;
    int i;
    time_t now;

    fp = fopen(RESULTS_FILENAME, "a");
    if (fp == NULL) {
        printf("  Error: Could not open %s for writing.\n", RESULTS_FILENAME);
        return 0;
    }

    fprintf(fp, "\n============================================================\n");
    fprintf(fp, "Algorithm: %s\n", algorithmName);
    now = time(NULL);
    fprintf(fp, "Date/Time: %s", ctime(&now));

    fprintf(fp, "\nInput:\n");
    fprintf(fp, "PID\tArrival\tBurst\tPriority\n");
    for (i = 0; i < count; i++) {
        fprintf(fp, "%d\t%d\t%d\t%d\n",
        list[i].pid,
        list[i].arrivalTime,
        list[i].burstTime,
        list[i].priority);
    }

    fprintf(fp, "\nResults:\n");
    fprintf(fp, "PID\tCT\tTAT\tWT\tRT\n");
    for (i = 0; i < count; i++) {
        fprintf(fp, "%d\t%d\t%d\t%d\t%d\n",
                list[i].pid,
                list[i].completionTime,
                list[i].turnaroundTime,
                list[i].waitingTime,
                list[i].responseTime);
    }

    fprintf(fp, "\nAverages: WT=%.2f TAT=%.2f RT=%.2f\n",
            summary->avgWaitingTime,
            summary->avgTurnaroundTime,
            summary->avgResponseTime);
    fprintf(fp, "CPU Utilization: %.2f%%\n", summary->cpuUtilization);
    fprintf(fp, "Throughput: %.4f\n", summary->throughput);
    fprintf(fp, "Total Time: %d\n", summary->totalSimulationTime);

    if (timeline != NULL && timeline->length > 0) {
        fprintf(fp, "Gantt sequence: ");
        for (i = 0; i < timeline->length; i++) {
            if (timeline->units[i] == GANTT_IDLE_PID) {
                fprintf(fp, "Idle ");
            } else {
                fprintf(fp, "P%d ", timeline->units[i]);
            }
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
    printf("  Results appended to %s\n", RESULTS_FILENAME);
    return 1;
}

void runComparisonMode(void) {
    Process compareCopy[MAX_PROCESSES];
    SimulationSummary summaries[6];
    GanttTimeline timeline;
    Algorithm algos[6] = {
        ALGO_FCFS,
        ALGO_SJF_NON_PREEMPTIVE,
        ALGO_SRTF,
        ALGO_ROUND_ROBIN,
        ALGO_PRIORITY_NON_PREEMPTIVE,
        ALGO_PRIORITY_PREEMPTIVE
    };
    int quantum;
    int i;
    int ok;

    if (!hasValidProcesses()) {
        printf("\nNo processes loaded. Enter or generate processes first.\n");
        return;
    }

    quantum = readIntInRange(
        "\nTime quantum for Round Robin comparison: ",
        MIN_TIME_QUANTUM,
        MAX_TIME_QUANTUM
    );

    printf("\nRunning all algorithms on the same process set...\n");
    displayInputTable(processes, processCount);

    printf("\n--- Algorithm Comparison ---\n");
    printLine('-', 95);
    printf("| %-28s | %-8s | %-8s | %-8s | %-10s | %-10s |\n",
           "Algorithm", "Avg WT", "Avg TAT", "Avg RT", "CPU %%", "Throughput");
    printLine('-', 95);

    for (i = 0; i < 6; i++) {
        copyProcesses(processes, compareCopy, processCount);
        resetProcessMetrics(compareCopy, processCount);

        ok = executeAlgorithm(algos[i], compareCopy, processCount, quantum,
                              &summaries[i], &timeline);
        if (!ok) {
            printf("| %-28s | simulation failed\n", "Error");
            continue;
        }

        printf("| %-28s | %8.2f | %8.2f | %8.2f | %9.2f | %10.4f |\n",
               summaries[i].algorithmName,
               summaries[i].avgWaitingTime,
               summaries[i].avgTurnaroundTime,
               summaries[i].avgResponseTime,
               summaries[i].cpuUtilization,
               summaries[i].throughput);
    }
    printLine('-', 95);

    if (readYesNo("\nSave comparison to file? (1=Yes, 0=No): ")) {
        FILE *fp = fopen(RESULTS_FILENAME, "a");
        if (fp != NULL) {
            fprintf(fp, "\n========== ALGORITHM COMPARISON ==========\n");
            for (i = 0; i < 6; i++) {
                fprintf(fp, "%s: WT=%.2f TAT=%.2f RT=%.2f CPU=%.2f%% TP=%.4f\n",
                        summaries[i].algorithmName,
                        summaries[i].avgWaitingTime,
                        summaries[i].avgTurnaroundTime,
                        summaries[i].avgResponseTime,
                        summaries[i].cpuUtilization,
                        summaries[i].throughput);
            }
            fclose(fp);
            printf("  Comparison saved to %s\n", RESULTS_FILENAME);
        }
    }
}

void runMainMenu(void) {
    int choice;
    int running = 1;

    while (running) {
        printf("\n");
        printCenteredTitle(PROGRAM_TITLE);
        printf("\n  Current processes loaded: %d\n", processCount);

        printf("\n  --- Main Menu ---\n");
        printf("  1. Enter processes manually\n");
        printf("  2. Generate random processes\n");
        printf("  3. View process table\n");
        printf("  4. Run scheduling algorithm\n");
        printf("  5. Compare all algorithms\n");
        printf("  0. Exit\n");

        choice = readIntInRange("\nSelect option: ", 0, 5);

        switch (choice) {
            case 1:
                inputProcessesManually();
                pauseForEnter();
                break;
            case 2:
                generateRandomProcesses();
                pauseForEnter();
                break;
            case 3:
                displayInputTable(processes, processCount);
                pauseForEnter();
                break;
            case 4:
                runAlgorithmSubMenu();
                pauseForEnter();
                break;
            case 5:
                runComparisonMode();
                pauseForEnter();
                break;
            case 0:
                running = 0;
                printf("\nThank you for using the scheduler. Goodbye!\n");
                break;
            default:
                break;
        }
    }
}
