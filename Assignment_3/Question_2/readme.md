# Question 2 - 3D FFT

This question is about a 3D Fast Fourier Transform. I read `N` and `N^3` values from `grid3d.txt`. Then I allocate one continuous block for real values and one for imaginary values, with pointer mapping arrays. I apply 2D FFT to each XY sheet, transpose the volume so `Transposed[z][y][x] = Original[x][y][z]`, and apply 1D FFT along each row (the Z-axis). At the end I print the magnitude at `z = 0`.

I used `float`, `malloc`, 3D pointer mapping, and the FFT functions.

### Files

- `Q2_3D_FFT.c`
- `grid3d.txt`

### Flowchart

![Flowchart Part 1](Q2_Flowchart_Part1.jpeg)
![Flowchart Part 2](Q2_Flowchart_Part2.jpeg)

### Pseudocode

![Pseudocode Part 1](Q2_Pseudocode_Part-01.jpg)

### Screenshots

- [Test 1 (N = 4, grid3d.txt)](Screenshots/Q2_Test_1.png)
- [Test 2 (N = 2)](Screenshots/Q2_Test_2.png)
