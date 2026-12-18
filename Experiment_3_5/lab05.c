/*
 * Experiment 3.5: Simulation of the Banker's Algorithm (Deadlock Avoidance)
 * Course: Computer Operating Systems
 * Standard: ANSI C89 (Compatible with Open Watcom DOS & DOSBox-X)
 *
 * Implements Dijkstra's Banker's Algorithm and Safety Algorithm:
 *   - Supports n >= 3 processes and m >= 3 resource types (up to 10x10).
 *   - Preloads the 5-process, 3-resource (A, B, C) textbook/lecture example.
 *   - Supports single-resource requests (Process ID, Resource ID, Quantity)
 *     per Lab Manual Section 3.5.6 as well as full-vector requests.
 *   - Performs provisional allocation, runs Safety Check on a local Work copy,
 *     and rolls back automatically if the resulting state is UNSAFE.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROC 10
#define MAX_RES  10
#define LINE_BUF 256

typedef struct {
    int n;                              /* Number of processes */
    int m;                              /* Number of resource types */
    char res_name[MAX_RES];             /* Resource labels: A, B, C, ... */
    int total[MAX_RES];                 /* Total instances of each resource */
    int available[MAX_RES];             /* Currently available instances */
    int max_claim[MAX_PROC][MAX_RES];   /* Maximum demand matrix */
    int allocation[MAX_PROC][MAX_RES];  /* Current allocation matrix */
    int need[MAX_PROC][MAX_RES];        /* Remaining need matrix (Max - Alloc) */
} BankerState;

/* Helper: read a line safely from stdin; returns 0 on EOF */
static int read_line(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {
        return 0;
    }
    return 1;
}

/* Helper: read a single integer with prompt; returns 1 on success, 0 on EOF */
static int read_int(const char *prompt, int *out_val) {
    char buf[LINE_BUF];
    int val;
    char extra;

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        if (!read_line(buf, sizeof(buf))) {
            return 0;
        }
        if (sscanf(buf, " %d %c", &val, &extra) == 1) {
            *out_val = val;
            return 1;
        }
        printf("  [Error] Invalid integer input. Please try again.\n");
    }
}

/* Helper: print a vector as (v0, v1, ..., vm-1) */
static void print_vector(const int vec[], int m) {
    int j;
    printf("(");
    for (j = 0; j < m; j++) {
        printf("%d", vec[j]);
        if (j < m - 1) {
            printf(",");
        }
    }
    printf(")");
}

/* Recompute Need = Max - Allocation and Available = Total - sum(Allocation) */
static void recompute_derived(BankerState *st) {
    int i, j, sum;

    for (j = 0; j < st->m; j++) {
        sum = 0;
        for (i = 0; i < st->n; i++) {
            st->need[i][j] = st->max_claim[i][j] - st->allocation[i][j];
            sum += st->allocation[i][j];
        }
        st->available[j] = st->total[j] - sum;
    }
}

/* Load the default 5-process, 3-resource lecture example (Slide 10) */
static void load_default_state(BankerState *st) {
    int i, j;
    int def_total[3] = {10, 5, 7};
    int def_alloc[5][3] = {
        {0, 1, 0},
        {2, 0, 0},
        {3, 0, 2},
        {2, 1, 1},
        {0, 0, 2}
    };
    int def_max[5][3] = {
        {7, 5, 3},
        {3, 2, 2},
        {9, 0, 2},
        {2, 2, 2},
        {4, 3, 3}
    };

    memset(st, 0, sizeof(BankerState));
    st->n = 5;
    st->m = 3;
    for (j = 0; j < st->m; j++) {
        st->res_name[j] = (char)('A' + j);
        st->total[j] = def_total[j];
    }
    for (i = 0; i < st->n; i++) {
        for (j = 0; j < st->m; j++) {
            st->allocation[i][j] = def_alloc[i][j];
            st->max_claim[i][j] = def_max[i][j];
        }
    }
    recompute_derived(st);
}

