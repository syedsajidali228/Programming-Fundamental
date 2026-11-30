# Question 7 - Convex Hull

This question is about finding the convex hull of a set of 2D points. I read comma-separated points from `points.txt`, sort them, build the lower and upper hull using cross product, and create `Line` structures for every edge. I then use `calculateProperty` to compute each edge length and the total perimeter.

I used dynamic arrays, `qsort`, type-tagged `Dot`/`Line` structs, and Andrew's monotone chain algorithm.

### Files

- `Q7_Convex_Hull.c`
- `points.txt`

### Flowchart

![Flowchart](Q7_Flowchart.jpeg)

### Pseudocode

![Pseudocode Part 1](Q7_Pseudocode_Part-01.jpg)
![Pseudocode Part 2](Q7_Pseudocode_Part-02.jpg)
![Pseudocode Part 3](Q7_Pseudocode_Part-03.jpg)

### Screenshots

- [Test 1 (points.txt)](Screenshots/Q7_Test_1.png)
- [Test 2 (Triangle + interior point)](Screenshots/Q7_Test_2.png)
