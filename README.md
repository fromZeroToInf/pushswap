*This project has been created as part of the 42 curriculum by stikhomi, shur.*

# push_swap

## Description

`push_swap` sorts a list of unique integers using two stacks, `a` and `b`, and a small set of allowed operations. The program prints the operations that sort stack `a` in ascending order, with the smallest number on top. The goal is to use as few operations as possible.

| Operation | Effect |
|---|---|
| `sa`, `sb`, `ss` | swap the first two elements of `a`, `b` or both |
| `pa`, `pb` | push the top element to `a` or to `b` |
| `ra`, `rb`, `rr` | rotate up: the first element becomes the last |
| `rra`, `rrb`, `rrr` | rotate down: the last element becomes the first |

## Instructions

Compile:

```bash
make
```

Run:

```bash
./push_swap [strategy] <numbers>
```

| Strategy flag | Algorithm | Operations |
|---|---|---|
| `--simple` | Insertion sort | O(n²) |
| `--medium` | Chunk sort | O(n√n) |
| `--complex` | Radix sort | O(n log n) |
| `--adaptive` (default) | chosen by disorder | depends on the input |

For 5 numbers or fewer, every strategy uses the small sort described below.

Example:

```bash
ARG=$(seq -5000 5000 | shuf -n 100 | tr '\n' ' ')
./push_swap --medium $ARG | ./checker_linux $ARG
./push_swap --medium $ARG | wc -l
```

Invalid numbers, values outside the `int` range, duplicates and unknown flags print `Error` on stderr.

## Data structure

Each stack is a **ring buffer**: an array whose end is connected to its beginning. `head` is the index of the top element.

```ps
stack:   arr, capacity, size, head
pos(i) = (head + i) mod capacity                       # i-th element from the top

swap:            exchange arr[pos(0)] and arr[pos(1)]  # O(1)
push x:          head = pos(-1), arr[head] = x         # O(1), size + 1
pop:             x = arr[head], head = pos(1)          # O(1), size - 1
rotate:          arr[pos(size)] = arr[head]            # O(1)
                 head = pos(1)
reverse rotate:  arr[pos(-1)] = arr[pos(size - 1)]     # O(1)
                 head = pos(-1)
```

**Why:** in a plain array, `push` and `rotate` would have to shift all elements, which takes O(n) time. In a ring buffer, every operation takes O(1) time.

## Algorithms

**Cost model:** as the subject requires, only the generated push_swap operations are counted. Reading a stack, for example to find its maximum, costs no operation. `n` is the number of integers.

Before sorting, each number is replaced by its rank from `0` to `n - 1`. The order stays the same, and the value ranges of the chunks become easy to compute.

**Memory:** all strategies work directly on the two stacks, so the memory usage is **O(n)**.

### Small sort (n ≤ 5)

```python
while a has more than 3 numbers:                      # at most 2 times
    rotate the minimum of a to the top (shorter way)  # O(1), because n ≤ 5
    pb                                                # O(1)
sort the remaining 3 numbers                          # at most 2 operations
while b is not empty:                                 # at most 2 times
    pa                                                # O(1)
```

**Why:** the general algorithms waste operations on tiny inputs.

**Complexity:** `n` is never larger than 5, so the number of operations is bounded by a constant: **O(1)**. Over all permutations of up to 5 numbers, the maximum is 10 operations.

### Simple: insertion sort

`b` is kept sorted, with the largest number on top.

```python
while a is not empty:                                      # n times
    rb until top of a >= top of b (at most one full turn)  # O(n)
    pb                                                     # O(1)
    undo the rotations with rrb                            # O(n)
while b is not empty:                                      # n times
    pa                                                     # O(1)
```

**Why rotate back:** `b` must be in descending order with the largest number on top, so that the next number is inserted at the right place and the final `pa` operations leave `a` in ascending order.

**Why:** it is easy to verify and cheap for nearly sorted input, because few rotations are needed.

**Complexity:**

$$
n \cdot O(n) + n \cdot O(1) = O(n^2)
$$

### Medium: chunk sort

The ranks are divided into chunks of size √n (rounded down).

```python
limit = √n
while a is not empty:                                 # O(√n) times, once per chunk
    for each number currently in a:                   # O(n) times
        if number < limit: pb                         # O(1)
        else:              ra                         # O(1)
    limit = limit + √n
while b is not empty:                                 # n times
    rotate the maximum of b to the top (shorter way)  # O(√n), see below
    pa                                                # O(1)
```

**Why:** the next maximum is always in the top chunk, which has at most √n numbers. These numbers are at the top of `b` or, after rotations, at the bottom, so at most √n rotations are needed. Without chunks, the maximum could be anywhere in `b`, bringing it to the top could take up to `n / 2` rotations, and the algorithm would be O(n²).

**Complexity:**

$$
O(\sqrt{n}) \cdot O(n) + n \cdot O(\sqrt{n}) = O(n\sqrt{n})
$$

### Complex: binary LSD radix sort

A binary least-significant-digit radix sort processes the numbers (converted to ranks) one bit at a time, from the least significant bit to the most significant bit.

```python
for bit in every binary position:                       # O(log n) times
    for i in range(n):                                  # O(n) times
        if (top(a) & (1 << bit)) != 0:
            ra                                              # keep the 1 in a
        else:
            pb                                              # move the 0 to b
    while b is not empty:
        pa                                              # restore the elements to a
```

**Why:** each pass moves elements with a `0` bit to `b`, while those with a `1` bit rotate to the end of `a`. Elements are then returned from `b` with `pa`. Because the scan starts with the least significant bit and preserves the relative order of equal-bit elements, each pass adds the next level of sorting. After the most significant bit is processed, `a` is sorted.

**Why binary LSD:** each rank needs at most $\lceil\log_2 n\rceil$ bits. Compared to other sorting algorithms of the same complexity class, radix sort maps well onto the double-stack architecture.

**Complexity:**

$$
\lceil\log_2 n\rceil \cdot O(n) = O(n\log n)
$$

## Contributions

**Foreword: Tasks are not distributed based on quantity but on difficulty, so they are still fairly and evenly distributed.**
- **shur:** stack data structure and operations, input parsing, disorder metric, ranks, small sort, insertion sort, chunk sort
- **stikhomi:** radix sort, adaptive sort, benchmark mode

## Resources

- [Insertion sort (Wikipedia)](https://en.wikipedia.org/wiki/Insertion_sort)
- [Bucket sort (Wikipedia)](https://en.wikipedia.org/wiki/Bucket_sort): the general idea behind chunk sort, grouping values by range
- [Radix sort (Wikipedia)](https://en.wikipedia.org/wiki/Radix_sort)
- [Jamie Dawson, "Push_Swap: The least amount of moves with two stacks" (2019)](https://medium.com/@jamierobertdawson/push-swap-the-least-amount-of-moves-with-two-stacks-d1e76a71789a): chunk approach for push_swap. Our version differs: it uses chunks of size √n instead of a fixed number of chunks, and it only rotates `a` in one direction while pushing.

### Use of AI

- Initial project overview for planning and structuring the project after following planning instructions.
- The readme is partially created with AI assistance.
- AI was used to double-check compliance with requirements and suggest code style improvements (no code was AI-generated).
