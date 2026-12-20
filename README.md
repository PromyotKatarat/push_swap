*This project has been created as part of the 42 curriculum by <login1>, <login2>.*

# push_swap

## Description

`push_swap` sorts a list of unique integers using two stacks (`a` and `b`) and
a restricted set of stack operations, aiming to output the shortest possible
sequence of operations on `stdout`.

Following **Subject v1.2**, this implementation:
- Computes the initial **disorder metric** (fraction of inverted pairs,
  `0.00` to `1.00`) before performing any operations.
- Embeds **four distinct sorting strategies** selectable at runtime:
  `--simple`, `--medium`, `--complex`, and `--adaptive` (default).
- Supports an optional **`--bench`** mode that prints performance metrics
  (disorder %, chosen strategy & complexity class, total operations, and
  per-operation counts) to `stderr`.
- Includes the bonus **`checker`** program that reads operations from `stdin`
  and prints `OK` or `KO`.

Allowed operations:

| Op | Effect |
|----|--------|
| `sa` / `sb` / `ss` | Swap the top two elements of `a` / `b` / both |
| `pa` / `pb` | Push the top element from `b` to `a` / `a` to `b` |
| `ra` / `rb` / `rr` | Rotate `a` / `b` / both up (top goes to bottom) |
| `rra` / `rrb` / `rrr` | Reverse rotate `a` / `b` / both down (bottom goes to top) |

## Instructions

### Compilation

```bash
make            # builds ./push_swap
make bonus      # builds ./checker
make clean      # removes object files
make fclean     # removes object files and binaries
make re         # full rebuild
```

Compiled with `cc -Wall -Wextra -Werror`. No global variables are used.

### Execution

```bash
# Default (--adaptive)
./push_swap 4 67 3 87 23

# Force a specific strategy
./push_swap --simple   4 67 3 87 23
./push_swap --medium   4 67 3 87 23
./push_swap --complex  4 67 3 87 23
./push_swap --adaptive 4 67 3 87 23

# Benchmark mode (metrics printed to stderr; ops stay on stdout)
ARG="4 67 3 87 23"
./push_swap --bench --adaptive $ARG 2> bench.txt | ./checker $ARG
cat bench.txt

# Bonus checker
./push_swap "4 67 3" 87 23 | ./checker 4 67 3 87 23
```

Invalid inputs (non-integers, values outside `int`, duplicates, empty
arguments, conflicting strategy flags) print `Error\n` on `stderr` and exit
with status `1`. No arguments or already-sorted inputs output nothing on
`stdout`.

## Algorithms & Complexity

All input values are normalized to ranks `0 .. n - 1` before sorting (which
also detects duplicates). Inputs of size `<= 5` use a dedicated small sort
(`sort_small.c`, at most 2 ops for `n = 3` and at most 10 ops for `n = 5`).

### Disorder Metric (`flags.c`)

Measured **before any move** over all pairs `(i, j)` with `i < j`:

```text
disorder = mistakes / total_pairs    (where a[i] > a[j] is a mistake)
```

`0.0` means already sorted; `1.0` means strictly descending.

### The Four Strategies

| Flag | Class (op model) | Algorithm | Files |
|------|------------------|-----------|-------|
| `--simple` | $O(n^2)$ | **LIS-preserving insertion sort**: computes the longest increasing subsequence in $O(n^2)$ DP, keeps it in `a`, pushes out-of-order elements to `b`, and inserts each element back at its sorted circular position using the cheapest rotation (`ra`/`rra` + `rb`/`rrb`). | `lis.c`, `sort_simple.c` |
| `--medium` | $O(n\sqrt{n})$ | **Chunk-based butterfly sort**: partitions ranks across a sliding window of width `1.5 * sqrt(n)`, rotating lower-band elements to the bottom of `b`, then pulls maxima back to `a` in order. | `sort_medium.c` |
| `--complex` | $O(n \log n)$ | **4-location recursive 3-way quicksort**: partitions each range by exact rank tertiles (`p1`, `p2`) into `lo`, `mid`, and `hi` across top/bottom of `a` and `b`, with early-stop restoration and optimal `n <= 3` base cases. | `sort_complex.c`, `sort_complex_part.c`, `sort_complex_small.c` |
| `--adaptive` | Regime-based | Selects the strategy from the initial disorder: `< 0.2` → `sort_simple` ($O(n^2)$), `0.2 <= d < 0.5` → `sort_medium` ($O(n\sqrt{n})$), `>= 0.5` → `sort_large` (cost-based Turk insertion with shared `rr`/`rrr`). | `main.c`, `sort_large.c`, `cost.c` |

### Threshold Rationale & Complexity Arguments

- **Low disorder (`disorder < 0.2`):** Most elements are already ordered, so
  the LIS spans the majority of the stack. Only the few out-of-order elements
  are pushed and re-inserted. Upper bound in the Push_swap op model:
  $O(n^2)$ worst-case operations (when the LIS is small and every insertion
  rotates up to `n / 2`), $O(n)$ space.
- **Medium disorder (`0.2 <= disorder < 0.5`):** With roughly $\sqrt{n}$
  elements per chunk, each element is pushed once ($O(n\sqrt{n})$ rotations in
  the worst case while scanning `a`) and pulled back once from `b` (average
  distance bounded by window ordering). Space: $O(n)$.