/* Display Total, Available, Allocation, Max, and Need matrices */
static void display_state(const BankerState *st) {
    int i, j;
    int col_w = 3;

    printf("\n====================================================================\n");
    printf("  SYSTEM RESOURCE STATE (Processes: %d, Resource Types: %d)\n",
           st->n, st->m);
    printf("====================================================================\n");

    printf("  Total Resources    : ");
    for (j = 0; j < st->m; j++) {
        printf("%c=%d", st->res_name[j], st->total[j]);
        if (j < st->m - 1) {
            printf("  ");
        }
    }
    printf("\n");

    printf("  Available Resources: ");
    for (j = 0; j < st->m; j++) {
        printf("%c=%d", st->res_name[j], st->available[j]);
        if (j < st->m - 1) {
            printf("  ");
        }
    }
    printf("\n");

    printf("--------------------------------------------------------------------\n");
    printf("  Proc | ");
    printf("Allocation");
    for (j = 0; j < st->m * col_w - 10; j++) {
        printf(" ");
    }
    if (st->m * col_w < 10) {
        /* pad spacing cleanly for m=3 */
    }
    printf(" | ");
    printf("Max");
    for (j = 0; j < (st->m * col_w > 3 ? st->m * col_w - 3 : 0); j++) {
        printf(" ");
    }
    printf(" | ");
    printf("Need\n");

    printf("       | ");
    for (j = 0; j < st->m; j++) {
        printf("%2c ", st->res_name[j]);
    }
    if (st->m * col_w < 10) {
        for (j = 0; j < 10 - st->m * col_w; j++) {
            printf(" ");
        }
    }
    printf(" | ");
    for (j = 0; j < st->m; j++) {
        printf("%2c ", st->res_name[j]);
    }
    printf(" | ");
    for (j = 0; j < st->m; j++) {
        printf("%2c ", st->res_name[j]);
    }
    printf("\n");
    printf("--------------------------------------------------------------------\n");

    for (i = 0; i < st->n; i++) {
        printf("  P%-3d | ", i);
        for (j = 0; j < st->m; j++) {
            printf("%2d ", st->allocation[i][j]);
        }
        if (st->m * col_w < 10) {
            for (j = 0; j < 10 - st->m * col_w; j++) {
                printf(" ");
            }
        }
        printf(" | ");
        for (j = 0; j < st->m; j++) {
            printf("%2d ", st->max_claim[i][j]);
        }
        printf(" | ");
        for (j = 0; j < st->m; j++) {
            printf("%2d ", st->need[i][j]);
        }
        printf("\n");
    }
    printf("====================================================================\n");
}

/*
 * Safety Algorithm:
 *   1. Work = copy of Available; Finish[0..n-1] = 0.
 *   2. Repeatedly find Pi with Finish[i] == 0 and Need[i] <= Work.
 *   3. Set Work = Work + Allocation[i], Finish[i] = 1, append i to safe_seq.
 *   4. Return 1 if all n processes finish (SAFE), else 0 (UNSAFE).
 */
static int safety_check(const BankerState *st, int safe_seq[], int verbose) {
    int work[MAX_RES];
    int work_before[MAX_RES];
    int finish[MAX_PROC];
    int count = 0;
    int pass = 0;
    int i, j, can_run, found;

    for (j = 0; j < st->m; j++) {
        work[j] = st->available[j];
    }
    for (i = 0; i < st->n; i++) {
        finish[i] = 0;
    }

    if (verbose) {
        printf("\n--- Safety Algorithm Trace ---\n");
        printf("  Initial Work = ");
        print_vector(work, st->m);
        printf("\n");
    }

    while (count < st->n) {
        found = 0;
        pass++;
        for (i = 0; i < st->n; i++) {
            if (!finish[i]) {
                can_run = 1;
                for (j = 0; j < st->m; j++) {
                    if (st->need[i][j] > work[j]) {
                        can_run = 0;
                        break;
                    }
                }
                if (can_run) {
                    for (j = 0; j < st->m; j++) {
                        work_before[j] = work[j];
                        work[j] += st->allocation[i][j];
                    }
                    finish[i] = 1;
                    safe_seq[count] = i;
                    count++;
                    found = 1;

                    if (verbose) {
                        printf("  [Pass %d] P%d: Need=", pass, i);
                        print_vector(st->need[i], st->m);
                        printf(" <= Work=");
                        print_vector(work_before, st->m);
                        printf(" -> New Work=");
                        print_vector(work, st->m);
                        printf("\n");
                    }
                }
            }
        }
        if (!found) {
            break;
        }
    }

    if (count == st->n) {
        if (verbose) {
            printf("  Result: SYSTEM IS SAFE.\n");
            printf("  Safe Sequence: ");
            for (i = 0; i < st->n; i++) {
                printf("P%d", safe_seq[i]);
                if (i < st->n - 1) {
                    printf(" -> ");
                }
            }
            printf("\n");
        }
        return 1;
    } else {
        if (verbose) {
            printf("  [Pass %d] No unfinished process satisfies Need <= Work=", pass);
            print_vector(work, st->m);
            printf(".\n");
            printf("  Unfinished processes: ");
            for (i = 0; i < st->n; i++) {
                if (!finish[i]) {
                    printf("P%d ", i);
                }
            }
            printf("\n");
            printf("  Result: SYSTEM IS UNSAFE (No safe sequence exists).\n");
        }
        return 0;
    }
}

