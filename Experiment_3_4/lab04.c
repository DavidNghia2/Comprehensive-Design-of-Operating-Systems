/* Experiment 3.4 - Simulation of First-Come, First-Served (FCFS) Scheduling
 * ANSI C (C89) implementation, compatible with DOSBox and Open Watcom.
 * Build in DOSBox with Open Watcom: wcl -bcl=dos lab04.c
 * This is a logical simulation: no real OS processes are created and no sleep() is used.
 */

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCS 64
#define INPUT_SIZE 128

typedef struct {
    int pid;
    long arrival, burst;
    long start, finish;
    long wait, turnaround;
    int order;
} PCB;

static char *trim_line(char *s)
{
    char *end;
    while (isspace((unsigned char)*s)) ++s;
    if (*s == '\0') return s;
    end = s + strlen(s) - 1;
    while (end > s && isspace((unsigned char)*end)) --end;
    end[1] = '\0';
    return s;
}

static int read_long_value(const char *prompt, long *out, int *eof_flag)
{
    char buf[INPUT_SIZE];
    char *s;
    char *end;
    long val;

    printf("%s", prompt);
    fflush(stdout);
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        *eof_flag = 1;
        return 0;
    }
    if (strchr(buf, '\n') == NULL && !feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        puts("Error: input line is too long.");
        return 0;
    }
    s = trim_line(buf);
    if (*s == '\0') return 0;

    errno = 0;
    val = strtol(s, &end, 10);
    if (errno == ERANGE || end == s || *end != '\0') {
        return 0;
    }
    *out = val;
    return 1;
}

static int read_int_value(const char *prompt, int *out, int *eof_flag)
{
    long val;
    if (!read_long_value(prompt, &val, eof_flag)) return 0;
    if (val < (long)INT_MIN || val > (long)INT_MAX) return 0;
    *out = (int)val;
    return 1;
}

static int find_pid(const PCB *p, int count, int pid)
{
    int i;
    for (i = 0; i < count; ++i) {
        if (p[i].pid == pid) return i;
    }
    return -1;
}

static int add_process_record(PCB *p, int *count, int *next_order,
                              int pid, long arrival, long burst)
{
    PCB *slot;

    if (*count >= MAX_PROCS) {
        puts("Error: process table is full.");
        return 0;
    }
    if (pid < 0) {
        puts("Error: PID must be non-negative.");
        return 0;
    }
    if (find_pid(p, *count, pid) >= 0) {
        printf("Error: duplicate PID P%d.\n", pid);
        return 0;
    }
    if (arrival < 0L) {
        puts("Error: arrival time must be non-negative (>= 0).");
        return 0;
    }
    if (burst <= 0L) {
        puts("Error: service time must be positive (> 0).");
        return 0;
    }
    if (arrival > LONG_MAX - burst) {
        puts("Error: time values exceed supported long integer range.");
        return 0;
    }

    slot = &p[*count];
    slot->pid = pid;
    slot->arrival = arrival;
    slot->burst = burst;
    slot->start = 0L;
    slot->finish = 0L;
    slot->wait = 0L;
    slot->turnaround = 0L;
    slot->order = (*next_order)++;
    ++(*count);
    return 1;
}

static void load_defaults(PCB *p, int *count, int *next_order)
{
    static const long def_arrival[10] = { 0L, 1L, 2L, 3L, 4L, 5L, 6L, 7L, 8L, 9L };
    static const long def_burst[10]   = { 3L, 5L, 5L, 2L, 4L, 3L, 6L, 2L, 4L, 1L };
    int i;

    *count = 0;
    *next_order = 0;
    for (i = 0; i < 10; ++i) {
        add_process_record(p, count, next_order, i, def_arrival[i], def_burst[i]);
    }
}

static void list_processes(const PCB *p, int count)
{
    int i;
    if (count <= 0) {
        puts("\nNo processes in the system.\n");
        return;
    }
    puts("\n=== PROCESS LIST (CREATION ORDER) ===");
    puts("Order  PID   Arrival  Service");
    puts("------------------------------");
    for (i = 0; i < count; ++i) {
        printf("%-6d P%-4d %-8ld %-8ld\n",
               p[i].order, p[i].pid, p[i].arrival, p[i].burst);
    }
    printf("Total processes: %d\n\n", count);
}

static void handle_add_process(PCB *p, int *count, int *next_order, int *eof_flag)
{
    int pid;
    long arrival;
    long burst;

    if (!read_int_value("Enter PID (non-negative integer): ", &pid, eof_flag)) {
        if (!*eof_flag) puts("Error: invalid PID input.");
        return;
    }
    if (!read_long_value("Enter Arrival Time (>= 0): ", &arrival, eof_flag)) {
        if (!*eof_flag) puts("Error: invalid arrival time input.");
        return;
    }
    if (!read_long_value("Enter Service Time (> 0): ", &burst, eof_flag)) {
        if (!*eof_flag) puts("Error: invalid service time input.");
        return;
    }

    if (add_process_record(p, count, next_order, pid, arrival, burst)) {
        printf("Added P%d (arrival=%ld, service=%ld, order=%d).\n",
               pid, arrival, burst, p[*count - 1].order);
    }
}

