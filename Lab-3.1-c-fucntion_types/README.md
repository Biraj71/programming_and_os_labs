# Lab 5: Classification of C Functions by Arguments and Return Values

A C function can be classified by two properties: does it **take input** (arguments), and does it **return a value**. That gives four types. One program was written, compiled with `gcc`, and run for each.

| Type | Arguments | Return value | File | Output |
|---|---|---|---|---|
| 1 | No | No | `type1.c` | `No arguments and No return!` |
| 2 | No | Yes | `type2.c` | `Got: 42` |
| 3 | Yes | No | `type3.c` | `Sum is: 8` |
| 4 | Yes | Yes | `type4.c` | `Result: 8` |

```bash
gcc type1.c -o type1
./type1
```

## Type 1: No arguments, no return value

`print_something()` only prints a message. Return type is `void`.

![type1](images/type1result.png)

## Type 2: No arguments, with return value

`get_fixed_number()` takes no input and returns `42`. `main()` stores it in `n`.

![type2](images/type2result.png)

## Type 3: With arguments, no return value

`print_sum(5, 3)` adds the numbers and prints the result. The work ends inside the function.

![type3](images/type3result.png)

## Type 4: With arguments, with return value

`add(5, 3)` returns `8`, which `main()` saves in `result`. This is the most common type.

![type4](images/type4result.png)

## Observations

- **`void` return type:** no value is sent back. It cannot be used in an expression like `int x = print_sum(5, 3);`.
- **`(void)` parameter list:** means no input. In C before C23, empty `()` means "arguments not specified", not "no arguments", so `(void)` lets the compiler check calls.
- **`return`:** ends the function immediately and sends one value to the caller. The value must match the declared return type.
- **Pass by value:** arguments are copied (`5` and `3` into `a` and `b`). Changing `a` or `b` inside the function does not change the caller's variables.
- **Stack frame:** each call creates a block on the stack for parameters and local variables, removed when the function returns.
- **Using the result:** in Types 2 and 4 the returned value must be stored (`n`, `result`), otherwise it is lost.
- **Choosing a type:** return a value when the caller needs an answer; use `void` for pure actions like printing; use arguments when the function needs input.

## Conclusion

Knowing the four function types helps write clean, reusable C code. A clear signature shows what a function needs and what it gives back, and avoids mistakes such as missing arguments or ignored return values.
