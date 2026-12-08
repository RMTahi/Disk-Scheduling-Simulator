# Disk Scheduling Simulator

## Project Overview
Disk Scheduling Simulator is a C-based project developed for the Operating System Lab. It simulates different disk scheduling algorithms and compares their performance based on total head movement and average seek distance.

## Features
- Supports manual and random disk request input.
- Allows users to set disk size and initial head position.
- Simulates six disk scheduling algorithms.
- Displays head movement and total head movement.
- Calculates average seek distance.
- Compares algorithms to identify the best-performing algorithm for a given input.
- Includes sample test cases.

## Implemented Algorithms
1. FCFS (First Come First Serve)
2. SSTF (Shortest Seek Time First)
3. SCAN
4. C-SCAN (Circular SCAN)
5. LOOK
6. C-LOOK (Circular LOOK)

## Technologies Used
- Programming Language: C
- Operating System: Linux (Ubuntu)
- Compiler: GCC
- Build Tool: Make

## Project Structure
Disk-Scheduling-Simulator/
│
├── disk_scheduling.c
├── Makefile
├── test.txt
├── test1.txt
├── test2.txt
├── test3.txt
├── test4.txt
├── test5.txt
├── test6.txt
├── test7.txt
├── test8.txt
├── test9.txt
├── test10.txt
├── README.md
└── TESTING.md

## How to Compile and Run

Open the terminal in the project directory.

Compile the project:

```bash
make
```

Run the simulator:

```bash
./disk_scheduling
```

To clean the compiled executable:

```bash
make clean
```

## Team Members
- **Team Leader:** Ranhuma Mostafa
- **Team Member:** Sabiha Sami

## Course
Operating System Lab

## Project Type
Academic Lab Project
