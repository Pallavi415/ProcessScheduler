# ============================================================
# Makefile - CPU Process Scheduler Simulator
# Usage:
#   make          -> build scheduler.exe
#   make clean    -> remove compiled output
#   make rebuild  -> clean then build
# ============================================================

CC      = gcc
CFLAGS  = -Wall -std=c99
TARGET  = scheduler.exe

SRCS    = main.c        \
          scheduler.c   \
          utilities.c   \
          fcfs.c        \
          sjf.c         \
          srtf.c        \
          roundrobin.c  \
          priority.c    \
          gantt.c

OBJS    = $(SRCS:.c=.o)

# ── Default target ───────────────────────────────────────────
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

# ── Compile each .c to .o ────────────────────────────────────
%.o: %.c scheduler.h
	$(CC) $(CFLAGS) -c $< -o $@

# ── Remove build artifacts ───────────────────────────────────
clean:
	del /Q $(OBJS) $(TARGET) 2>nul || true

# ── Clean then build ─────────────────────────────────────────
rebuild: clean all

.PHONY: all clean rebuild
