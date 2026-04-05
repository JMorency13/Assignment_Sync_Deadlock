/**
 * prodcon.c — Producer-Consumer with Bounded Buffer
 *
 * COP 5614 — Operating Systems
 * Homework 3, Part A
 *
 * Author: [Your Name]
 * Panther ID: [Your Panther ID]
 */

#include "prodcon.h"

/* ================================================================
 * Buffer Operations
 * ================================================================ */

/**
 * Initialize the circular buffer.
 */
void buffer_init(Buffer *buf, int size)
{
    /* TODO: Initialize buffer fields */
}

/**
 * Insert an item into the buffer.
 * Precondition: caller holds the mutex and an empty slot is available.
 */
void buffer_insert(Buffer *buf, int item)
{
    /* TODO: Insert item at buf->in, advance index with wraparound */
}

/**
 * Remove and return an item from the buffer.
 * Precondition: caller holds the mutex and a filled slot is available.
 */
int buffer_remove(Buffer *buf)
{
    /* TODO: Remove item at buf->out, advance index with wraparound */
    return -1;  /* placeholder */
}

/* ================================================================
 * Thread Functions
 * ================================================================ */

/**
 * Producer thread function.
 *
 * Each producer generates 'items_per_producer' items (integers starting
 * from a value based on its tid to ensure uniqueness across producers).
 *
 * Synchronization order:
 *   1. sem_wait(&empty)   — wait for an empty slot
 *   2. mutex_lock         — enter critical section
 *   3. buffer_insert      — insert item
 *   4. mutex_unlock       — leave critical section
 *   5. sem_post(&full)    — signal that a slot is filled
 */
void *producer(void *arg)
{
    ThreadArg *targ = (ThreadArg *)arg;
    int tid = targ->tid;
    SharedState *s = targ->state;

    /* TODO: Produce items_per_producer items.
     *       Item values: tid * items_per_producer + 1, +2, ..., +items_per_producer
     *       This ensures unique item values across all producers.
     *       Print: "Producer <tid>: produced item <value>\n"
     *       Update total_produced (protect with count_mutex).
     */

    return NULL;
}

/**
 * Consumer thread function.
 *
 * Consumers loop, removing items from the buffer. When a consumer
 * receives the SENTINEL value (-1), it exits.
 *
 * Synchronization order:
 *   1. sem_wait(&full)    — wait for a filled slot
 *   2. mutex_lock         — enter critical section
 *   3. buffer_remove      — remove item
 *   4. mutex_unlock       — leave critical section
 *   5. sem_post(&empty)   — signal that a slot is empty
 */
void *consumer(void *arg)
{
    ThreadArg *targ = (ThreadArg *)arg;
    int tid = targ->tid;
    SharedState *s = targ->state;

    /* TODO: Loop: remove items, print, update total_consumed.
     *       If item == SENTINEL, break (don't count it).
     *       Print: "Consumer <tid>: consumed item <value>\n"
     */

    return NULL;
}

/* ================================================================
 * Main
 * ================================================================ */

int main(int argc, char *argv[])
{
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <buffer_size> <num_producers> <num_consumers> <items_per_producer>\n",
                argv[0]);
        return 1;
    }

    int buffer_size       = atoi(argv[1]);
    int num_producers     = atoi(argv[2]);
    int num_consumers     = atoi(argv[3]);
    int items_per_producer = atoi(argv[4]);

    /* Validate arguments */
    if (buffer_size < 1 || buffer_size > MAX_BUFFER ||
        num_producers < 1 || num_producers > MAX_THREADS ||
        num_consumers < 1 || num_consumers > MAX_THREADS ||
        items_per_producer < 1) {
        fprintf(stderr, "Invalid arguments.\n");
        return 1;
    }

    /* TODO:
     * 1. Initialize SharedState (buffer, semaphores, mutexes, counters)
     * 2. Create producer threads
     * 3. Create consumer threads
     * 4. Join all producer threads
     * 5. Send SENTINEL values (one per consumer) into the buffer
     *    using the same semaphore protocol as producers
     * 6. Join all consumer threads
     * 7. Print summary:
     *      --- Summary ---
     *      Total produced: <N>
     *      Total consumed: <N>
     *      Buffer state: empty
     * 8. Destroy semaphores and mutexes
     */

    return 0;
}
