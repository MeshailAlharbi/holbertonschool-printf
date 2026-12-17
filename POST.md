# What an AI Code Reviewer Got Right, and Wrong, About My printf in C

Published on Medium: https://medium.com/@meshailalharbi38/what-an-ai-code-reviewer-got-right-and-wrong-about-my-printf-in-c-25c138e0af6d

## Introduction

One of the first large C projects at Holberton School is re-implementing `printf`. My `_printf` is five files and about 140 lines, and supports `%c`, `%s`, `%%`, `%d` and `%i`. It follows strict rules: only `write`, `malloc`, `free` and the `va_*` macros, strict gcc flags, the Betty style, and no global variables.

The design is layered. `_printf` walks the format string and sends plain characters to `_putchar`. After a `%`, `print_spec` dispatches to `print_str`, `print_int` or `_putchar`. Every character ends in a single `write` call, with no buffer.

I used an AI tool as a code reviewer, not to improve the code, but to see how well it reasons about low-level C. I checked every claim below by running code on glibc 2.39.

## Focus Area

I chose **Error Handling & Edge Cases**. A `printf` implementation receives inputs it cannot control: a NULL format, NULL string arguments, unknown specifiers, a trailing `%`, and boundary values such as `INT_MIN`. In C, mishandling any of these does not produce a clean error. It produces a crash or undefined behavior. My code handles several of these cases explicitly, and it also depends on `write` succeeding. That makes it a good test of whether an AI can reason about failure paths, which is a known weak spot for these tools.

## AI Prompt

This is the exact prompt I used, followed by the full contents of the five source files, each preceded by its file name:

```
You are acting as a code reviewer for a C project. Do NOT rewrite, optimize, or fix the code, and do not provide corrected versions of any function. Only review it and explain your findings.

Context: this is a re-implementation of the C printf function, written for a school project with these constraints:
- Allowed functions: write, malloc, free, va_start, va_end, va_copy, va_arg
- Compiled with: gcc -Wall -Werror -Wextra -pedantic -std=gnu89
- Betty coding style, no global variables
- Required conversion specifiers: %c, %s, %%, %d, %i

Please give feedback on each of the following areas, with a separate heading for each:
1. Code structure and readability
2. Logical correctness (does the output and return value match the standard printf?)
3. Memory safety and low-level concerns
4. Edge cases and undefined behavior
5. Efficiency and architectural decisions

For every issue you report, state the file and line, explain why it is a problem, and rate its severity (critical / moderate / minor / style). If you are not sure about something, say so.

Here is the full codebase:
```

## Summary of AI Feedback

The AI said it compiled the code and compared it with glibc, and it marked those results as tested. It followed the instruction not to rewrite anything. Its main points were:

- **Error handling, its main concern:** failed writes add -1 to the count instead of returning -1, `print_str` ignores write failures, and an unknown specifier always returns 2.
- **Edge cases:** the required specifiers match glibc, including `INT_MIN` and a NULL `%s`. A trailing `%` prints text before returning -1, and an unsupported width such as `%5d` leaves its argument unread, which it called harmless.
- **Design:** passing `va_list` by pointer, calling `va_end` on every exit, and the `INT_MIN` handling are all correct. Its other notes were about performance and style.

It reported no critical issues.

## Critical Evaluation

I re-ran every claim marked as tested, and three tests the AI did not run.

**Where it was right.** Every tested claim held. Closing stdout made `_printf` return -6, a number that is neither a count nor -1. The most useful finding was that `print_str` ignores `_putchar`'s return value. A failed write is invisible for `%s` but partly visible for `%c` and `%d`, so error behavior depends on the specifier. The trailing-`%` difference was also real: my code writes `abc` and returns -1, while glibc writes nothing. The AI also correctly noted that the C standard leaves both this case and a NULL `%s` undefined.

**Where I disagree.**

1. **It called a crash harmless.** The AI noticed that `%5d` leaves its integer unread, but said this was harmless. I ran `_printf("%5d %s\n", 42, "hi")` and the program crashed with a segmentation fault. The 42 is never consumed, so `%s` reads it as a `char *`. Real `printf` prints `   42 hi`. The AI saw the mechanism and missed its consequence. A crash on a valid format string is moderate, not minor.
2. **It confused the standard with the implementation.** It said glibc's behavior with a NULL format is undefined and often a crash. On glibc 2.39, `printf(NULL)` returned -1 without crashing. The standard leaves it undefined, but glibc checks for NULL explicitly.
3. **Its benchmark for write errors was wrong in practice.** It said standard `printf` returns a negative value on an output error. With stdout closed, glibc's `printf` returned 12, and the error only appeared at `fflush`, because glibc buffers its output. The issue in my code is still real, but the reason is that my own doc comment promises -1 on error.

**Unsafe advice.** None. The AI gave no code, so it gave nothing unsafe to copy.

**What I could not verify.** I could not confirm why glibc writes nothing before rejecting a trailing `%`. I only tested glibc 2.39, so I cannot say whether its NULL-format check holds in every version.

## Reflection on AI as a Reviewer

**Strengths.** The review was fast and well organized, and it found the real weakness of this code: error propagation. When the AI actually ran something, its result was reliable. It also flagged some of its own uncertainty instead of guessing.

**Limitations.** Its errors followed a pattern: they were in claims it did not test, especially about glibc, where it relied on general knowledge of the C standard. It also judged each line on its own, which is why it saw an unread argument but not the crash two specifiers later.

**Risks.** The tone was equally confident for correct and incorrect claims. The label "tested" adds trust, but it only covered part of the review. The most dangerous mistake was not a wrong fact but a wrong severity. A reviewer who trusted "harmless" would have shipped a crash.

## Conclusion

AI is useful as a first-pass reviewer of systems code: it produces a list of hypotheses quickly. It should not be trusted for final judgments about undefined behavior, library behavior, or severity. In C those judgments decide whether a program crashes, and the AI made its biggest mistakes exactly there. My rule after this project: trust a claim from an AI reviewer only once I have reproduced it, and treat its severity ratings as a starting point, not an answer.
