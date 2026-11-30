# Question 2 - 3D FFT

Topic: 3D FFT, pointer mapping, malloc/free, transpose.

I read `N` and `N*N*N` values from `grid3d.txt`. I make flat real and imag arrays, then make row pointers so I can work like a 2D sheet. I run `fft1D` on rows and columns of every sheet with `fft2D`. Then I transpose x and z and run the last 1D FFT. At the end I print magnitude of the `z = 0` sheet.

To run:

```bat
gcc Q2_3D_FFT.c -o Q2_3D_FFT.exe
Q2_3D_FFT.exe grid3d.txt
Q2_3D_FFT.exe grid3d_test2.txt
```

### Flowchart

![Flowchart Part 1](Q2_Flowchart_Part1.jpeg)

![Flowchart Part 2](Q2_Flowchart_Part2.jpeg)

### Pseudocode

![Pseudocode](Q2_Pseudocode_Part-01.jpg)

### Screenshots

- [Test 1](Screenshots/Q2_Test_1.png)
- [Test 2](Screenshots/Q2_Test_2.png)
