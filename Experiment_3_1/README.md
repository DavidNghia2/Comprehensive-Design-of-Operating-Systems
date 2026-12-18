# Experiment 3.1 – Simulation of Process Creation

Complete implementation, automated test suite, captured execution output, and academic laboratory report for **Experiment 3.1: Simulation of Process Creation** (Chapter 3 – *Comprehensive Design of Computer Operating Systems*).

## Deliverables

| File | Description |
| :--- | :--- |
| `lab01.c` | Complete ANSI C (C89) source code extracted from Appendix A of the laboratory guide, compatible with DOSBox / Open Watcom and modern C compilers. |
| `test_input.txt` | Automated test input script creating 12 new processes (13 total including root PID 0) across 5 tree levels, plus duplicate PID, invalid PID/PPID/priority, non-existent parent PID, and syntax-error tests. |
| `test_output.txt` | Genuine console output captured by compiling and executing `lab01.c` with `test_input.txt`. |
| `Experiment_3_1_Report.docx` | Complete academic laboratory report in English (Cover Page with blank student fields, Objectives, Content, Requirements, Environment, Design & Testing with 3 genuine embedded console screenshots, Reflection answering Section 3.1.9, and Experience; flowchart placeholder left ready for insertion). |
| `README.md` | Project overview, build instructions, and test summary. |

## Compilation and Execution

### Option 1: DOSBox / DOSBox-X with Open Watcom C (Target Lab Environment)

Inside DOSBox after mounting the project directory (e.g., `mount c d:\hoc` and `c:`):

```bat
wcl lab01.c
lab01.exe
```

To run with the prepared test script:

```bat
lab01.exe < test_input.txt > test_output.txt
```

### Option 2: Windows 11 with Microsoft Visual C/C++ Build Tools (Verified Environment)

From a Visual Studio Developer Command Prompt (or after calling `vcvars64.bat`):

```bat
cl /nologo /TC /Za /W4 /D_CRT_SECURE_NO_WARNINGS lab01.c /Fe:lab01.exe
lab01.exe < test_input.txt > test_output.txt
```

### Option 3: GCC / MinGW (Strict ANSI C89)

```sh
gcc -std=c89 -pedantic -Wall -Wextra lab01.c -o lab01
./lab01 < test_input.txt > test_output.txt
```

## Test Verification Summary

- **Compiler tested**: Microsoft (R) C/C++ Optimizing Compiler Version 19.44.35228 for x64 (`/TC /Za /W4`, 0 errors, 0 warnings).
- **Host OS**: Microsoft Windows 11 Pro for Workstations (Version 10.0.22621, 64-bit).
- **Processes created**: 12 new processes (`PID 1`–`PID 12`), 13 total including root `PID 0` (requirement: >= 10 new processes).
- **Tree depth**: 5 levels (`PID 0` at Level 1 through `PID 12` at Level 5; requirement: >= 4 levels).
- **Commands verified**: `createpc(pid,ppid,priority)`, `showdetail`, `showtree`, and `exit`.
- **Negative / boundary cases verified**:
  - Duplicate PID: `createpc(2,1,5)` -> `Error: PID already exists.`
  - Zero PID: `createpc(0,0,1)` -> `Error: invalid PID, parent PID, or priority.`
  - Negative PID: `createpc(-5,1,2)` -> `Error: invalid PID, parent PID, or priority.`
  - Negative PPID: `createpc(13,-1,2)` -> `Error: invalid PID, parent PID, or priority.`
  - Negative priority: `createpc(13,1,-2)` -> `Error: invalid PID, parent PID, or priority.`
  - Non-existent parent PID: `createpc(13,99,2)` -> `Error: parent PID does not exist.`
  - Malformed command syntax: `createpc(13,1)` -> `Usage: createpc(pid,ppid,priority)`
- **Post-error integrity**: Confirmed unchanged (`Total processes (including root): 13`, `Tree levels (root is level 1): 5`).

## Notes for Submission

1. Fill in your personal details on the Cover Page of `Experiment_3_1_Report.docx`.
2. Insert your flowchart at `[Insert Figure: Flowchart of the createpc() function here]` in Section 5.4.
3. Three genuine execution screenshots are already embedded in Section 5.8 (`Figures 1–3`); you may replace them with DOSBox/Open Watcom screenshots if required by your instructor.
