/* Experiment 3.2 - Process Termination Simulation
 * Built upon Experiment 3.1 (lab01.c).
 * ANSI C (C89), compatible with DOSBox and Open Watcom DOS compiler.
 * This is a simulation: no real OS processes are created or terminated.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_SIZE 128

typedef struct {
    int pid;
    int ppid;
    int priority;
    char state[8];
} PCB;

typedef struct Process {
    PCB pcb;
    struct Process *child;    /* First child in process tree */
    struct Process *sibling;  /* Next child of same parent */
    struct Process *next;     /* Next PCB in global process list */
} Process;

static Process *root = NULL;
static Process *head = NULL;
static Process *tail = NULL;
static int total = 0;

static Process *find_process(int pid)
{
    Process *p;
    for (p = head; p != NULL; p = p->next) {
        if (p->pcb.pid == pid) return p;
    }
    return NULL;
}

static Process *new_process(int pid, int ppid, int priority)
{
    Process *p = (Process *)malloc(sizeof(Process));
    if (p == NULL) return NULL;

    p->pcb.pid = pid;
    p->pcb.ppid = ppid;
    p->pcb.priority = priority;
    strcpy(p->pcb.state, "READY");
    p->child = NULL;
    p->sibling = NULL;
    p->next = NULL;
    return p;
}

static void append_to_list(Process *p)
{
    if (tail == NULL) head = p;
    else tail->next = p;
    tail = p;
    ++total;
}

/* Create a PCB, insert it into the tree and the global PCB list. */
static int createpc(int pid, int ppid, int priority)
{
    Process *parent;
    Process *child;
    Process *last;

    if (pid <= 0 || ppid < 0 || priority < 0) {
        puts("Error: invalid PID, parent PID, or priority.");
        return -1;
    }
    if (find_process(pid) != NULL) {
        puts("Error: PID already exists.");
        return -1;
    }
    parent = find_process(ppid);
    if (parent == NULL) {
        puts("Error: parent PID does not exist.");
        return -1;
    }

    child = new_process(pid, ppid, priority);
    if (child == NULL) {
        puts("Error: cannot allocate a PCB.");
        return -1;
    }

    if (parent->child == NULL) {
        parent->child = child;
    } else {
        last = parent->child;
        while (last->sibling != NULL) last = last->sibling;
        last->sibling = child;
    }

    append_to_list(child);
    printf("Created PID=%d, PPID=%d, priority=%d\n",
           pid, ppid, priority);
    return 0;
}

/* Detach target process subtree safely from its parent's child/sibling chain. */
static int detach_from_parent(Process *target)
{
    Process *parent;
    Process *prev;

    if (target == NULL) return -1;

    parent = find_process(target->pcb.ppid);
    if (parent == NULL) return -1;

    if (parent->child == target) {
        parent->child = target->sibling;
        target->sibling = NULL;
        return 0;
    }

    prev = parent->child;
    while (prev != NULL && prev->sibling != target) {
        prev = prev->sibling;
    }
    if (prev == NULL) return -1;

    prev->sibling = target->sibling;
    target->sibling = NULL;
    return 0;
}

/* Remove a single PCB node from the global process linked list. */
static int remove_from_list(Process *target)
{
    Process *prev;
    Process *curr;

    prev = NULL;
    curr = head;
    while (curr != NULL) {
        if (curr == target) {
            if (prev == NULL) head = curr->next;
            else prev->next = curr->next;

            if (curr == tail) tail = prev;

            curr->next = NULL;
            --total;
            return 0;
        }
        prev = curr;
        curr = curr->next;
    }
    return -1;
}

/* Recursively terminate a detached subtree in post-order (children before parent). */
static int destroy_subtree(Process *node)
{
    Process *c;
    Process *next_sibling;
    int removed;

    if (node == NULL) return 0;

    removed = 0;
    c = node->child;
    node->child = NULL;

    while (c != NULL) {
        next_sibling = c->sibling;
        c->sibling = NULL;
        removed += destroy_subtree(c);
        c = next_sibling;
    }

    strcpy(node->pcb.state, "TERM");
    remove_from_list(node);
    printf("Terminated PID=%d (PPID=%d)\n",
           node->pcb.pid, node->pcb.ppid);
    free(node);

    return removed + 1;
}

