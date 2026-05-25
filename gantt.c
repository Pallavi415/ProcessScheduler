/*
 * gantt.c - Console Gantt chart with dynamic width and idle support
 */

#include "scheduler.h"

/* Width of one process block in the chart (includes padding) */
static int blockWidthForPid(int pid) {
    if (pid == GANTT_IDLE_PID) {
        return 6;  /* "| Idle " */
    }
    if (pid < 10) {
        return 5;  /* "| P1 " */
    }
    return 6;      /* "| P12 " */
}

static void printPidLabel(int pid) {
    if (pid == GANTT_IDLE_PID) {
        printf(" Idle ");
    } else {
        printf(" P%-2d ", pid);
    }
}

void printGanttChart(const GanttTimeline *timeline) {
    int i;
    int segPid;
    int totalWidth;
    int pos;
    int timeMark;
    char timeStr[16];

    if (timeline == NULL || timeline->length <= 0) {
        printf("\n(Gantt chart not available - no CPU activity recorded.)\n");
        return;
    }

    printf("\n--- Gantt Chart ---\n");

    /* Top border: dynamic width = sum of segment block widths + 1 for leading '|' */
    totalWidth = 1;
    segPid = timeline->units[0];

    for (i = 1; i <= timeline->length; i++) {
        if (i == timeline->length || timeline->units[i] != segPid) {
            totalWidth += blockWidthForPid(segPid);
            if (i < timeline->length) {
                segPid = timeline->units[i];
            }
        }
    }

    printLine('-', totalWidth);

    printf("|");
    /* Process row */
    segPid = timeline->units[0];
    for (i = 1; i <= timeline->length; i++) {
        if (i == timeline->length || timeline->units[i] != segPid) {
            printf("|");
            printPidLabel(segPid);
            if (i < timeline->length) {
                segPid = timeline->units[i];
            }
        }
    }
    printf("|\n");

    printLine('-', totalWidth);

    /* Time markers aligned under segment boundaries */
    pos = 0;
    printf("%d", pos);

    segPid = timeline->units[0];
    for (i = 1; i <= timeline->length; i++) {
        if (i == timeline->length || timeline->units[i] != segPid) {
            pos = i;
            timeMark = pos;
            sprintf(timeStr, "%d", timeMark);

            /* Pad spaces so time label starts near the segment boundary */
            {
                int segWidth = blockWidthForPid(segPid);
                int prevTimeDigits = (pos == i) ? (int)strlen(timeStr) :
                                     (timeMark < 10 ? 1 : timeMark < 100 ? 2 : 3);
                int pad = segWidth - prevTimeDigits;
                int p;
                if (pad < 1) pad = 1;
                for (p = 0; p < pad; p++) {
                    putchar(' ');
                }
            }
            printf("%s", timeStr);

            if (i < timeline->length) {
                segPid = timeline->units[i];
            }
        }
    }
    printf("\n");
}
