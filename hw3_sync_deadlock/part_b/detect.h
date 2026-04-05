/**
 * detect.h — Deadlock Detection Header
 * DO NOT MODIFY THIS FILE.
 */

#ifndef DETECT_H
#define DETECT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PROCESSES   20
#define MAX_RESOURCES   10

/* System state */
typedef struct {
    int n;                                      /* number of processes */
    int m;                                      /* number of resource types */
    int available[MAX_RESOURCES];                /* available instances */
    int allocation[MAX_PROCESSES][MAX_RESOURCES]; /* current allocation */
    int request[MAX_PROCESSES][MAX_RESOURCES];    /* pending requests */
} SystemState;

/* Detection result */
typedef struct {
    bool    deadlock;                       /* true if deadlock detected */
    bool    finish[MAX_PROCESSES];          /* finish[i] = true if Pi can finish */
    int     finish_order[MAX_PROCESSES];    /* order in which processes finished */
    int     num_finished;                   /* how many processes finished */
} DetectionResult;

/* Function prototypes — implement these in detect.c */
int              parse_input(const char *filename, SystemState *state);
DetectionResult  detect_deadlock(const SystemState *state);
void             print_state(const SystemState *state);
void             print_result(const SystemState *state, const DetectionResult *result);

#endif /* DETECT_H */
