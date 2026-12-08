# 0. AI: Pre-processor Co-pilot

## Task description

This exercise uses a deliberately unsafe C `MAX(a, b)` macro to examine two common preprocessor hazards: missing expression grouping and repeated evaluation of macro arguments. The AI-assisted review is then used to produce a safer implementation and a conditional debug-logging example using standard C99 facilities.

## AI tool

ChatGPT

## Files

- [`initial_flawed_max.c`](./initial_flawed_max.c) — the intentionally flawed pre-AI macro and example calls.
- [`refactored_max_debug.c`](./refactored_max_debug.c) — the reviewed implementation, typed inline function, guarded macros, and optional debug logging.

## 1. Initial code

```c
#define MAX(a, b) a > b ? a : b
```

The macro has no parentheses around its replacement expression or parameters. It also substitutes the first argument twice, which can repeat side effects.

## 2. AI safety-inspector prompt

> Act as a Senior C Developer conducting a pre-compilation safety inspection. Review this intentionally flawed C function-like macro:
>
> `#define MAX(a, b) a > b ? a : b`
>
> Focus specifically on (1) operator-precedence and expression-grouping bugs when the macro is embedded in a larger expression, and (2) side-effect bugs caused by evaluating a macro argument more than once (for example, `MAX(i++, 5)`). Show the preprocessor expansion of at least one problematic call, explain the incorrect or surprising behavior, and provide a corrected implementation. Distinguish a minimal parenthesized macro fix from a safer approach that guarantees each argument is evaluated once. Do not simply say “add parentheses”; explain the limits of that fix.

## 3. AI safety-inspection findings

### Operator precedence

For `10 * MAX(2, 3)`, preprocessing produces:

```c
10 * 2 > 3 ? 2 : 3
```

Multiplication is evaluated before the relational comparison, so the expression behaves as `(10 * 2 > 3) ? 2 : 3` and returns `2`, not the expected `30`.

### Repeated evaluation

`MAX(i++, 5)` expands to:

```c
i++ > 5 ? i++ : 5
```

The first argument appears twice in the expansion. Depending on the comparison result, the increment expression can be evaluated twice.

### Correction and limitation

A minimal macro correction is:

```c
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
```

This improves grouping and precedence, but it still may evaluate the selected argument more than once. Parentheses alone do not solve side-effect problems.

The final source instead uses a typed inline function:

```c
static inline int max_int(int a, int b)
{
    return (a > b) ? a : b;
}

#define MAX(a, b) max_int((a), (b))
```

Each argument expression is evaluated once as a function argument. This implementation is specifically for `int`; a broader API would need suitable type-specific functions or a carefully designed type-generic interface. C does not specify the order in which separate function arguments are evaluated.

## 4. Conditional code-generator prompt

> Act as a Senior C Developer and conditional-compilation specialist. Generate production-minded, portable C99 scaffolding for an optional debug mode that supports the MAX macro demonstration. Meet all of these requirements:
>
> 1. Use an `ENABLE_DEBUG` compile-time switch with a sensible default of disabled, and allow the build to enable it with `-DENABLE_DEBUG=1`.
> 2. When enabled, define a variadic `DEBUG_LOG(...)` macro that writes to `stderr` and includes source file, line number, and function name using `__FILE__`, `__LINE__`, and `__func__`.
> 3. When disabled, `DEBUG_LOG(...)` must compile to a no-op that does not evaluate its arguments or produce logging output.
> 4. Protect public macro definitions with `#ifndef` guards so callers can override them without redefinition warnings.
> 5. Wrap the multi-statement enabled logging macro in the `do { ... } while (0)` idiom so it behaves safely in `if/else` statements.
> 6. Include a small usage example showing how to log the result of `MAX`, plus exact compile commands for debug-enabled and debug-disabled builds.
>
> Use standard C99 facilities only; explain any portability or evaluation caveats. Return complete compilable code, not pseudocode.

## 5. Generated implementation

The final source file implements the requested compile-time switch and guarded variadic logging macro. The enabled version writes file, line, and function metadata to standard error. The disabled version expands to `((void)0)`, so its arguments are not evaluated.

Compile with debug logging enabled:

```sh
cc -std=c99 -Wall -Wextra -Wpedantic -DENABLE_DEBUG=1 refactored_max_debug.c -o demo
./demo
```

Compile with debug logging disabled:

```sh
cc -std=c99 -Wall -Wextra -Wpedantic refactored_max_debug.c -o demo
./demo
```

## 6. Reflection

AI can expose preprocessor defects before compilation by tracing macro expansion and testing how operator precedence and repeated argument evaluation change a real expression. That early review is valuable because a macro may compile successfully while still producing incorrect results or triggering unintended side effects; AI therefore adds a fast review layer, while the developer must still verify the fix with compiler warnings and tests.

## 7. Visual evidence

Add genuine screenshots of the ChatGPT interaction showing the safety-inspector prompt and response, and the conditional-code-generator prompt and response. Save them in a `screenshots/` subfolder and link them here. Screenshots have not been added yet; no evidence has been fabricated.