- **High disorder (`disorder >= 0.5`):** `sort_large` (cost-based Turk
  insertion) pushes elements except the top 3 to `b`, splitting by the median,
  then greedily picks the element in `b` requiring the fewest combined
  rotations (`rr`/`rrr` shared when both stacks rotate the same way). For
  `--complex`, 4-location 3-way quicksort splits each range by exact rank
  tertiles (`p1 = lo + n/3`, `p2 = lo + 2n/3`), guaranteeing $\log_3 n$
  recursion depth with $O(n)$ operations per level — strict $O(n \log n)$
  operations and $O(\log n)$ call-stack space.

## Performance Benchmark

Measured with `ft_ps_tester --bonus ./push_swap` on WSL (Linux) across
**100 random inputs per size/mode** (800 runs total) over the full
`INT_MIN..INT_MAX` range — **0 fails, 0 warnings** across the performance
table, **0 B leaked / 0 errors** under `valgrind`, and all bonus `checker`
tests passed:

| Size | Mode | Min | Avg | Max | 42 Grade | Fails / Warn |
|------|------|----:|----:|----:|----------|--------------|
| 100 | `--simple` | 297 | 380 | 455 | Excellent (`< 700`) | 0 / 0 |
| 100 | `--medium` | 404 | 520 | 608 | Excellent (`< 700`) | 0 / 0 |
| 100 | `--complex` | 646 | 663 | 677 | Excellent (`< 700`) | 0 / 0 |
| 100 | `--adaptive` | 319 | 512 | 636 | Excellent (`< 700`) | 0 / 0 |
| 500 | `--simple` | 2641 | 3079 | 3595 | Excellent (`< 5500`) | 0 / 0 |
| 500 | `--medium` | 3408 | 4445 | 5192 | Excellent (`< 5500`) | 0 / 0 |
| 500 | `--complex` | 4435 | 4481 | 4528 | Excellent (`< 5500`) | 0 / 0 |
| 500 | `--adaptive` | 2602 | 4257 | 5166 | Excellent (`< 5500`) | 0 / 0 |

*(Thresholds from Subject V1.2: 100 → `< 2000` pass, `< 1500` good, `< 700`
excellent; 500 → `< 12000` pass, `< 8000` good, `< 5500` excellent. Basic
edge cases also passed: `N = 3` max 2 ops, `N = 5` max 10 ops, reversed
`100`/`500` Excellent in all modes, already-sorted 0 ops, error handling
21/21, `--bench` disorder accuracy 12/12, `valgrind` 0 B leaked.)*

## Files

| File | Purpose |
|------|---------|
| `main.c` | Entry point, strategy dispatch, adaptive regime selection |
| `flags.c` | Strategy/`--bench` flag parsing, bench init, disorder metric |
| `bench.c` | `--bench` report printer to `stderr` |
| `parse.c` | Integer argument splitting and range validation (`long long`) |
| `stack.c` | Stack construction, rank normalization, duplicate check |
| `ops.c`, `ops_names.c` | The 11 stack operations, printing, counting, and parsing |
| `sort_small.c` | Optimal sort for `<= 5` numbers and shared rotation helpers |
| `lis.c`, `sort_simple.c` | $O(n^2)$ LIS-preserving insertion sort |
| `sort_medium.c` | $O(n\sqrt{n})$ chunk-based butterfly sort |
| `sort_complex.c`, `sort_complex_part.c`, `sort_complex_small.c` | $O(n \log n)$ 4-location 3-way quicksort |
| `sort_large.c`, `cost.c` | Cost-based Turk algorithm for high-disorder adaptive mode |
| `bonus/checker.c` | Bonus checker reading operations from `stdin` |

## Contributions

> Update with both learners' 42 logins and actual division of work before
> final submission.

- **`<login1>`:** Core parsing, stack/rank representation, operations, bonus
  `checker`, and cost-based sorting (`parse.c`, `stack.c`, `ops.c`,
  `ops_names.c`, `sort_small.c`, `sort_large.c`, `cost.c`, `bonus/checker.c`).
- **`<login2>`:** Subject v1.2 strategy flags, disorder metric, benchmark mode,
  `--simple` (LIS insertion), `--medium` (chunk butterfly), `--complex`
  (4-location 3-way quicksort), and adaptive dispatch (`flags.c`, `bench.c`,
  `lis.c`, `sort_simple.c`, `sort_medium.c`, `sort_complex.c`,
  `sort_complex_part.c`, `sort_complex_small.c`, `main.c`).

## Resources

- 42 `push_swap` Subject v1.2
- [ft_ps_tester](https://github.com/italoalmeida0/ft_ps_tester) — automated
  tester for disorder levels, `--basic`, `--bench`, `--bonus`, and Big-O
- Classic references:
  - Longest Increasing Subsequence (dynamic programming)
  - Chunk/range-based stack sorting (butterfly partition)
  - Multi-way quicksort (3-way partitioning on two stacks)
  - Turk / greedy minimum-cost rotation algorithm for two stacks

### AI Usage

AI assistance (Antigravity / Gemini) was used to:
- Install and run `ft_ps_tester` on Windows and diagnose the 32-bit `long`
  LLP64 overflow in `parse.c`.
- Audit the original classic codebase against Subject v1.2 requirements.
- Help structure and implement the strategy flags (`flags.c`), `--bench`
  reporting (`bench.c`), the three additional sorting strategies (`lis.c`,
  `sort_simple.c`, `sort_medium.c`, `sort_complex.c`, `sort_complex_part.c`,
  `sort_complex_small.c`), adaptive dispatch in `main.c`, and this `README.md`.
- Review Norminette function lengths/counts and analyze benchmark results.
