#include "scheduler.h"
#include <limits.h>
#include <stdlib.h>
#include <string.h>

typedef struct { unsigned remaining, release, due; } Job;

int simulate(const TaskSpec *tasks, size_t count, unsigned horizon,
             Policy policy, TaskStats *stats, int *trace) {
    if (!tasks || !stats || !trace || count == 0 || count > 1000 ||
        horizon == 0 || horizon > UINT_MAX/2 ||
        (policy != RATE_MONOTONIC && policy != EARLIEST_DEADLINE)) return -1;
    for (size_t i=0; i<count; ++i) {
        TaskSpec t=tasks[i];
        if (t.period==0 || t.execution==0 || t.deadline==0 ||
            t.deadline>t.period || t.period>UINT_MAX/2) return -1;
    }
    Job *jobs=calloc(count,sizeof(*jobs));
    if (!jobs) return -1;
    memset(stats,0,count*sizeof(*stats));
    for (unsigned tick=0; tick<horizon; ++tick) {
        int best=-1;
        unsigned best_key=UINT_MAX;
        for (size_t i=0; i<count; ++i) {
            if (jobs[i].remaining && jobs[i].due==tick) {
                ++stats[i].missed;
                jobs[i].remaining=0;
            }
            if (tick%tasks[i].period==0) {
                jobs[i]=(Job){tasks[i].execution,tick,tick+tasks[i].deadline};
                ++stats[i].released;
            }
            if (jobs[i].remaining) {
                unsigned key=policy==RATE_MONOTONIC?tasks[i].period:jobs[i].due;
                if (key<best_key) { best_key=key; best=(int)i; }
            }
        }
        trace[tick]=best;
        if (best>=0 && --jobs[best].remaining==0) {
            unsigned response=tick+1-jobs[best].release;
            ++stats[best].completed;
            if (response>stats[best].response_max) stats[best].response_max=response;
        }
    }
    for (size_t i=0;i<count;++i)
        if (jobs[i].remaining && jobs[i].due==horizon) ++stats[i].missed;
    free(jobs);
    return 0;
}
