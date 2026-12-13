# Lab 6: Function, Process Creation, Execution and Synchronization

A parent process uses `fork()` to create three child processes. Each child does its own calculation, and the parent waits for all of them with `wait()`.

## Task 1: Multi-processing and parallel execution

| Child | Calculation |
|---|---|
| 1 | 10 + 5 |
| 2 | 50 + 25 |
| 3 | 100 + 200 |

Source: [`process_approach.c`](./process_approach.c)

```bash
gcc process_approach.c -o process_approach
./process_approach
```

Output seen in three runs:

```
[Parent Process] Forking children to perform parallel calculations...

[Child Process 1] Math: 10 + 5 = 15
[Child Process 2] Math: 50 + 25 = 75
[Child Process 3] Math: 100 + 200 = 300

[Parent Process] All children finished their work. Exiting.
```

![output of three runs](images/lab6koresult.png)

## How the program works

- `fork()` returns `0` in the child and the child's PID in the parent.
- `if (pid == 0)` lets only the child run `calculate_sum()`, then `return 0;` ends it.
- Because each child exits, it never reaches the next `fork()`. Result: exactly 3 children (4 processes total). Without the `return`, children would create more children.
- Parent and child have separate memory.
- The parent calls `wait(NULL)` three times, once per child, so the final message prints only after all children have ended.

## Question: do the children always print in order 1, 2, 3?

**No, the order is not guaranteed.** In the runs above the order was 1, 2, 3 every time, but only because each child does a tiny job and they are created one after another. That is a coincidence of timing, not a rule.

Why it can change:

- After `fork()`, parent and children are independent processes; the OS scheduler decides which runs next.
- The scheduler keeps a queue of ready processes and gives each a time slice. On a multi-core CPU, several can run at the same instant on different cores.
- A process can be preempted (context switch) at any time. Timing depends on load, priorities and other programs.
- So whichever child reaches `printf()` first prints first. Output like `Child 2, Child 1, Child 3` is valid.
- The only guaranteed position is the parent's final message: it is always last because of the three `wait(NULL)` calls.

To force an order, the program must enforce it, for example by waiting for each child before creating the next one.

## Conclusion

This lab showed process creation with `fork()`, separate memory per process, and synchronization using `wait()`. The order of child output depends on the OS scheduler and must not be assumed.
