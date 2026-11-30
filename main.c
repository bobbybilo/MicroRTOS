#include <stdio.h>
#include <assert.h>
typedef struct {unsigned period,next,runs;} Task;
int main(void){Task tasks[]={{2,0,0},{5,0,0}};for(unsigned tick=0;tick<20;tick++){for(unsigned i=0;i<2;i++){if(tick==tasks[i].next){tasks[i].runs++;tasks[i].next+=tasks[i].period;printf("tick %u task %u\n",tick,i);}}}assert(tasks[0].runs==10&&tasks[1].runs==4);return 0;}
