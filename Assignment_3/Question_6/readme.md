# Question 6 - Taxicab Numbers

This question is about finding the first N Ramanujan-Hardy taxicab numbers. A taxicab number can be written as a sum of two cubes in two different ways. I use a min-heap to generate pairs in order and check when two different pairs have the same cube sum.

I used unsigned long long for cube calculations. I also used dynamic memory for the heap with realloc.

### Files

- Q6_Taxicab_Numbers.c

### Flowchart

![Flowchart Part 1](Q6_Flowchart_Part1.jpeg)
![Flowchart Part 2](Q6_Flowchart_Part2.jpeg)

### Pseudocode

![Pseudocode Part 1](Q6_Pseudocode_Part-01.jpg)
![Pseudocode Part 2](Q6_Pseudocode_Part-02.jpg)