static void handle_change_arrival(PCB *p, int count, int *eof_flag)
{
    int pid;
    int pos;
    long new_arrival;
    long old_arrival;

    if (count <= 0) {
        puts("Error: no processes in the system.");
        return;
    }
    if (!read_int_value("Enter PID to modify: ", &pid, eof_flag)) {
        if (!*eof_flag) puts("Error: invalid PID input.");
        return;
    }
    pos = find_pid(p, count, pid);
    if (pos < 0) {
        printf("Error: PID P%d does not exist.\n", pid);
        return;
    }
    if (!read_long_value("Enter new Arrival Time (>= 0): ", &new_arrival, eof_flag)) {
        if (!*eof_flag) puts("Error: invalid arrival time input.");
        return;
    }
    if (new_arrival < 0L) {
        puts("Error: arrival time must be non-negative (>= 0).");
        return;
    }
    if (new_arrival > LONG_MAX - p[pos].burst) {
        puts("Error: arrival time causes long integer overflow.");
        return;
    }

    old_arrival = p[pos].arrival;
    p[pos].arrival = new_arrival;
    printf("Updated P%d arrival time: %ld -> %ld.\n", pid, old_arrival, new_arrival);
}

/* Non-preemptive FCFS scheduler using stable index insertion sort.
 * Original PCB array positions and identities are never altered.
 */
static void schedule(PCB *p, int count)
{
    int idx[MAX_PROCS];
    int i;
    int j;
    int tmp;
    int idle_intervals;
    long clock;
    long total_wait;
    long total_turnaround;
    long total_service;
    long total_idle;
    double avg_wait;
    double avg_turnaround;
    double cpu_util;

    if (count <= 0) {
        puts("\nNo processes to schedule (empty process set).\n");
        return;
    }

    /* Stable insertion sort on index array: strict '>' preserves creation order. */
    for (i = 0; i < count; ++i) idx[i] = i;
    for (i = 1; i < count; ++i) {
        tmp = idx[i];
        j = i;
        while (j > 0 && p[idx[j - 1]].arrival > p[tmp].arrival) {
            idx[j] = idx[j - 1];
            --j;
        }
        idx[j] = tmp;
    }

    clock = 0L;
    total_wait = 0L;
    total_turnaround = 0L;
    total_service = 0L;
    total_idle = 0L;
    idle_intervals = 0;

    puts("\n=== CPU EXECUTION TIMELINE ===");
    for (i = 0; i < count; ++i) {
        PCB *q = &p[idx[i]];
        if (clock < q->arrival) {
            long gap = q->arrival - clock;
            printf("IDLE: %ld to %ld (duration=%ld)\n", clock, q->arrival, gap);
            total_idle += gap;
            ++idle_intervals;
            clock = q->arrival;
        }
        q->start = clock;
        q->finish = clock + q->burst;
        q->wait = q->start - q->arrival;
        q->turnaround = q->finish - q->arrival;
        clock = q->finish;

        total_wait += q->wait;
        total_turnaround += q->turnaround;
        total_service += q->burst;

        printf("RUN : P%d from %ld to %ld (arrival=%ld, service=%ld)\n",
               q->pid, q->start, q->finish, q->arrival, q->burst);
    }

    puts("\n=== FCFS SCHEDULING RESULTS ===");
    puts("PID   Arrival  Service  Start    Finish   Waiting  Turnaround");
    puts("-------------------------------------------------------------");
    for (i = 0; i < count; ++i) {
        const PCB *q = &p[idx[i]];
        printf("P%-4d %-8ld %-8ld %-8ld %-8ld %-8ld %-10ld\n",
               q->pid, q->arrival, q->burst, q->start, q->finish,
               q->wait, q->turnaround);
    }

    avg_wait = (double)total_wait / (double)count;
    avg_turnaround = (double)total_turnaround / (double)count;
    cpu_util = (clock > 0L) ? ((double)total_service * 100.0 / (double)clock) : 0.0;

    puts("-------------------------------------------------------------");
    printf("Total processes        : %d\n", count);
    printf("Total service time     : %ld\n", total_service);
    printf("Total idle time        : %ld (%d idle interval(s))\n", total_idle, idle_intervals);
    printf("Final completion time  : %ld\n", clock);
    printf("Average waiting time   : %.2f\n", avg_wait);
    printf("Average turnaround time: %.2f\n", avg_turnaround);
    printf("CPU utilization        : %.2f%%\n\n", cpu_util);
}

static void show_menu(void)
{
    puts("=== FCFS Process Scheduling Menu ===");
    puts("1. List processes");
    puts("2. Add process");
    puts("3. Change arrival");
    puts("4. Schedule");
    puts("5. Restore defaults");
    puts("6. Clear all");
    puts("0. Exit");
}

int main(void)
{
    PCB procs[MAX_PROCS];
    int count = 0;
    int next_order = 0;
    int choice;
    int eof_flag = 0;

    load_defaults(procs, &count, &next_order);
    puts("Experiment 3.4 - FCFS Process Scheduling Simulation (ANSI C89)");
    puts("Loaded 10 default processes (P0..P9).");

    for (;;) {
        show_menu();
        if (!read_int_value("Select option: ", &choice, &eof_flag)) {
            if (eof_flag) break;
            puts("Error: invalid menu option.");
            continue;
        }

        if (choice == 0) {
            break;
        } else if (choice == 1) {
            list_processes(procs, count);
        } else if (choice == 2) {
            handle_add_process(procs, &count, &next_order, &eof_flag);
            if (eof_flag) break;
        } else if (choice == 3) {
            handle_change_arrival(procs, count, &eof_flag);
            if (eof_flag) break;
        } else if (choice == 4) {
            schedule(procs, count);
        } else if (choice == 5) {
            load_defaults(procs, &count, &next_order);
            puts("Restored 10 default processes (P0..P9).");
        } else if (choice == 6) {
            count = 0;
            next_order = 0;
            puts("Cleared all processes.");
        } else {
            puts("Error: unknown menu option. Enter 0..6.");
        }
    }

    puts("Simulation finished.");
    return 0;
}
