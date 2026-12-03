# Worksheet 2 Part 1 – Starting a Tiny Operating System

## Introduction

In this worksheet I worked on creating a basic operating system using assembly language and C. I started by creating a bootloader and then added C functions to the operating system. After that, I created a framebuffer driver which allowed me to display text, numbers and different colours on the screen.

I completed the tasks using VS Code and the CSCTCloud Linux terminal. I used NASM, GCC, GRUB and QEMU to build and test my operating system.

---

# Task 1 – Creating a Basic Operating System

## Program 1 – Folder Structure

I started by creating the folders needed for my operating system. I separated the source code, drivers and ISO files to keep everything organised.

**Screenshot 1 – Project folder structure**

![alt text](screenshots/W2T1-structure.png)

## Program 2 – Assembly Bootloader

**File:** `loader.asm`

The first task was to create a basic bootloader using NASM. The program uses Multiboot information so that GRUB can recognise and load the operating system. It also loads a value into the EAX register.

One of the main instructions used was:

```asm
mov eax, 0xCAFEBABE
```

This puts the value `0xCAFEBABE` into the EAX register.

**Screenshot 2 – Assembly loader code**

![alt text](screenshots/W2T1-loader-code.png)

## Program 3 – Linker Script

**File:** `link.ld`

I created a linker script to control where the different parts of the operating system are placed in memory. The kernel starts at the 1 MB memory address.

**Screenshot 3 – Linker code**

![alt text](screenshots/W2T1-linker-code.png)

## Program 4 – GRUB Configuration

**File:** `menu.lst`

I created the GRUB configuration file so that the bootloader knows where to find the kernel when starting the operating system.

**Screenshot 4 – GRUB configuration**

![alt text](screenshots/W2T1-grub-config.png)

## Program 5 – Makefile

**File:** `Makefile`

I created a Makefile to make building the operating system easier. Instead of entering every compilation command separately, I could use `make` to build the files and create the ISO.

**Screenshot 5 – Makefile**

`screenshots/W2T1-makefile.png`

## Successful Testing

I tested the operating system using QEMU. I also checked the CPU log to make sure that the correct value was loaded into the EAX register.

The expected value was `0xCAFEBABE`.

**Screenshot 6 – Successful build**

`screenshots/W2T1-makesuccess.png`

**Screenshot 7 – QEMU execution**

`screenshots/W2T1-qemu-execution.png`

**Screenshot 8 – EAX verification**

`screenshots/W2T1-eax-verification.png`

### Task 1 Summary

I successfully created a basic operating system using assembly language. I also learned how GRUB loads the kernel and how the linker script controls where the kernel is placed in memory.

---

# Task 2 – Calling C Functions from Assembly

## Program 1 – C Functions

**File:** `kernel.c`

For this task I added C functions to the operating system. I created three functions which perform different calculations.

The functions were:

- `sum_of_three` – Adds three numbers together.
- `multiply_two` – Multiplies two numbers.
- `largest_of_three` – Finds the largest number out of three values.

For example, the sum function was used to add three numbers together:

```c
int sum_of_three(int a, int b, int c)
{
    return a + b + c;
}
```

**Screenshot 9 – Kernel C code**

`screenshots/W2T2-kernel-code.png`

## Program 2 – Calling C from Assembly

**File:** `loader.asm`

I updated the assembly loader so that it could call the main C function. This allowed the operating system to move from the assembly loader into the C kernel.

The main instructions used were:

```asm
extern kmain

call kmain
```

**Screenshot 10 – Updated assembly loader**

`screenshots/W2T2-loader-assembly.png`

## Program 3 – Linker Script

I used the linker script to control how the kernel and its object files were linked together.

**Screenshot 11 – Linker script**

`screenshots/W2T2-linker-script.png`

## Program 4 – Updating the Makefile

**File:** `Makefile`

I updated the Makefile so that it could compile the C files and link them together with the assembly loader.

This was needed so that the operating system could use both assembly and C.

