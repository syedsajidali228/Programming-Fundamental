# Question 2 - 3D FFT

This question is about a 3D Fast Fourier Transform. I read N and N cubed values from grid3d.txt. Then I allocate one continuous block for real values and one for imaginary values. I apply 2D FFT to each sheet, transpose the whole volume, and apply 2D FFT again. At the end I print the magnitude at z = 0.

I used float, malloc, pointer mapping and the FFT functions. The transpose part was important because the formula must be Transposed[z][y][x] = Original[x][y][z].

### Files

- Q2_3D_FFT.c
- grid3d.txt

### Flowchart

![Flowchart Part 1](Q2_Flowchart_Part1.jpeg)
![Flowchart Part 2](Q2_Flowchart_Part2.jpeg)

### Pseudocode

![Pseudocode Part 1](Q2_Pseudocode_Part-01.jpg)
![Pseudocode Part 2](Q2_Pseudocode_Part-02.jpg)