/*
 * Banker's Resource-Request Algorithm:
 *   Step 1: Verify Request <= Need[pid]
 *   Step 2: Verify Request <= Available
 *   Step 3: Perform provisional allocation
 *   Step 4: Run Safety Algorithm; commit if SAFE, rollback if UNSAFE
 */
static int process_request(BankerState *st, int pid, const int req[]) {
    int j;
    int safe_seq[MAX_PROC];
    int is_safe;
    int all_zero = 1;

    if (pid < 0 || pid >= st->n) {
        printf("  [Error] Invalid Process ID P%d (valid range: 0 to %d).\n",
               pid, st->n - 1);
        return 0;
    }

    for (j = 0; j < st->m; j++) {
        if (req[j] < 0) {
            printf("  [Error] Negative quantity (%d) for resource %c is invalid.\n",
                   req[j], st->res_name[j]);
            return 0;
        }
        if (req[j] > 0) {
            all_zero = 0;
        }
    }
    if (all_zero) {
        printf("  [Notice] Zero resource request; no state change needed.\n");
        return 0;
    }

    printf("\n>>> Processing Request: P%d requests ", pid);
    print_vector(req, st->m);
    printf("\n");
    printf("    Current Need[P%d]   = ", pid);
    print_vector(st->need[pid], st->m);
    printf("\n");
    printf("    Current Available  = ");
    print_vector(st->available, st->m);
    printf("\n");

    /* Step 1: Check Request <= Need[pid] */
    for (j = 0; j < st->m; j++) {
        if (req[j] > st->need[pid][j]) {
            printf("  [DENIED - Step 1 Error] Request[%c]=%d exceeds Need[P%d][%c]=%d.\n",
                   st->res_name[j], req[j], pid, st->res_name[j], st->need[pid][j]);
            printf("  Process P%d exceeded its declared maximum claim.\n", pid);
            return 0;
        }
    }
    printf("  [Step 1 OK] Request <= Need[P%d].\n", pid);

    /* Step 2: Check Request <= Available */
    for (j = 0; j < st->m; j++) {
        if (req[j] > st->available[j]) {
            printf("  [DENIED - Step 2 Wait] Request[%c]=%d exceeds Available[%c]=%d.\n",
                   st->res_name[j], req[j], st->res_name[j], st->available[j]);
            printf("  Insufficient available resources; P%d must wait.\n", pid);
            return 0;
        }
    }
    printf("  [Step 2 OK] Request <= Available.\n");

    /* Step 3: Provisional Allocation */
    for (j = 0; j < st->m; j++) {
        st->available[j]       -= req[j];
        st->allocation[pid][j] += req[j];
        st->need[pid][j]       -= req[j];
    }
    printf("  [Step 3] Provisional allocation applied:\n");
    printf("           Tentative Available = ");
    print_vector(st->available, st->m);
    printf("\n           Tentative Alloc[P%d] = ", pid);
    print_vector(st->allocation[pid], st->m);
    printf(", Need[P%d] = ", pid);
    print_vector(st->need[pid], st->m);
    printf("\n");

    /* Step 4: Safety Check */
    is_safe = safety_check(st, safe_seq, 1);

    if (is_safe) {
        printf("\n  [GRANTED] Request by P%d is SAFE and has been committed.\n", pid);
        return 1;
    } else {
        /* Rollback provisional allocation */
        for (j = 0; j < st->m; j++) {
            st->available[j]       += req[j];
            st->allocation[pid][j] -= req[j];
            st->need[pid][j]       += req[j];
        }
        printf("\n  [DENIED - UNSAFE] Provisional allocation ROLLED BACK!\n");
        printf("  Restored Available = ");
        print_vector(st->available, st->m);
        printf(", Alloc[P%d] = ", pid);
        print_vector(st->allocation[pid], st->m);
        printf(", Need[P%d] = ", pid);
        print_vector(st->need[pid], st->m);
        printf("\n  Process P%d must wait to avoid potential deadlock.\n", pid);
        return 0;
    }
}

