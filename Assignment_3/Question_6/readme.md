# Question 6 - Taxicab Numbers

This question is about finding the first `N` Ramanujan-Hardy taxicab numbers, passed as a command-line argument. A taxicab number can be expressed as a sum of two positive cubes in at least two distinct ways. I use a min-heap to generate pairs `(a, b)` in non-decreasing order of `a^3 + b^3` and print each number that appears with at least two distinct pairs.

I used `unsigned long long` for cube calculations and a dynamic min-heap with `realloc`.

### Files

- `Q6_Taxicab_Numbers.c`

### Flowchart

![Flowchart Part 1](Q6_Flowchart_Part1.jpeg)
![Flowchart Part 2](Q6_Flowchart_Part2.jpeg)

### Pseudocode

![Pseudocode Part 1](Q6_Pseudocode_Part-01.jpg)
![Pseudocode Part 2](Q6_Pseudocode_Part-02.jpg)

### Screenshots

- [Test 1 (N = 5)](Screenshots/Q6_Test_1.png)
- [Test 2 (N = 15)](Screenshots/Q6_Test_2.png)
