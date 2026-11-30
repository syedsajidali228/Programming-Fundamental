# Question 3 - Polymorphic Geometry Engine

This question is about different shapes and their properties. I made structures for `Dot`, `Line`, `Triangle`, `Square`, and `Rectangle`. Every structure starts with `int type`. I use a `void *` pointer and `calculateProperty` to find the required property based on the type.

I used `malloc` for each shape, stored them in a `void *` array, and freed all shapes at the end.

### Files

- `Q3_Polymorphic_Geometry.c`

### Flowchart

![Flowchart Part 1](Q3_Flowchart_Part1.jpeg)
![Flowchart Part 2](Q3_Flowchart_Part2.jpeg)
![Flowchart Part 3](Q3_Flowchart_Part3.jpeg)

### Pseudocode

![Pseudocode Part 1](Q3_Pseudocode_Part-01.jpg)
![Pseudocode Part 2](Q3_Pseudocode_Part-02.jpg)

### Screenshots

- [Test 1 (Default shapes)](Screenshots/Q3_Test_1.png)
- [Test 2 (Alternate shape values)](Screenshots/Q3_Test_2.png)
