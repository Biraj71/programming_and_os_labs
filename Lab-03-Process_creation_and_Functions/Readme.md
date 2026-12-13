# Lab 3: Process Creation and C Functions

This lab covers how Linux creates processes with `fork()`, and how C functions pass data with and without arguments and return values.

| File | Description |
|---|---|
| `fork_simple.c` | One `fork()` call, PID printed before and after |
| `function_no_args.c` | Function with no arguments and no return value |
| `function_args_return.c` | Functions with arguments and return values |
| `fork_twice.c` | Two consecutive `fork()` calls |
| `fork_memory.c` | Is a variable shared between parent and child? |

Compile and run any file:

```bash
gcc fork_simple.c -o fork_simple
./fork_simple
```

---

## 1. Simple `fork()`

`fork()` creates a copy of the running process (the child). Both parent and child continue from the line after `fork()`.

- "Before fork" is printed **once** (only the original process exists).
- "After fork" is printed **twice**, once by each process, each with its own PID.

Sample output (PIDs differ on every run):

```
Before fork | My PID: 5060
After fork  | My PID: 5060
After fork  | My PID: 5061
```

![fork simple output](images/fork_simple_output.png)

---

## 2. Function with no arguments, no return value

`print_msg()` has return type `void` and takes nothing. It is called twice, so the message prints twice.

```
Hello from function!
Hello from function!
```

![function output](images/function_no_args_output.png)

---

## 3. Function with arguments and return value

`jode(a, b)` returns `a + b`; `ghataue(a, b)` returns `a - b`. Both are called with `15` and `10`.

```
The sum is: 25
The difference is: 5
```

![function with return](images/function_args_return_output.png)

---

## 4. Process creation experiments

### 4.1 Two consecutive `fork()` calls

**How many processes?** 4 in total: the original plus 3 new ones. `n` consecutive forks give `2^n` processes, so `2^2 = 4`.

**Process tree**

```
            P0 (original)
           /      \
   fork #1/        \fork #2
         P1         P2
         |
  fork #2|(by P1)
         P3
```

| Process | Parent | Created by |
|---|---|---|
| P0 | none | started by the shell |
| P1 | P0 | first `fork()` called by P0 |
| P2 | P0 | second `fork()` called by P0 |
| P3 | P1 | second `fork()` called by P1 |

**Why "New Process" prints four times:** the text has no `\n`, so it sits in the stdio output buffer when `fork()` happens (when output goes to a pipe or file, or the terminal does not flush it). Every child gets a copy of that buffer, and each of the four processes flushes its own copy on exit.

![two forks output](images/fork_twice_output.png)

### 4.2 Parent and child memory

```
Child: 200
Parent: 100
```

- Child prints `200`, parent prints `100`.
- After `fork()` the child gets a **copy** of the parent's address space. `shared_var` is not actually shared.
- Linux uses **copy-on-write**: pages are physically copied only when one process writes to them.
- The parent calls `wait(NULL)`, so the child's line prints first.

![memory output](images/fork_memory_output.png)

---

## Learning outcomes

- `fork()` duplicates a process; parent and child run the same code independently.
- Every `fork()` call doubles the number of running processes.
- Each process has its own separate memory space.
- Practiced C functions with and without arguments/return values, and compiling with `gcc`.
