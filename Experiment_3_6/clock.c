/*
 * Experiment 3.6: Enhanced Clock Page-Replacement Algorithm Simulator
 * Course: Computer Operating Systems
 * Standard: ANSI C89 (Compatible with Open Watcom DOS & DOSBox-X)
 *
 * Implements a 10-page (P0-P9), 5-frame (F0-F4) Enhanced Clock simulator
 * using 1-bit reference (A) and modification (M) fields and circular scan.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define NUM_PAGES  10
#define NUM_FRAMES 5
#define LINE_BUF   128

typedef struct {
    int page;            /* Virtual page ID (0..9), or -1 if empty */
    unsigned int A : 1;  /* Reference bit (1-bit field) */
    unsigned int M : 1;  /* Modification / dirty bit (1-bit field) */
} Frame;

typedef struct {
    Frame frames[NUM_FRAMES];
    int hand;            /* Clock hand index (0..NUM_FRAMES-1) */
    int accesses;
    int hits;
    int faults;
    int replacements;
    int writebacks;
} ClockSim;

static void init_sim(ClockSim *sim) {
    int i;
    for (i = 0; i < NUM_FRAMES; i++) {
        sim->frames[i].page = -1;
        sim->frames[i].A = 0;
        sim->frames[i].M = 0;
    }
    sim->hand = 0;
    sim->accesses = 0;
    sim->hits = 0;
    sim->faults = 0;
    sim->replacements = 0;
    sim->writebacks = 0;
}

static int find_page(const ClockSim *sim, int page) {
    int i;
    for (i = 0; i < NUM_FRAMES; i++) {
        if (sim->frames[i].page == page) {
            return i;
        }
    }
    return -1;
}

static int find_empty_frame(const ClockSim *sim) {
    int i;
    for (i = 0; i < NUM_FRAMES; i++) {
        if (sim->frames[i].page == -1) {
            return i;
        }
    }
    return -1;
}

static int page_class(unsigned int a, unsigned int m) {
    if (a == 0 && m == 0) return 1;
    if (a == 0 && m == 1) return 2;
    if (a == 1 && m == 0) return 3;
    return 4;
}

/*
 * Enhanced Clock Victim Selection:
 *   Pass 1 (First scan):  find first (A=0, M=0); do not alter any bits.
 *   Pass 2 (Second scan): find first (A=0, M=1); clear A=0 on rejected frames.
 *   If no victim found, repeat from Pass 1 (all A bits are now 0).
 */
static int enhancedClock(ClockSim *sim, int *scan_stage) {
    int round, i, k;

    for (round = 1; round <= 2; round++) {
        /* First scan: search for Class 1 (0, 0) without modifying bits */
        for (i = 0; i < NUM_FRAMES; i++) {
            k = (sim->hand + i) % NUM_FRAMES;
            if (sim->frames[k].A == 0 && sim->frames[k].M == 0) {
                *scan_stage = (round == 1) ? 1 : 3;
                return k;
            }
        }
        /* Second scan: search for Class 2 (0, 1); clear A on rejected frames */
        for (i = 0; i < NUM_FRAMES; i++) {
            k = (sim->hand + i) % NUM_FRAMES;
            if (sim->frames[k].A == 0 && sim->frames[k].M == 1) {
                *scan_stage = (round == 1) ? 2 : 4;
                return k;
            }
            sim->frames[k].A = 0;
        }
    }
    *scan_stage = 4;
    return sim->hand;
}

static const char *scan_label(int stage) {
    if (stage == 1) return "First";
    if (stage == 2) return "Second";
    if (stage == 3) return "Restart-First";
    return "Restart-Second";
}

