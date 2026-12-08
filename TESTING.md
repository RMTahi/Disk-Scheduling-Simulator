# Testing Documentation

## Project: Disk Scheduling Simulator

### Testing Environment
- Operating System: Ubuntu Linux
- Programming Language: C
- Compiler: GCC
- Build Tool: Make

### Testing Objective
The objective of testing is to verify that the Disk Scheduling Simulator correctly executes the implemented disk scheduling algorithms and
calculates total head movement.

### Test Cases

The project was tested using 10 separate input files.

| Test Case | Input File | Best Algorithm | Total Head Movement | Result |
| 1 | test1.txt | SSTF | 236 | Passed |
| 2 | test2.txt | FCFS | 100 | Passed |
| 3 | test3.txt | SSTF | 130 | Passed |
| 4 | test4.txt | SSTF | 90 | Passed |
| 5 | test5.txt | SSTF | 189 | Passed |
| 6 | test6.txt | FCFS | 100 | Passed |
| 7 | test7.txt | FCFS | 50 | Passed |
| 8 | test8.txt | FCFS | 100 | Passed |
| 9 | test9.txt | FCFS | 190 | Passed |
| 10 | test10.txt | SSTF | 640 | Passed |

### Testing Summary

- Total test cases executed: 10
- Test cases passed: 10
- Test cases failed: 0

### Conclusion

The simulator was tested using 10 different input files. The recorded results show that the program successfully executed the test cases and
identified the best-performing algorithm for each recorded input.
