*This project has been created as part of the 42 curriculum by `<nukanjan>`, `<jthinsri>`.*

## Description

`push_swap` takes a list of unique integers and prints instructions that sort stack A in ascending order. It uses stack B as temporary storage and only uses the operations defined by the Push_swap subject.

This project implements the mandatory Simple, Medium, Complex, and Adaptive strategies, along with the `--bench` option. The checker belongs to the Bonus part and is not included.

## Instructions

Compile the program with the Makefile:

```sh
make
```

Examples:

```sh
./push_swap 3 1 2
./push_swap --simple 5 2 4 1 3
./push_swap --medium "9 1 8 2 7 3"
./push_swap --complex 4 67 3 87 23
./push_swap --adaptive --bench 5 1 4 2 3
```

Adaptive is the default strategy. The program accepts `--simple`, `--medium`, `--complex`, `--adaptive`, and `--bench`. Numbers can be passed as separate arguments or as a space-separated string.

Sorting instructions are written to stdout. Benchmark information is written to stderr, so it does not get mixed with the operation stream when piping it to a checker.

Makefile commands:

```sh
make clean
make fclean
make re
```

## Project structure

- `main.c` selects a strategy and starts sorting.
- `parse.c` validates numeric values and rejects duplicates; `parse_options.c` handles command-line options and `memory.c` frees stack memory.
- `operations.c` implements swap and push operations; `operations_rotate.c` implements rotations; `operation_utils.c` contains their shared stack helpers.
- `sort_small.c` contains the Simple strategy; `rank.c` maps values to ranks; `stack_metrics.c` checks sorted order and calculates disorder.
- `medium_chunks.c` moves ranges of ranks to B; `sort_medium.c` brings values back to A in descending order from B.
- `sort_complex.c` implements binary radix sort using ranks.
- `bench.c` coordinates benchmark output; `bench_format.c` formats disorder, strategy, complexity, and operation counts.

## Algorithms

Before sorting, the program calculates disorder by counting out-of-order pairs and dividing by the total number of pairs. It then converts the input values into ranks from `0` to `n - 1`. Ranks allow radix sort to handle negative numbers and values with large gaps.

- **Simple — O(n²):** Find the smallest rank in A, rotate it to the top, and push it to B. Repeat until at most three values remain. Sort those values, then push the values from B back to A. This method is straightforward and works well for small inputs.
- **Medium — O(n√n):** Divide the ranks into about √n ranges. Push each range from A to B, then find the largest value in B and push it back to A. Smaller values in each range are rotated down in B to help organize the return order.
- **Complex — O(n log n):** Use least-significant-bit binary radix sort on the ranks. For each bit, push values with a zero bit to B, rotate values with a one bit in A, and then push B back to A. The number of passes depends on the number of bits needed to represent n.
- **Adaptive:** Select Simple when disorder is below 0.2, Medium when disorder is at least 0.2 and below 0.5, and Complex when disorder is at least 0.5. These thresholds separate nearly sorted, moderately disordered, and highly disordered inputs as specified by the subject.

The complexity classes above describe the number of Push_swap operations generated: repeated minimum selection is O(n²), chunk-based sorting targets O(n√n), and radix sort uses O(n log n) operations. The stacks and rank array use O(n) extra space. Disorder calculation takes O(n²) time and O(1) extra space; it runs before strategy selection as required by the subject.

## Resources

- 42 Push_swap subject, version 1.3 (the PDF supplied with this project).
- Stack and binary radix sort concepts for understanding the operations and bit-based sorting.
- AI was used to help organize the source files, review parser and algorithm structure, and draft documentation. The project authors should review the code and test it with the school's checker before submission.

## Contributions

Replace the login placeholders in the first line and describe each partner's actual work below:

- `<nukanjan>`: Describe the contribution made.
- `<jthinsri>`: Describe the contribution made.