/* Menu Option 3: Single-resource request (Process ID, Resource ID, Quantity) */
static void handle_single_request(BankerState *st) {
    int pid, res_id, qty;
    int req[MAX_RES];
    int j;

    printf("\n--- Single-Resource Request (PID, Resource ID, Quantity) ---\n");
    printf("  Resource IDs: ");
    for (j = 0; j < st->m; j++) {
        printf("%d=%c ", j, st->res_name[j]);
    }
    printf("\n");

    if (!read_int("  Enter Process ID (0..n-1): ", &pid)) {
        return;
    }
    if (!read_int("  Enter Resource ID (0..m-1): ", &res_id)) {
        return;
    }
    if (!read_int("  Enter Requested Quantity: ", &qty)) {
        return;
    }

    if (res_id < 0 || res_id >= st->m) {
        printf("  [Error] Invalid Resource ID %d (valid range: 0 to %d).\n",
               res_id, st->m - 1);
        return;
    }

    for (j = 0; j < st->m; j++) {
        req[j] = 0;
    }
    req[res_id] = qty;

    printf("  Single Request Interpreted: P%d requests %d unit(s) of %c (ID=%d)\n",
           pid, qty, st->res_name[res_id], res_id);
    process_request(st, pid, req);
}

/* Menu Option 4: Full-vector resource request (PID, r0, r1, ..., rm-1) */
static void handle_vector_request(BankerState *st) {
    int pid, j;
    int req[MAX_RES];
    char prompt[64];

    printf("\n--- Vector Resource Request (PID, r0..rm-1) ---\n");
    if (!read_int("  Enter Process ID (0..n-1): ", &pid)) {
        return;
    }
    for (j = 0; j < st->m; j++) {
        sprintf(prompt, "  Enter quantity for Resource %c (ID=%d): ",
                st->res_name[j], j);
        if (!read_int(prompt, &req[j])) {
            return;
        }
    }
    process_request(st, pid, req);
}

/* Menu Option 5: Release allocated resources back to Available */
static void handle_release(BankerState *st) {
    int pid, res_id, qty;

    printf("\n--- Release Resources ---\n");
    if (!read_int("  Enter Process ID (0..n-1): ", &pid)) {
        return;
    }
    if (pid < 0 || pid >= st->n) {
        printf("  [Error] Invalid Process ID P%d.\n", pid);
        return;
    }
    if (!read_int("  Enter Resource ID (0..m-1): ", &res_id)) {
        return;
    }
    if (res_id < 0 || res_id >= st->m) {
        printf("  [Error] Invalid Resource ID %d.\n", res_id);
        return;
    }
    if (!read_int("  Enter Quantity to Release: ", &qty)) {
        return;
    }
    if (qty <= 0 || qty > st->allocation[pid][res_id]) {
        printf("  [Error] Cannot release %d unit(s); P%d currently holds %d of %c.\n",
               qty, pid, st->allocation[pid][res_id], st->res_name[res_id]);
        return;
    }

    st->allocation[pid][res_id] -= qty;
    st->available[res_id]       += qty;
    st->need[pid][res_id]       += qty;
    printf("  [OK] P%d released %d unit(s) of %c. New Available = ",
           pid, qty, st->res_name[res_id]);
    print_vector(st->available, st->m);
    printf("\n");
}

