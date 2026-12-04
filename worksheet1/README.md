# Assembly Programming Worksheet 1

This repository contains the assembly programming tasks for Worksheet 1, covering basic assembly programming, loops, conditionals, arrays, and automated building using Makefiles.

## Task 1 – Basic Assembly Programming

### Program 1 – Adding two integers
The first program uses NASM assembly language to add two integers stored in global memory. The program loads the first integer into the EAX register, adds the second integer, and stores the result in memory. It then uses the `print_int` function to display the answer.

**Program 1 source code:**

![Task 1 Source Code](screenshots/task1.png)

**Program 1 execution:**

![Task 1 Execution](screenshots/task1_execution.png)

The program was tested using the values 15 and 6. It successfully calculated and displayed 21.

### Program 2 – Adding two user inputs
The second program was developed to allow the user to enter two integers. It uses `read_int` to collect the numbers and stores them in separate memory locations. The program then adds the values together and uses `print_string` and `print_int` to display the full calculation.

**Program 2 source code:**

![Task 1.2 Source Code](screenshots/task1_2.png)

**Program 2 execution:**

![Task 1.2 Execution](screenshots/task1_2_execution.png)

The program was tested using 10 and 20. The result was 30, showing that the program can accept user input and correctly calculate the sum.

---

## Task 2 – Loops, Conditionals and Arrays

### Program 1 – Welcome Message
**File:** `task2_1.asm`

This program asks the user for their name and how many times they want a welcome message displayed. It checks whether the number is greater than 50 and less than 100. If the number is valid, the program uses a loop to print the welcome message the requested number of times. If the number is invalid, an error message is displayed.

**Source Code:**
The program uses `read_char` to collect the user's name one character at a time and `read_int` to collect the number. It uses `cmp` and conditional jump instructions to validate the input.

**Successful Test:**
I tested the program by entering the name "Jabril" and the number 56. The program accepted the input because it was greater than 50 and less than 100. It successfully printed the welcome message 56 times.

![Task 2.1 valid test](screenshots/task2_1pass.png)

**Invalid Input Testing:**
I tested the program using the numbers 50 and 100. The program correctly rejected both inputs. For 50, it displayed "Error: Number is too small." and for 100, it displayed "Error: Number is too large."

![Task 2.1 invalid tests](screenshots/task2_1fail.png)

### Program 2 – Array Addition
**File:** `task2_2.asm`

This program creates an array containing 100 integers, starting at 1 and ending at 100. It uses a loop to initialise the array and another loop to calculate the total of all the elements.

**Array Declaration and Initialisation:**
The program uses `resd 100` to reserve memory for 100 integers in the `.bss` segment. Each integer uses four bytes of memory.

![Task 2.2 array](screenshots/task2_2array.png)

**Loop and Addition:**
The program uses a `sum_loop` to access each array element, adding its value to the EAX register. The pointer (`esi`) moves forward by 4 bytes each time to access the next integer, and the `loop` instruction manages the iteration count.

![Task 2.2 loop](screenshots/task2_2sumloop.png)

**Successful Execution:**
The program successfully calculated the sum of all integers from 1 to 100. The result was 5050, which is the expected answer.

![Task 2.2 output](screenshots/task2_2pass.png)

### Program 3 – Sum of a Selected Range
**File:** `task2_3.asm`

This program extends the previous array program by allowing the user to choose a starting and ending number. It checks that the range is valid before calculating the sum of the selected elements.

**User Input and Validation:**
The program uses `read_int` to collect the starting and ending numbers. Conditional instructions (like `jl` and `jg`) check that both values are between 1 and 100 and that the starting number is not greater than the ending number.

![Task 2.3 validation](screenshots/task2_3validation.png)

**Range Calculation:**
The program finds the correct starting position in the array by calculating an offset. It then determines the number of elements to add and uses a loop to calculate the total sum of that specific range.

![Task 2.3 calculation](screenshots/task2_3calc.png)

**Successful Execution:**
I tested the program using a starting number of 24 and an ending number of 56. The program successfully calculated the sum as 1320.

![Task 2.3 output](screenshots/task2_3pass.png)

**Invalid Range Testing:**
I tested the program using an invalid range where the starting number was 80 and the ending number was 20. The program correctly identified that the start was greater than the end and displayed "Error: Invalid range."

![Task 2.3 invalid range](screenshots/task2_3fail.png)

### Task 2 Summary
Task 2 improved my understanding of assembly programming by introducing loops, conditional instructions, and arrays. I used conditional jumps to validate user input, loops to repeat instructions, and arrays to store and access multiple integers. I also tested the programs using different inputs to check that they produced the expected results and handled invalid input correctly.

---

## Task 3 – Makefiles and Automated Building

### Introduction
Task 3 focuses on using Makefiles to automate the compilation and linking of the assembly programs created in Tasks 1 and 2. Instead of manually entering separate NASM and GCC commands for each program, I created a Makefile that manages the building process.

### Makefile Creation
I created a Makefile in the root directory of my repository. I used variables to define the source directory (`SRC = worksheet1/src`), NASM assembler, and GCC compiler. I created an `all` target to build all five executable programs and a `clean` target to remove generated object files and executables.

![Task 3 Makefile](screenshots/task3_makefile_withnotes.png)

### Successful Automatic Build
I used the `make` command from the root directory of my repository. The Makefile automatically assembled the NASM files, compiled the C driver, and linked the object files to create the executable programs. This saved time because I no longer needed to manually enter each compilation command.

![Successful Make build](screenshots/task3_make_success.png)

### Checking the Executables
After running make, I checked that all five executable programs (`task1`, `task1_2`, `task2_1`, `task2_2`, and `task2_3`) had been created successfully inside the `worksheet1/src` directory with the correct permissions (`-rwxrwx---`). This confirmed that the Makefile could build the programs from Task 1 and Task 2.

![All executables](screenshots/task3_executables.png)

### Testing Incremental Building
I ran the `make` command again without changing any source files. Make recognised that the programs were already up to date and printed "make: Nothing to be done for 'all'." This demonstrates how Make checks file dependencies and timestamps to make the building process more efficient.

![Incremental build](screenshots/task3_make_nothingtobedone.png)

### Task 3 Summary
Task 3 helped me understand how Makefiles can automate the compilation and linking of programs. I learned about targets, prerequisites, and recipes, and how to use variables to organise the building instructions. I also learned how the `make` command checks whether files need rebuilding and how the `clean` target removes generated files. Overall, using a Makefile made managing and building my assembly programs much easier.