static void show_detail(const ClockSim *sim) {
    int i;
    printf("\n+-------+------+---+---+-------+------+\n");
    printf("| Frame | Page | A | M | Class | Hand |\n");
    printf("+-------+------+---+---+-------+------+\n");
    for (i = 0; i < NUM_FRAMES; i++) {
        if (sim->frames[i].page == -1) {
            printf("|  F%-3d |  --  | - | - |   -   |  %s  |\n",
                   i, (sim->hand == i) ? "<-" : "  ");
        } else {
            int cls = page_class(sim->frames[i].A, sim->frames[i].M);
            printf("|  F%-3d |  P%-2d | %u | %u |   %d   |  %s  |\n",
                   i, sim->frames[i].page,
                   (unsigned)sim->frames[i].A,
                   (unsigned)sim->frames[i].M,
                   cls, (sim->hand == i) ? "<-" : "  ");
        }
    }
    printf("+-------+------+---+---+-------+------+\n");
}

static void show_stats(const ClockSim *sim) {
    double hit_rate = (sim->accesses > 0)
        ? (100.0 * (double)sim->hits / (double)sim->accesses) : 0.0;
    printf("\n--- Simulation Statistics ---\n");
    printf("  Total Accesses : %d\n", sim->accesses);
    printf("  Page Hits      : %d (%.2f%%)\n", sim->hits, hit_rate);
    printf("  Page Faults    : %d\n", sim->faults);
    printf("  Replacements   : %d\n", sim->replacements);
    printf("  Write-backs    : %d\n", sim->writebacks);
    printf("  Clock Hand     : F%d\n", sim->hand);
}

static void access_page(ClockSim *sim, int page, char op) {
    int idx, victim, stage, old_page, old_m;
    char uop = (char)toupper((unsigned char)op);

    if (page < 0 || page >= NUM_PAGES) {
        printf("[Error] Invalid page P%d (valid range: 0..%d).\n",
               page, NUM_PAGES - 1);
        return;
    }
    if (uop != 'R' && uop != 'W') {
        printf("[Error] Invalid operation '%c' (use R or W).\n", op);
        return;
    }

    sim->accesses++;
    idx = find_page(sim, page);
    if (idx != -1) {
        sim->hits++;
        sim->frames[idx].A = 1;
        if (uop == 'W') {
            sim->frames[idx].M = 1;
        }
        printf("[HIT]   access(%d,%c): P%d in F%d -> (A=%u,M=%u), Hand=F%d\n",
               page, uop, page, idx,
               (unsigned)sim->frames[idx].A,
               (unsigned)sim->frames[idx].M, sim->hand);
        return;
    }

    sim->faults++;
    idx = find_empty_frame(sim);
    if (idx != -1) {
        sim->frames[idx].page = page;
        sim->frames[idx].A = 1;
        sim->frames[idx].M = (uop == 'W') ? 1U : 0U;
        sim->hand = (idx + 1) % NUM_FRAMES;
        printf("[LOAD]  access(%d,%c): Fault -> loaded P%d into F%d (A=%u,M=%u), Hand=F%d\n",
               page, uop, page, idx,
               (unsigned)sim->frames[idx].A,
               (unsigned)sim->frames[idx].M, sim->hand);
        return;
    }

    victim = enhancedClock(sim, &stage);
    old_page = sim->frames[victim].page;
    old_m = (int)sim->frames[victim].M;
    sim->replacements++;
    if (old_m) {
        sim->writebacks++;
    }

    sim->frames[victim].page = page;
    sim->frames[victim].A = 1;
    sim->frames[victim].M = (uop == 'W') ? 1U : 0U;
    sim->hand = (victim + 1) % NUM_FRAMES;

    printf("[REPL]  access(%d,%c): Fault -> Victim P%d (F%d) [%s scan, WB=%s]\n",
           page, uop, old_page, victim, scan_label(stage),
           old_m ? "Yes" : "No");
    printf("        Loaded P%d into F%d (A=%u,M=%u), Next Hand=F%d\n",
           page, victim,
           (unsigned)sim->frames[victim].A,
           (unsigned)sim->frames[victim].M, sim->hand);
}

