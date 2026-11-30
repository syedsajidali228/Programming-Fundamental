# Question 3 - Polymorphic Geometry

Topic: structs, type tag, `void *`, switch.

I make Dot, Line, Triangle, Square, and Rectangle structs. Every struct starts with `int type`. I store them in a `void *` array. In `calculateProperty()` I read the type first, then use `switch` to choose the shape. I return area, perimeter/length, or distance from origin. At the end I free all shapes.

To run:

```bat
gcc Q3_Polymorphic_Geometry.c -o Q3_Polymorphic_Geometry.exe
Q3_Polymorphic_Geometry.exe 1
Q3_Polymorphic_Geometry.exe 2
```

### Flowchart

![Flowchart Part 1](Q3_Flowchart_Part1.jpeg)

![Flowchart Part 2](Q3_Flowchart_Part2.jpeg)

![Flowchart Part 3](Q3_Flowchart_Part3.jpeg)

### Pseudocode

![Pseudocode Part 1](Q3_Pseudocode_Part-01.jpg)

![Pseudocode Part 2](Q3_Pseudocode_Part-02.jpg)

### Screenshots

- [Test 1](Screenshots/Q3_Test_1.png)
- [Test 2](Screenshots/Q3_Test_2.png)