/* Terminate a process and recursively cascade-terminate all of its descendants. */
static int terminatepc(int pid)
{
    Process *target;
    int removed;

    if (pid < 0) {
        puts("Error: invalid PID.");
        return -1;
    }
    if (pid == 0) {
        puts("Error: root process (PID 0) cannot be terminated.");
        return -1;
    }

    target = find_process(pid);
    if (target == NULL) {
        puts("Error: PID does not exist.");
        return -1;
    }

    if (detach_from_parent(target) != 0) {
        puts("Error: cannot detach process from parent.");
        return -1;
    }

    removed = destroy_subtree(target);
    printf("Termination complete: removed %d process(es). Remaining (including root): %d\n",
           removed, total);
    return 0;
}

/* Print every PCB and its direct children. */
static void showdetail(void)
{
    Process *p;
    Process *c;

    puts("\nPID  PPID  PRIO  STATE   CHILDREN");
    puts("-----------------------------------------");
    for (p = head; p != NULL; p = p->next) {
        printf("%-4d %-5d %-5d %-7s ", p->pcb.pid,
               p->pcb.ppid, p->pcb.priority, p->pcb.state);
        if (p->child == NULL) printf("(none)");
        for (c = p->child; c != NULL; c = c->sibling) {
            printf("%d(prio%d) ", c->pcb.pid, c->pcb.priority);
        }
        putchar('\n');
    }
    printf("Total processes (including root): %d\n\n", total);
}

/* Print process hierarchy and return its deepest level. */
static int show_subtree(const Process *p, int depth)
{
    const Process *c;
    int i;
    int levels;
    int child_levels;

    for (i = 0; i < depth; ++i) printf("  ");
    printf("PID %d (PPID=%d, prio=%d)\n",
           p->pcb.pid, p->pcb.ppid, p->pcb.priority);

    levels = depth + 1;
    for (c = p->child; c != NULL; c = c->sibling) {
        child_levels = show_subtree(c, depth + 1);
        if (child_levels > levels) levels = child_levels;
    }
    return levels;
}

static void showtree(void)
{
    int levels;
    puts("\nPROCESS TREE");
    levels = show_subtree(root, 0);
    printf("Tree levels (root is level 1): %d\n\n", levels);
}

static void showhelp(void)
{
    puts("Commands:");
    puts("  createpc(pid,ppid,priority) - create a child process");
    puts("  terminatepc(pid)            - terminate process and descendants");
    puts("  showdetail                  - show PCBs and children");
    puts("  showtree                    - show process hierarchy");
    puts("  help                        - show commands");
    puts("  exit                        - quit");
}

int main(void)
{
    char line[INPUT_SIZE];
    int pid;
    int ppid;
    int priority;
    int scanned;
    int used;
    Process *p;
    Process *next;

    root = new_process(0, -1, 0);
    if (root == NULL) {
        puts("Error: cannot create root PCB.");
        return 1;
    }
    append_to_list(root);

    puts("Experiment 3.2 - Process Termination Simulation");
    puts("Root process: PID 0");
    showhelp();

    for (;;) {
        printf("cmd> ");
        if (fgets(line, sizeof(line), stdin) == NULL) break;
        line[strcspn(line, "\r\n")] = '\0';

        if (strcmp(line, "exit") == 0) {
            break;
        } else if (strcmp(line, "showdetail") == 0) {
            showdetail();
        } else if (strcmp(line, "showtree") == 0) {
            showtree();
        } else if (strcmp(line, "help") == 0) {
            showhelp();
        } else if (strncmp(line, "createpc", 8) == 0) {
            used = 0;
            scanned = sscanf(line, "createpc(%d,%d,%d) %n",
                             &pid, &ppid, &priority, &used);
            if (scanned == 3 && used > 0 && line[used] == '\0') {
                createpc(pid, ppid, priority);
            } else {
                puts("Usage: createpc(pid,ppid,priority)");
                puts("Example: createpc(1,0,2)");
            }
        } else if (strncmp(line, "terminatepc", 11) == 0) {
            used = 0;
            scanned = sscanf(line, "terminatepc(%d) %n",
                             &pid, &used);
            if (scanned == 1 && used > 0 && line[used] == '\0') {
                terminatepc(pid);
            } else {
                puts("Usage: terminatepc(pid)");
                puts("Example: terminatepc(2)");
            }
        } else if (line[0] != '\0') {
            puts("Unknown command. Type help.");
        }
    }

    p = head;
    while (p != NULL) {
        next = p->next;
        free(p);
        p = next;
    }
    head = NULL;
    tail = NULL;
    root = NULL;
    total = 0;

    puts("Simulation finished.");
    return 0;
}
