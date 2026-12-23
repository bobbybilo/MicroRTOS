#include "scheduler.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    TaskStats stats[3]; int trace[40];
    TaskSpec feasible[]={{4,1,4},{5,2,5},{10,2,10}};
    for (int p=0;p<2;++p) {
        assert(simulate(feasible,3,40,(Policy)p,stats,trace)==0);
        assert(stats[0].released==10 && stats[1].released==8 && stats[2].released==4);
        for(int i=0;i<3;++i) {
            assert(stats[i].missed==0);
            assert(stats[i].completed==stats[i].released);
        }
    }
    TaskSpec impossible[]={{2,2,2},{2,2,2}};
    assert(simulate(impossible,2,4,EARLIEST_DEADLINE,stats,trace)==0);
    assert(stats[0].completed==2 && stats[1].missed==2);
    TaskSpec exact[]={{3,3,3}};
    assert(simulate(exact,1,3,RATE_MONOTONIC,stats,trace)==0);
    assert(stats[0].completed==1 && stats[0].missed==0);
    TaskSpec invalid[]={{0,1,1}};
    assert(simulate(invalid,1,10,RATE_MONOTONIC,stats,trace)==-1);
    puts("5 scheduler test scenarios passed");
    return 0;
}
