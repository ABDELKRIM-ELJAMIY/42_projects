*This project has been created as part of the 42 curriculum by abeljami, tobelar.*

# push_swap

## Description

**push_swap** is a C algorithmic project that sorts a list of integers in ascending order using two stacks (`a` and `b`) and a restricted set of 11 stack operations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`).

The program computes the initial **disorder metric** of stack `a` before performing any moves, supports four sorting strategies (`--simple`, `--medium`, `--complex`, and `--adaptive` as the default), provides an optional `--bench` mode to output performance metrics to `stderr`, and includes a bonus `checker` program to validate instruction sequences.

---

## Instructions

### Compilation

Use the `Makefile` at the root of the repository:

```bash
make        # Compiles push_swap
make bonus  # Compiles the bonus checker program
make clean  # Removes object files
make fclean # Removes object files and binaries
make re     # Rebuilds the project from scratch
```

### Usage

Run `push_swap` with a list of integers (as separate arguments or a quoted string):

```bash
./push_swap 4 67 3 87 23
./push_swap "4 67 3 87 23"
```

#### Strategy & Benchmark Flags

| Flag | Description |
| :--- | :--- |
| `--adaptive` | Default mode; selects a strategy dynamically based on input disorder |
| `--simple` | Forces the $O(n^2)$ selection-based sorting algorithm |
| `--medium` | Forces the $O(n\sqrt{n})$ chunk-based sorting algorithm |
| `--complex` | Forces the $O(n \log n)$ binary radix sorting algorithm |
| `--bench` | Prints disorder percentage, strategy, total operations, and per-operation counts to `stderr` |

Examples:

```bash
./push_swap --complex 4 67 3 87 23
./push_swap --bench --adaptive 4 67 3 87 23 2> bench.txt
```

#### Bonus (`checker`)

Pipe `push_swap` output directly into `checker` to verify that stack `a` is sorted and stack `b` is empty:

```bash
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker $ARG
```

`checker` outputs `OK` if sorted, `KO` if not sorted, or `Error` to `stderr` on invalid arguments or instructions.

---

## Algorithms & Complexity Analysis

### 1. Disorder Metric

Before any stack operation is executed, `disorder()` computes the ratio of inverted pairs ($i < j$ where $a[i] > a[j]$) over all possible pairs $\frac{n(n-1)}{2}$:

$$\text{disorder} = \frac{\text{mistakes}}{\text{total\_pairs}} \in [0.0, 1.0]$$

- `0.0` indicates an already sorted stack.
- `1.0` indicates a reverse-sorted stack.

### 2. Implemented Strategies

- **Simple (`--simple`, $O(n^2)$):**  
  Selection sort adaptation (`sort_simple.c`). Repeatedly locates the minimum element in stack `a`, brings it to the top using the shortest rotation (`ra` or `rra`), pushes it to `b` (`pb`), and finally pushes all elements back to `a` (`pa`).
  - *Time complexity:* $O(n^2)$ operations (up to $n/2$ rotations per element).
  - *Space complexity:* $O(n)$ for the doubly-linked list nodes across stacks `a` and `b`.

- **Medium (`--medium`, $O(n\sqrt{n})$):**  
  Chunk/range-based sorting (`sort_medium.c`). Values are first normalized to rank indices (`[0, n-1]`) via `indexing.c`. Elements are pushed to `b` in sliding index ranges (`range = 20` for $n \le 100$, `range = 40` for $n > 100$), rotating `b` when an element falls below the lower bound to keep `b` partially ordered, then extracting the maximum index back to `a` via shortest rotation (`rb`/`rrb`).
  - *Time complexity:* $O(n\sqrt{n})$ operations in the push_swap model.
  - *Space complexity:* $O(n)$ for the stack nodes.

- **Complex (`--complex`, $O(n \log n)$):**  
  LSD Binary Radix Sort (`sort_complex.c`). Operates on normalized indices bit by bit from least significant bit to most significant bit ($\lceil \log_2 n \rceil$ passes). For each bit, elements with bit `0` are pushed to `b` (`pb`) while elements with bit `1` are rotated (`ra`), then all elements are pushed back to `a` (`pa`).
  - *Time complexity:* $O(n \log n)$ operations ($\le 2n$ operations per bit pass over $\log_2 n$ bits).
  - *Space complexity:* $O(n)$ for the stack nodes.

### 3. Adaptive Strategy & Threshold Rationale

When `--adaptive` (or no strategy flag) is used, `router.c` handles inputs as follows:

1. **Already sorted (`disorder == 0.0`):** Exits immediately with `0` operations.
2. **Small stacks (`size <= 5`):** Uses `sort_small.c` for minimal-move sorting of 2–5 elements.
3. **Low disorder (`disorder < 0.2`):** Routes to `sort_simple` ($O(n^2)$). When fewer than 20% of pairs are inverted, the stack is nearly ordered and simple extraction avoids the overhead of chunking or full radix bit passes.
4. **Medium disorder (`0.2 <= disorder < 0.5`):** Routes to `sort_medium` ($O(n\sqrt{n})$). Intermediate disorder benefits from chunk partitioning, which keeps operation counts low without requiring full logarithmic passes.
5. **High disorder (`disorder >= 0.5`):** Routes to `sort_complex` ($O(n \log n)$). For heavily scrambled inputs, radix sort guarantees predictable logarithmic scaling and stays well within performance benchmarks.

---

## Team Contributions

- **`abeljami`:**
  - Project setup (`Makefile`, `push_swap.h`, `main.c`, `start_to_zero.c`, `error.c`)
  - Custom utility library (`ft_utils/`)
  - Stack structure and the 11 stack operations (`stack_utils.c`, `push.c`, `swap.c`, `rotate.c`, `rev_rotate.c`)
  - Argument and flag parsing (`parser.c`, `parser_flags.c`, `parser_utils.c`)
- **`tobelar`:**
  - Index normalization, disorder metric, strategy router, and benchmark reporting (`indexing.c`, `disorder.c`, `router.c`, `bench.c`)
  - Sorting algorithms (`sort_small.c`, `sort_simple.c`, `sort_medium.c`, `sort_complex.c`)
  - Bonus `checker` program and `get_next_line` integration (`bonus/`)

---

## Resources

- 42 `push_swap` Subject PDF
- Sorting algorithms & complexity references: Selection Sort, Chunk/Range Sort, and Binary Radix Sort
