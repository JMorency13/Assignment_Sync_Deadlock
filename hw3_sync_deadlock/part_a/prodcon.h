/**
 * prodcon.h — Producer-Consumer Header
 * DO NOT MODIFY THIS FILE.
 */

#ifndef PRODCON_H
#define PRODCON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BUFFER  100
#define MAX_THREADS 10
#define SENTINEL    -1

/* Shared bounded buffer */
typedef struct {
    int     data[MAX_BUFFER];
    int     size;           /* buffer capacity */
    int     in;             /* next insert index */
    int     out;            /* next remove index */
    int     count;          /* current number of items (for debugging) */
} Buffer;

/* Shared state accessible by all threads */
typedef struct {
    Buffer              buffer;
    sem_t               empty;          /* counts empty slots */
    sem_t               full;           /* counts filled slots */
    pthread_mutex_t     mutex;          /* protects buffer access */
    int                 items_per_producer;
    int                 total_produced; /* total items produced (exclude sentinels) */
    int                 total_consumed; /* total items consumed (exclude sentinels) */
    pthread_mutex_t     count_mutex;    /* protects total_produced/total_consumed */
} SharedState;

/* Thread argument */
typedef struct {
    int             tid;        /* thread index (0-based) */
    SharedState     *state;     /* pointer to shared state */
} ThreadArg;

/* Function prototypes — implement these in prodcon.c */
void  buffer_init(Buffer *buf, int size);
void  buffer_insert(Buffer *buf, int item);
int   buffer_remove(Buffer *buf);
void *producer(void *arg);
void *consumer(void *arg);

#endif /* PRODCON_H */
