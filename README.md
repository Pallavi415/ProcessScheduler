# CPU Process Scheduler Simulator

A menu-driven CPU scheduling simulator written in **C99** using standard libraries only. Built as a systems programming project to demonstrate the core scheduling algorithms taught in Operating Systems theory - implemented from scratch with a working console interface, Gantt chart, and performance metrics.

---

## Algorithms implemented

| # | Algorithm | Type |
|---|---|---|
| 1 | FCFS - First Come First Serve | Non-preemptive |
| 2 | SJF - Shortest Job First | Non-preemptive |
| 3 | SRTF - Shortest Remaining Time First | Preemptive |
| 4 | Round Robin | Preemptive |
| 5 | Priority Scheduling | Non-preemptive |
| 6 | Priority Scheduling | Preemptive |

---

## Features

- Manual process entry with auto-assigned PIDs and input validation
- Random process generator
- Per-process result table showing CT, TAT, WT, and RT
- Performance summary: average WT / TAT / RT, CPU utilisation, throughput
- Console Gantt chart with idle-slot and preemption support
- Algorithm comparison mode - all six algorithms run on the same process set
- Save results to `scheduler_results.txt` (appended with timestamp)
- Restart simulation with the same process set without re-entering data

---

## Project structure

```
ProcessScheduler/
|- Makefile        Build configuration
|- main.c          Entry point
|- scheduler.h     All structs, constants, and function declarations
|- scheduler.c     Menus, process I/O, simulation dispatch, comparison, file output
|- utilities.c     Input helpers, validation, sorting, metrics, Gantt timeline
|- fcfs.c          First Come First Serve
|- sjf.c           Shortest Job First
|- srtf.c          Shortest Remaining Time First
|- roundrobin.c    Round Robin
|- priority.c      Priority scheduling (non-preemptive and preemptive)
|- gantt.c         Console Gantt chart renderer
```

---

## Build

From inside the `ProcessScheduler` directory:

```bash
make
```

Other make targets:

```bash
make clean      # remove all .o files and scheduler.exe
make rebuild    # clean then build from scratch
```

If you don't have `make`, compile manually with GCC:

```bash
gcc -Wall -std=c99 *.c -o scheduler.exe
```

On Windows with MinGW, call it explicitly if you have multiple GCC versions on PATH:

```bash
C:\MinGW\bin\gcc.exe -Wall -std=c99 *.c -o scheduler.exe
```

---

## Run

**PowerShell:**
```powershell
.\scheduler.exe
```

**Command Prompt:**
```cmd
scheduler.exe
```

> PowerShell requires `.\` to run an executable from the current directory.

---

## Sample workflow

1. Launch - the main menu appears showing how many processes are currently loaded.
2. Choose **1** (manual entry) or **2** (random) to load processes.
3. Choose **3** to review the input table.
4. Choose **4** -> select an algorithm -> enter a time quantum if using Round Robin.
5. View the result table, metrics, and Gantt chart.
6. Optionally save to file, or restart simulation with the same processes.
7. Choose **5** from the main menu to compare all six algorithms side by side.
8. Choose **0** to exit.

---

## Key constants (`scheduler.h`)

| Constant | Value | Description |
|---|---|---|
| `MAX_PROCESSES` | 50 | Maximum processes per simulation |
| `MAX_BURST_TIME` | 100 | Maximum burst time per process |
| `MAX_ARRIVAL_TIME` | 100 | Maximum arrival time |
| `MIN_PRIORITY` | 1 | Highest priority (lower number = higher priority) |
| `MAX_PRIORITY` | 10 | Lowest priority |
| `MAX_TIME_QUANTUM` | 50 | Maximum Round Robin quantum |
| `MAX_TIMELINE` | 10000 | Maximum Gantt chart time units recorded |

---

## Output file

Results are appended (not overwritten) to `scheduler_results.txt` in the same directory as the executable. Each entry includes the algorithm name, timestamp, original input, per-process results, averages, CPU utilisation, throughput, and the raw Gantt sequence.

---

## Priority convention

A **lower numeric value = higher scheduling priority.**
Priority 1 is the highest; priority 10 is the lowest.
