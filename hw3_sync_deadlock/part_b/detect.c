/**
 * detect.c — Deadlock Detection Simulator
 *
 * COP 5614 — Operating Systems
 * Homework 3, Part B
 *
 * Author: [Your Name]
 * Panther ID: [Your Panther ID]
 */

#include "detect.h"

/* ================================================================
 * Input Parsing
 * ================================================================ */

/**
 * Parse input file into SystemState.
 * Returns 0 on success, -1 on error.
 *
 * File format:
 *   <n> <m>
 *   Available: <r1> <r2> ... <rm>
 *   Allocation:
 *   <row 0>
 *   ...
 *   Request:
 *   <row 0>
 *   ...
 */
int parse_input(const char *filename, SystemState *state)
{
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("fopen");
        return -1;
    }

    /* TODO: Read n, m, Available, Allocation matrix, Request matrix.
     *       Use fscanf. Skip the label strings ("Available:", "Allocation:", "Request:").
     *       Hint: fscanf(fp, " Available:"); reads and discards the label.
     */

    fclose(fp);
    return 0;
}

/* ================================================================
 * Detection Algorithm
 * ================================================================ */

/**
 * Run the Deadlock Detection Algorithm.
 *
 * Algorithm:
 *   1. Work = copy of Available
 *      Finish[i] = true if Allocation[i] == 0, else false
 *
 *   2. Repeat:
 *        Scan P0..Pn-1 in order. Find FIRST Pi where:
 *          Finish[i] == false AND Request[i] <= Work (element-wise)
 *        If found:
 *          Work += Allocation[i], Finish[i] = true
 *          Record in finish_order, restart scan from P0
 *        If not found:
 *          Go to step 3
 *
 *   3. Processes with Finish[i] == false are deadlocked.
 */
DetectionResult detect_deadlock(const SystemState *state)
{
    DetectionResult result;
    memset(&result, 0, sizeof(result));

    int work[MAX_RESOURCES];
    int n = state->n;
    int m = state->m;

    /* Step 1: Initialize Work and Finish */
    /* TODO: Copy Available to Work.
     *       Set Finish[i] = true if ALL Allocation[i][j] == 0, else false.
     */

    /* Step 2: Find processes that can finish */
    /* TODO: Repeatedly scan P0..Pn-1.
     *       For each unfinished Pi, check if Request[i] <= Work (all resource types).
     *       If yes: Work += Allocation[i], mark finished, record order, restart scan.
     *       If no progress in a full scan, stop.
     */

    /* Step 3: Determine result */
    /* TODO: If all Finish == true, no deadlock.
     *       Otherwise, deadlock detected.
     */

    return result;
}

/* ================================================================
 * Output Functions
 * ================================================================ */

/**
 * Print the system state header.
 */
void print_state(const SystemState *state)
{
    printf("System state:\n");
    printf("  Processes: %d, Resource types: %d\n", state->n, state->m);
    printf("  Available: [");
    for (int j = 0; j < state->m; j++) {
        if (j > 0) printf(", ");
        printf("%d", state->available[j]);
    }
    printf("]\n");
}

/**
 * Print detection result.
 *
 * Format for no deadlock:
 *   Result: NO DEADLOCK
 *   Finish sequence: <P0, P2, P1, ...>
 *
 * Format for deadlock:
 *   Result: DEADLOCK DETECTED
 *   Deadlocked processes: {P1, P3, P4}
 */
void print_result(const SystemState *state, const DetectionResult *result)
{
    /* TODO: Print result based on result->deadlock.
     *       If no deadlock: print finish sequence from result->finish_order.
     *       If deadlock: print set of processes where finish[i] == false.
     */
}

/* ================================================================
 * Main
 * ================================================================ */

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    SystemState state;
    memset(&state, 0, sizeof(state));

    if (parse_input(argv[1], &state) != 0) {
        fprintf(stderr, "Error: failed to parse input file '%s'\n", argv[1]);
        return 1;
    }

    print_state(&state);
    printf("\nRunning Detection Algorithm...\n\n");

    DetectionResult result = detect_deadlock(&state);
    print_result(&state, &result);

    return 0;
}