**Screenshot 12 – Updated Makefile**

`screenshots/W2T2-makefile.png`

## Successful Testing

I tested the three C functions to check that they produced the correct answers.

| Function | Numbers used | Result |
|---|---|---|
| Sum of three | 10, 20, 30 | 60 |
| Multiply two | 6, 7 | 42 |
| Largest of three | 4, 9, 2 | 9 |

All three functions returned the expected results.

**Screenshot 13 – Successful build**

`screenshots/W2T2-build-success.png`

**Screenshot 14 – Function symbols**

`screenshots/W2T2-function-symbols.png`

**Screenshot 15 – C function test results**

`screenshots/W2T2-c-functions-test.png`

**Screenshot 16 – QEMU execution**

`screenshots/W2T2-qemu-execution2.png`

### Task 2 Summary

In this task I learned how to use C functions inside an operating system that was originally written in assembly. I also learned how to compile and link the different files together. The three functions all produced the correct results when tested.

---

# Task 3 – Developing a Framebuffer Driver

## Program 1 – Framebuffer Functions

**Files:** `framebuffer.c` and `framebuffer.h`

For this task I created a framebuffer driver. This allows the operating system to display information directly on the screen.

The driver contains functions for displaying characters, printing text and numbers, changing colours, moving the cursor and clearing the screen.

**Screenshot 17 – Framebuffer functions**

`screenshots/W2T3-framebuffer-functions.png`

## Program 2 – Testing the Framebuffer

I used the framebuffer functions to display information on the screen.

Some of the functions used were:

```c
fb_clear();

fb_write("Framebuffer working");

fb_write_dec(60);

fb_move(0, 12);
```

I also used `fb_set_color` to change the text colour.

For example:

```c
fb_set_color(0x0C, 0x00);
fb_write("Red text test");
```

This allowed me to display text in red.

## Successful Testing

I ran the operating system in QEMU and checked that the framebuffer was working.

The following results were displayed:

| Test | Expected result | Actual result |
|---|---|---|
| Sum of three | 60 | 60 |
| Multiply two | 42 | 42 |
| Largest of three | 9 | 9 |
| Cyan text | Display correctly | Passed |
| Red text | Display correctly | Passed |
| Cursor movement | Row 12 | Passed |

The calculations displayed the correct answers and the text colours were working. The cursor also successfully moved to row 12.

**Screenshot 18 – QEMU framebuffer output**

`screenshots/W2T3-qemu-execution3.png`

### Task 3 Summary

I successfully created and tested the framebuffer driver. I learned how to display text and numbers on the screen and how to change the text colour. I also tested cursor movement and clearing the screen.

---

# Task 4 – Final Documentation and Review

## Final Code Review

After completing the previous tasks, I checked through the files to make sure that the source code, drivers and Makefile were saved in the correct folders.

I also checked that the operating system could still build and run using the Makefile.

## Testing Review

Throughout the worksheet I tested the operating system using QEMU.

The main things I checked were:

- The bootloader loaded correctly.
- The EAX register contained the expected value in Task 1.
- The three C functions returned the correct answers in Task 2.
- The framebuffer displayed text and numbers correctly in Task 3.
- The different text colours and cursor movement worked.

## Final Reflection

Overall, I found this worksheet useful because it helped me understand how a basic operating system is put together.

At the beginning I mainly worked with assembly, but as I moved through the tasks I started using C as well. One of the harder parts was getting the assembly and C files to link correctly. I also had a few problems when building the framebuffer driver and running QEMU, but I managed to fix these and get the operating system working.

I now have a better understanding of how a bootloader starts an operating system, how C functions can be called from assembly and how a framebuffer can be used to display information.

## Final Submission

All the source files, drivers, Makefile, ISO files and screenshots have been organised inside the Worksheet 2 project.

The README contains details of what I did for each task, the code examples I used and the screenshots showing my testing.

The completed work will be uploaded to the required GitHub repository.