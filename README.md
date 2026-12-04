# x86 to C interface programming project
<sup>by Nathan Gabriel D. Dolot & Jan Leoric B. Aquino, LBYARCH S30D</sup>

## Problem
Write the kernel in (1) a C program and (2) x86-64 assembly language.  The kernel must calculate the distances between the coordinate points across two vectors.
- **Input:** Scalar variable n (integer) contains the length of the vector; Vectors X<sub>1</sub>, X<sub>2</sub>, Y<sub>1</sub>, Y<sub>2</sub>, and Z are double-precision floats.
- **Process:** $Z[i]=\sqrt{(X_2[i]-X_1[i])^2+(Y_2[i]-Y_1[i])^2}$
- **Output:** Store the result in vector Z.  Display the result of 1st ten elements of vector Z for all versions of the kernel (i.e., C and x86-64).

## Comparative Analysis
Each kernel was run **30 times** per vector size, with the vectors refilled with random doubles from range [-100, 100] before every run. Only the kernel computation was timed (`clock()`). Since $2^{30}$ elements would need 48 GiB for the six vectors, the largest size was reduced to $2^{28}$.

### Average execution time (seconds, 30 runs)
| Vector size (n) | x86-64 kernel | C kernel | x86-64 speedup |
|:---|---:|---:|---:|
| $2^{20}$ (1,048,576) | 0.00257 | 0.04607 | **17.95×** |
| $2^{24}$ (16,777,216) | 0.05513 | 0.96783 | **17.55×** |
| $2^{28}$ (268,435,456) | 101.61667 | 164.33190 | **1.62×** |

| Vector size (n) | x86-64 kernel | C kernel | x86-64 speedup | Time per element, x86-64 / C (ns) |
|:---|---:|---:|---:|---:|
| $2^{20}$ (1,048,576) | 0.00257 | 0.04607 | **17.95×** | 2.45 / 43.93 |
| $2^{24}$ (16,777,216) | 0.05513 | 0.96783 | **17.55×** | 3.29 / 57.69 |
| $2^{28}$ (268,435,456) | 101.61667 | 164.33190 | **1.62×** | 378.55 / 612.18 |

The x86-64 kernel was faster than the C kernel in **all 90 runs** (30 per vector size).

### Analysis
- **The x86-64 kernel is about ~18× faster for $2^{20}$ and $2^{24}$ vector sizes.** It loops with one counter register and does each step with a single scalar SIMD instruction (`movsd`, `subsd`, `mulsd`, `addsd`, `sqrtsd`), keeping every value in the XMM registers. The C kernel squares each difference by calling `pow(..., 2)`, which is a full library call instead of one `mulsd`. The improved architecture of x86-64 (i.e., instruction sets, calling conventions) allows it to outshine the C architecture in terms of memory access, data processing, and overhead minimization, ultimately leading to faster performance. 
- **At $2^{28}$ the speed advantage shrinks to 1.62×.** The six vectors take 12 GiB, more than the test machine could keep in RAM, so the OS pages memory to disk. The computational cost per element jumps to about 379 ns (x86-64) and 612 ns (C), and individual runs vary widely (35–188 s for x86-64). The x86-64 kernel is still faster than the C kernel in every run, but its instruction-level advantage is overshadowed by memory access time.
- **`pow(..., 2)` in C is much more expensive than a multiplication operation in assembly**, `pow` is a general-purpose library function that has to handle any real exponent and special cases such as negative bases, infinities, and NaN. Since the C kernel made two of these calls per element, the x86-64 kernel is much faster to process with only the `mulsd` command.

- **x86-64 kernel:** Each loop iteration runs 15 instructions:
  - 4 `movsd` loads for $X_1[i]$, $X_2[i]$, $Y_1[i]$, $Y_2[i]$
  - 2 `subsd`, 2 `mulsd`, 1 `movsd` register copy, and 1 `addsd`
  - 1 `sqrtsd` and 1 `movsd` store to $Z[i]$
  - 3 instructions for loop control: `inc`, `cmp`, `jne`
    Once the inputs are loaded, every intermediate value (the differences, the squares, the sum) stays in `xmm0`–`xmm3`. The loop counter and all five array pointers stay in `rax`, `rcx`, `rdx`, and `r8`–`r11` for the whole loop.
- **C kernel:** The compiler gives every variable (`i`, the pointer parameters, and the intermediate results) a slot on the stack, which is in memory. It loads the variables it needs from the stack, does the operation, and writes the result back to the stack. A line like `x1[i] - x2[i]` typically becomes:
    1. Load `i` and the `x1` pointer from the stack, then load `x1[i]`
    2. Load `i` and the `x2` pointer from the stack again, then load `x2[i]`
    3. Subtract
    4. Store the result back to the stack

    The next statement then reads that result back out of memory to square it. This repeats for every operation and every loop update (`i++`, `i < n`).
  - **Why does this makes the C kernel slower?** Subtraction for example, cannot start until its operands are loaded, and the multiplication can't start until the stored difference is read back. Because of this, each round trip through memory adds a few cycles of waiting before the next step can begin. In the assembly kernel, the output of `subsd` goes straight into `mulsd` through a register with no extra delay. Over millions of operations, these few extra cycles per operation add up and prolong the processing time compared to the x86-64 kernel.
- **Measurement note:** `clock()` function has a resolution of 1 ms, and the $2^{20}$ x86-64 runs last only 1–4 ms. Their individual timings are therefore approximate.

## Correctness Check
After every run, the program compares the first ten elements of the x86-64 output against the C output with an exact `==` comparison and prints `[MATCH: Y]` or `[MATCH: N]`. All 900 checked values (10 elements × 30 runs × 3 sizes) printed **`MATCH: Y`**, so the two kernels gave bit-for-bit identical results.

Sample image from terminal

<img width="353" height="232" alt="output" src="https://github.com/user-attachments/assets/318e522e-0572-4ce6-9f02-94a69bdb16f5" />

Sample output (run 1, $n = 2^{20}$):
```
1. ASM: 225.56662283 / C: 225.56662283 [MATCH: Y]
2. ASM: 133.85832469 / C: 133.85832469 [MATCH: Y]
3. ASM: 34.30347421 / C: 34.30347421 [MATCH: Y]
4. ASM: 116.33246751 / C: 116.33246751 [MATCH: Y]
5. ASM: 118.23901286 / C: 118.23901286 [MATCH: Y]
6. ASM: 66.25211903 / C: 66.25211903 [MATCH: Y]
7. ASM: 151.53748807 / C: 151.53748807 [MATCH: Y]
8. ASM: 30.46464438 / C: 30.46464438 [MATCH: Y]
9. ASM: 97.65498549 / C: 97.65498549 [MATCH: Y]
10. ASM: 94.21477878 / C: 94.21477878 [MATCH: Y]

Run 1 STATS
ASM kernel run time: 0.00300
C kernel run time: 0.05100
```

## Short Video
Access the demo video [here](https://drive.google.com/file/d/19nW2Hi83U89S2G55gh6tZNO6WOtdFF9a/view?usp=sharing).

