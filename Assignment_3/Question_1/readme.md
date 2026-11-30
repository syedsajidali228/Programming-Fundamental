# Question 1 - Game of Life

This question is about Conway's Game of Life. I read the grid from a file and run it for some generations. In every generation, I check the 8 neighbours of each cell and apply the rules. A live cell survives if it has 2 or 3 live neighbours, otherwise it dies. A dead cell becomes alive if it has exactly 3 live neighbours.

I used dynamic 2D arrays with int ** and malloc. I also used file handling and loops. The important part is that I calculate the full next grid before swapping, so the current grid does not change during the same generation.

### Files

- Q1_Game_of_Life.c
- life.txt

### Flowchart

![Flowchart Part 1](Q1_Flowchart_Part1.jpeg)
![Flowchart Part 2](Q1_Flowchart_Part2.jpeg)

### Pseudocode

![Pseudocode Part 1](Q1_Pseudocode_Part-01.jpg)
