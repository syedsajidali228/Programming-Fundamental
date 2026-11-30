# Question 7 - Convex Hull

Topic: structs, file parsing, convex hull, `calculateProperty()`.

I read points from `points.txt` and make a dynamic array of Dot structs. I set type of every point to 0. I start from the left most point and pick the next outer point again and again. Each edge is saved as a Line with type 1. I call `calculateProperty()` for every edge length and add them to get total perimeter. At the end I free points and edges.

To run:

```bat
gcc Q7_Convex_Hull.c -o Q7_Convex_Hull.exe
Q7_Convex_Hull.exe points.txt
Q7_Convex_Hull.exe points_test2.txt
```

### Flowchart

![Flowchart](Q7_Flowchart.jpeg)

### Pseudocode

![Pseudocode Part 1](Q7_Pseudocode_Part-01.jpg)

![Pseudocode Part 2](Q7_Pseudocode_Part-02.jpg)

![Pseudocode Part 3](Q7_Pseudocode_Part-03.jpg)

### Screenshots

- [Test 1](Screenshots/Q7_Test_1.png)
- [Test 2](Screenshots/Q7_Test_2.png)
