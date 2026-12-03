## Task 1 – Basic Assembly Programming

### Program 1 – Adding two integers

The first program uses NASM assembly language to add two integers stored in global memory. The program loads the first integer into the EAX register, adds the second integer and stores the result in memory. It then uses the `print_int` function to display the answer.

**Screenshot 1 – Program 1 source code**

[Insert screenshot of task1.asm here]

**Screenshot 2 – Program 1 execution**

[Insert screenshot showing the output 21 here]

The program was tested using the values 15 and 6. It successfully calculated and displayed 21.

### Program 2 – Adding two user inputs

The second program was developed to allow the user to enter two integers. It uses `read_int` to collect the numbers and stores them in separate memory locations. The program then adds the values together and uses `print_string` and `print_int` to display the full calculation.

**Screenshot 3 – Program 2 source code**

[Insert screenshot of task1_2.asm here]

**Screenshot 4 – Program 2 execution**

[Insert screenshot showing the inputs 10 and 20 and output 30 here]

The program was tested using 10 and 20. The result was 30, showing that the program can accept user input and correctly calculate the sum.



# Task 2 – Loops, Conditionals and Arrays

## Program 1 – Welcome Message

**File:** `task2_1.asm`

This program asks the user for their name and how many times they want a welcome message displayed. It checks whether the number is greater than 50 and less than 100. If the number is valid, the program uses a loop to print the welcome message the requested number of times. If the number is invalid, an error message is displayed.

### Source Code

![Task 2.1 source code](screenshots/task2_1_code.png)

The program uses `read_char` to collect the user's name one character at a time and `read_int` to collect the number. It uses `cmp` and conditional jump instructions to validate the input.

### Successful Test

![Task 2.1 valid test](screenshots/task2_1_valid.png)

I tested the program using the number 75. The program accepted the input because it was greater than 50 and less than 100. It successfully printed the welcome message 75 times.

### Invalid Input Testing

![Task 2.1 small number](screenshots/task2_1_small.png)

I tested the program using 50. The program rejected this value because the number must be greater than 50.

![Task 2.1 large number](screenshots/task2_1_large.png)

I tested the program using 100. The program rejected this value because the number must be less than 100.

## Program 2 – Array Addition

**File:** `task2_2.asm`

This program creates an array containing 100 integers, starting at 1 and ending at 100. It uses a loop to initialise the array and another loop to calculate the total of all the elements.

### Array Declaration and Initialisation

![Task 2.2 array](screenshots/task2_2_array.png)

The program uses `resd 100` to reserve memory for 100 integers. Each integer uses four bytes of memory.

### Loop and Addition

![Task 2.2 loop](screenshots/task2_2_loop.png)

The program uses a loop to access each array element and add its value to the EAX register. The pointer moves forward by four bytes each time to access the next integer.

### Successful Execution

![Task 2.2 output](screenshots/task2_2_output.png)

The program successfully calculated the sum of all integers from 1 to 100. The result was 5050, which is the expected answer.

## Program 3 – Sum of a Selected Range

**File:** `task2_3.asm`

This program extends the previous array program by allowing the user to choose a starting and ending number. It checks that the range is valid before calculating the sum of the selected elements.

### User Input and Validation

![Task 2.3 validation](screenshots/task2_3_validation.png)

The program uses `read_int` to collect the starting and ending numbers. Conditional instructions check that both values are between 1 and 100 and that the starting number is not greater than the ending number.

### Range Calculation

![Task 2.3 calculation](screenshots/task2_3_calculation.png)

The program finds the correct starting position in the array and calculates how many elements need to be added. It then uses a loop to add the selected values together.

### Successful Execution

![Task 2.3 output](screenshots/task2_3_output.png)

I tested the program using a starting number of 10 and an ending number of 20. The program successfully calculated the sum as 165.

### Invalid Range Testing

![Task 2.3 invalid range](screenshots/task2_3_invalid.png)

I tested the program using an invalid range where the starting number was greater than the ending number. The program displayed an error message instead of attempting the calculation.

## Task 2 Summary

Task 2 improved my understanding of assembly programming by introducing loops, conditional instructions and arrays. I used conditional jumps to validate user input, loops to repeat instructions and arrays to store and access multiple integers. I also tested the programs using different inputs to check that they produced the expected results and handled invalid input correctly.

# Task 3 – Makefiles and Automated Building

## Introduction

Task 3 focuses on using Makefiles to automate the compilation and linking of the assembly programs created in Tasks 1 and 2. Instead of manually entering separate NASM and GCC commands for each program, I created a Makefile that manages the building process.

## Makefile Creation

![Task 3 Makefile](screenshots/task3_makefile.png)

I created a Makefile in the root directory of my repository. I used variables to define the source directory, NASM assembler and GCC compiler. I created an `all` target to build all five executable programs and a `clean` target to remove generated object files and executables.

## Successful Automatic Build

![Successful Make build](screenshots/task3_make_success.png)

I used the `make` command from the root directory of my repository. The Makefile automatically assembled the NASM files, compiled the C driver and linked the object files to create the executable programs. This saved time because I no longer needed to manually enter each compilation command.

## Checking the Executables

![All executables](screenshots/task3_executables.png)

After running make, I checked that all five executable programs had been created successfully inside the worksheet1/src directory. This confirmed that the Makefile could build the programs from Task 1 and Task 2.

## Testing Incremental Building

![Incremental build](screenshots/task3_incremental_build.png)

I ran the make command again without changing any source files. Make recognised that the programs were already up to date and did not unnecessarily rebuild them. This demonstrates how Make checks file dependencies and timestamps to make the building process more efficient.

## Task 3 Summary

Task 3 helped me understand how Makefiles can automate the compilation and linking of programs. I learned about targets, prerequisites and recipes, and how to use variables to organise the building instructions. I also learned how the make command checks whether files need rebuilding and how the clean target removes generated files. Overall, using a Makefile made managing and building my assembly programs much easier.