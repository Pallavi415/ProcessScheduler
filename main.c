/*
 * main.c - Entry point for CPU Process Scheduler Simulator
 */

#include "scheduler.h"

int main(void) {
    printf("\n");
    printCenteredTitle(PROGRAM_TITLE);
    printf("Standard C | GCC/MinGW | 6 Scheduling Algorithms\n");

    runMainMenu();
    return 0;
}
