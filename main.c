#include "scheduler.h"
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
    int overload=0;
    if (argc>2 || (argc==2 && strcmp(argv[1],"--overload")!=0)) {
        fprintf(stderr,"usage: demo [--overload]\n"); return 1;
    }
    if (argc==2) overload=1;
    TaskSpec tasks[]={{4,1,4},{5,overload?4u:2u,5},{10,2,10}};
    TaskStats stats[3];
    int trace[40];
    for (int p=0;p<2;++p) {
        Policy policy=p==0?RATE_MONOTONIC:EARLIEST_DEADLINE;
        if (simulate(tasks,3,40,policy,stats,trace)!=0) return 1;
        printf("%s\n",p==0?"Rate monotonic":"Earliest deadline first");
        printf("task,released,completed,missed,max_response_ticks\n");
        for (size_t i=0;i<3;++i)
            printf("%zu,%u,%u,%u,%u\n",i,stats[i].released,stats[i].completed,
                   stats[i].missed,stats[i].response_max);
        printf("timeline ('.' = idle): ");
        for (unsigned i=0;i<40;++i)
            putchar(trace[i]<0?'.':'0'+trace[i]);
        putchar('\n');
    }
    return 0;
}