static void modify_flags(ClockSim *sim, int page, int a_val, int m_val) {
    int idx;
    if (page < 0 || page >= NUM_PAGES) {
        printf("[Error] Invalid page P%d (valid range: 0..%d).\n",
               page, NUM_PAGES - 1);
        return;
    }
    if ((a_val != 0 && a_val != 1) || (m_val != 0 && m_val != 1)) {
        printf("[Error] Flags A and M must be 0 or 1.\n");
        return;
    }
    idx = find_page(sim, page);
    if (idx == -1) {
        printf("[Error] Page P%d is not currently resident in RAM.\n", page);
        return;
    }
    sim->frames[idx].A = (unsigned int)a_val;
    sim->frames[idx].M = (unsigned int)m_val;
    printf("[MOD]   modify(%d,%d,%d): F%d (P%d) updated -> (A=%u,M=%u), Class %d\n",
           page, a_val, m_val, idx, page,
           (unsigned)sim->frames[idx].A, (unsigned)sim->frames[idx].M,
           page_class(sim->frames[idx].A, sim->frames[idx].M));
}

static void print_help(void) {
    printf("\nCommands:\n");
    printf("  access(p,R)     Access page p (0..9) for Read\n");
    printf("  access(p,W)     Access page p (0..9) for Write\n");
    printf("  modify(p,A,M)   Set resident page p flags A,M in {0,1}\n");
    printf("  showdetail      Display frame table, bits, class, and hand\n");
    printf("  stats           Display hits, faults, replacements, write-backs\n");
    printf("  reset           Clear all frames and reset statistics\n");
    printf("  help            Show this command list\n");
    printf("  exit            Quit simulator\n");
}

static void trim_line(char *s) {
    int len = (int)strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r' ||
                       s[len - 1] == ' '  || s[len - 1] == '\t')) {
        s[--len] = '\0';
    }
}

int main(void) {
    ClockSim sim;
    char line[LINE_BUF];
    char *p;
    int page, a_val, m_val;
    char op, extra;

    init_sim(&sim);
    printf("============================================================\n");
    printf("  EXPERIMENT 3.6: ENHANCED CLOCK PAGE REPLACEMENT (DOS)\n");
    printf("  Virtual Pages: P0-P9 (10) | Physical Frames: F0-F4 (5)\n");
    printf("============================================================\n");
    printf("Type 'help' for commands, 'exit' to quit.\n");

    for (;;) {
        printf("\nclock> ");
        fflush(stdout);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\nEnd of input reached.\n");
            break;
        }
        trim_line(line);
        p = line;
        while (*p == ' ' || *p == '\t') {
            p++;
        }
        if (*p == '\0') {
            continue;
        }

        if (strcmp(p, "exit") == 0 || strcmp(p, "quit") == 0) {
            printf("Exiting Enhanced Clock Simulator.\n");
            break;
        } else if (strcmp(p, "help") == 0) {
            print_help();
        } else if (strcmp(p, "showdetail") == 0) {
            show_detail(&sim);
        } else if (strcmp(p, "stats") == 0) {
            show_stats(&sim);
        } else if (strcmp(p, "reset") == 0) {
            init_sim(&sim);
            printf("[OK] Simulator reset: all frames empty, hand at F0.\n");
        } else if (sscanf(p, "access ( %d , %c ) %c", &page, &op, &extra) == 2 ||
                   sscanf(p, "access(%d,%c)%c", &page, &op, &extra) == 2) {
            access_page(&sim, page, op);
        } else if (sscanf(p, "modify ( %d , %d , %d ) %c", &page, &a_val, &m_val, &extra) == 3 ||
                   sscanf(p, "modify(%d,%d,%d)%c", &page, &a_val, &m_val, &extra) == 3) {
            modify_flags(&sim, page, a_val, m_val);
        } else {
            printf("[Error] Unknown command: '%s' (type 'help').\n", p);
        }
    }
    return 0;
}
