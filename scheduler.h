#ifndef SCHEDULER_H
#define SCHEDULER_H
#include <stddef.h>

typedef struct { unsigned period, execution, deadline; } TaskSpec;
typedef struct { unsigned released, completed, missed, response_max; } TaskStats;
typedef enum { RATE_MONOTONIC, EARLIEST_DEADLINE } Policy;

/* Discrete single-core simulation. Jobs with missed deadlines are dropped.
 * A trace entry is a task index or -1 (idle). Statistics count only events
 * observed through the horizon, including deadlines exactly at its end.
 * Returns 0 on success, -1 on invalid input or allocation failure. */
int simulate(const TaskSpec *tasks, size_t count, unsigned horizon,
             Policy policy, TaskStats *stats, int *trace);
#endif