/* Menu Option 7: Configure a custom system state (n >= 3, m >= 3) */
static void handle_custom_setup(BankerState *st) {
    BankerState tmp;
    int i, j, sum;
    char prompt[80];

    memset(&tmp, 0, sizeof(BankerState));
    printf("\n--- Configure Custom System State (n >= 3, m >= 3) ---\n");

    if (!read_int("  Number of processes n (3..10): ", &tmp.n)) {
        return;
    }
    if (tmp.n < 3 || tmp.n > MAX_PROC) {
        printf("  [Error] n must be between 3 and %d.\n", MAX_PROC);
        return;
    }

    if (!read_int("  Number of resource types m (3..10): ", &tmp.m)) {
        return;
    }
    if (tmp.m < 3 || tmp.m > MAX_RES) {
        printf("  [Error] m must be between 3 and %d.\n", MAX_RES);
        return;
    }

    for (j = 0; j < tmp.m; j++) {
        tmp.res_name[j] = (char)('A' + j);
        sprintf(prompt, "  Total instances of Resource %c: ", tmp.res_name[j]);
        if (!read_int(prompt, &tmp.total[j])) {
            return;
        }
        if (tmp.total[j] < 0) {
            printf("  [Error] Total instances cannot be negative.\n");
            return;
        }
    }

    printf("  Enter Max matrix:\n");
    for (i = 0; i < tmp.n; i++) {
        for (j = 0; j < tmp.m; j++) {
            sprintf(prompt, "    Max[P%d][%c]: ", i, tmp.res_name[j]);
            if (!read_int(prompt, &tmp.max_claim[i][j])) {
                return;
            }
            if (tmp.max_claim[i][j] < 0 || tmp.max_claim[i][j] > tmp.total[j]) {
                printf("  [Error] Max[P%d][%c] must be in [0, %d].\n",
                       i, tmp.res_name[j], tmp.total[j]);
                return;
            }
        }
    }

    printf("  Enter Allocation matrix:\n");
    for (i = 0; i < tmp.n; i++) {
        for (j = 0; j < tmp.m; j++) {
            sprintf(prompt, "    Allocation[P%d][%c]: ", i, tmp.res_name[j]);
            if (!read_int(prompt, &tmp.allocation[i][j])) {
                return;
            }
            if (tmp.allocation[i][j] < 0 ||
                tmp.allocation[i][j] > tmp.max_claim[i][j]) {
                printf("  [Error] Allocation must be in [0, Max=%d].\n",
                       tmp.max_claim[i][j]);
                return;
            }
        }
    }

    /* Verify sum of allocations <= Total for every resource */
    for (j = 0; j < tmp.m; j++) {
        sum = 0;
        for (i = 0; i < tmp.n; i++) {
            sum += tmp.allocation[i][j];
        }
        if (sum > tmp.total[j]) {
            printf("  [Error] Sum of Allocation[%c]=%d exceeds Total[%c]=%d.\n",
                   tmp.res_name[j], sum, tmp.res_name[j], tmp.total[j]);
            return;
        }
    }

    recompute_derived(&tmp);
    *st = tmp;
    printf("  [OK] Custom system state (%d processes, %d resources) loaded.\n",
           st->n, st->m);
    display_state(st);
}

static void print_menu(void) {
    printf("\n+------------------------------------------------------------------+\n");
    printf("|       EXPERIMENT 3.5: BANKER'S ALGORITHM SIMULATOR (DOS)         |\n");
    printf("+------------------------------------------------------------------+\n");
    printf("|  1. Display System State (Total, Available, Max, Alloc, Need)    |\n");
    printf("|  2. Run Safety Algorithm Check                                   |\n");
    printf("|  3. Request Single Resource (Process ID, Resource ID, Quantity)  |\n");
    printf("|  4. Request Resource Vector (Process ID, r0..rm-1)               |\n");
    printf("|  5. Release Allocated Resources                                  |\n");
    printf("|  6. Reset to Default State (5 Processes, 3 Resources: A, B, C)   |\n");
    printf("|  7. Configure Custom System State (n >= 3, m >= 3)               |\n");
    printf("|  0. Exit                                                         |\n");
    printf("+------------------------------------------------------------------+\n");
}

int main(void) {
    BankerState state;
    int choice;
    int safe_seq[MAX_PROC];

    load_default_state(&state);
    printf("Banker's Algorithm Simulator initialized with default 5x3 state.\n");
    display_state(&state);

    for (;;) {
        print_menu();
        if (!read_int("Select option (0-7): ", &choice)) {
            printf("\nEnd of input reached. Exiting simulator.\n");
            break;
        }

        switch (choice) {
            case 1:
                display_state(&state);
                break;
            case 2:
                safety_check(&state, safe_seq, 1);
                break;
            case 3:
                handle_single_request(&state);
                break;
            case 4:
                handle_vector_request(&state);
                break;
            case 5:
                handle_release(&state);
                break;
            case 6:
                load_default_state(&state);
                printf("\n[OK] System reset to default 5-process, 3-resource state.\n");
                display_state(&state);
                break;
            case 7:
                handle_custom_setup(&state);
                break;
            case 0:
                printf("\nExiting Banker's Algorithm Simulator. Goodbye!\n");
                return 0;
            default:
                printf("  [Error] Unknown option %d. Choose 0 through 7.\n", choice);
                break;
        }
    }

    return 0;
}
