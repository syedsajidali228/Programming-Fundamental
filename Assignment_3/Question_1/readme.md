# Question 1 - Game of Life

Topic: command line, file read, `int **`, dynamic memory.

I take file name from command line. I open the file and read grid size, generations, and cells. I make two grids using `malloc`. For every cell I count the 8 neighbours. Then I use the Life rules to fill the next grid and swap both grids. At the end I free both grids.

To run:

```bat
gcc Q1_Game_of_Life.c -o Q1_Game_of_Life.exe
Q1_Game_of_Life.exe life.txt
Q1_Game_of_Life.exe life_test2.txt
```

### Flowchart

![Flowchart Part 1](Q1_Flowchart_Part1.jpeg)

![Flowchart Part 2](Q1_Flowchart_Part2.jpeg)

### Pseudocode

![Pseudocode](Q1_Pseudocode_Part-01.jpg)

### Screenshots

- [Test 1](Screenshots/Q1_Test_1.png)
- [Test 2](Screenshots/Q1_Test_2.png)
