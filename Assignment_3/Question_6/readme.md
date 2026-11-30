# Question 6 - Taxicab Numbers

Topic: command line, `unsigned long long`, open-ended search.

I read `N` from command line and check that it is at least 1. I start from sum 1. For each sum I try cube pairs one by one. If I find two different ways, I print that taxicab number. I stop when I have printed `N` numbers. I do not use any fixed ceiling.

To run:

```bat
gcc Q6_Taxicab_Numbers.c -o Q6_Taxicab_Numbers.exe
Q6_Taxicab_Numbers.exe 3
Q6_Taxicab_Numbers.exe 5
```

### Flowchart

![Flowchart Part 1](Q6_Flowchart_Part1.jpeg)

![Flowchart Part 2](Q6_Flowchart_Part2.jpeg)

### Pseudocode

![Pseudocode Part 1](Q6_Pseudocode_Part-01.jpg)

![Pseudocode Part 2](Q6_Pseudocode_Part-02.jpg)

### Screenshots

- [Test 1](Screenshots/Q6_Test_1.png)
- [Test 2](Screenshots/Q6_Test_2.png)
