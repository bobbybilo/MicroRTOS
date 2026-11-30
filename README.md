# MicroRTOS

Cooperative periodic task scheduler simulation in C. This is not a real operating system: no interrupts, context switching or hardware timing.

```sh
gcc -std=c11 -Wall -Wextra main.c -o demo
./demo
```
The demo asserts expected task counts.
