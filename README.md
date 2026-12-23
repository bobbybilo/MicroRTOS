# MicroRTOS — Real-Time Scheduling Simulator

An AI-assisted educational C project that compares rate-monotonic (RM) and earliest-deadline-first (EDF) scheduling of periodic tasks on a simulated single core.

Each task has a release period, execution budget and relative deadline (at most one period). Every tick releases due jobs, drops overdue unfinished jobs, chooses the highest-priority ready job and executes it for one tick. RM gives priority to shorter periods; EDF to earlier absolute deadlines. Ties are resolved by array order. The model allows preemption at tick boundaries.

## Build and experiment

```sh
gcc -std=c11 -Wall -Wextra -pedantic main.c scheduler.c -o demo
./demo
./demo --overload
gcc -std=c11 -Wall -Wextra -pedantic tests.c scheduler.c -o tests
./tests
```

Default workload utilization = 1/4 + 2/5 + 2/10 = 0.85. The overload option raises it to 1.25. Compare the two policies' completion counts, missed deadlines, worst observed response time and scheduling timeline.

Tests check both scheduling policies on the default workload, overload, completion exactly at the deadline and invalid parameters.

## Important limitations

This replaces the original simple periodic-task demonstration with a discrete preemptive scheduling simulation; it is not an RTOS kernel. It models no interrupts, context switching overhead, synchronization, memory management, hardware timing or jitter. Deadline misses are counted through the simulation horizon; jobs whose deadlines occur beyond it may remain unfinished. Observed response times are not formal worst-case guarantees.

Next: introduce scheduling overhead and task release offsets, then compare the simulation against analytical schedulability bounds.
