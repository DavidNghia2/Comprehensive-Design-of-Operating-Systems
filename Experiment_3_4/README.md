# Experiment 3.4 – Simulation of First-Come, First-Served (FCFS) Scheduling

Complete ANSI C89 non-preemptive FCFS process scheduling simulator, full `T01`–`T10` test suite, captured genuine execution output, and academic laboratory report for **Experiment 3.4: Simulation of First-Come, First-Served (FCFS) Scheduling** (Chapter 3 – *Comprehensive Design of Computer Operating Systems*).

## Deliverables (`Experiment_3_4/`)

| File | Description |
| :--- | :--- |
| `lab04.c` | Complete ANSI C (C89) non-preemptive FCFS scheduler with 10 default processes (`P0`–`P9`), 32-bit `long` time fields, stable index insertion sort, CPU idle interval detection, safe empty-set handling, and the 7-option interactive menu. |
| `test_input.txt` | Reproducible interactive input script executing all 10 scenarios (`T01`–`T10`), 3 dynamic arrival-time modifications on the default workload, `Restore defaults`, `Clear all`, and clean `Exit`. |
| `test_output.txt` | Genuine execution output captured from `lab04.exe < test_input.txt > test_output.txt`. |
| `test_cases.txt` | Structured specification of all test cases (`T01`–`T10`) with inputs and expected metrics. |
| `Experiment_3_4_Report.docx` | Complete academic laboratory report in English matching Experiments 3.1–3.3, including scheduling theory, PCB/sort/`schedule()` analysis, complete source code, default & before/after comparison tables, convoy effect & idle utilization analysis, `T01`–`T10` verification table, actual output, 4 genuine embedded console screenshots (`Figures 1–4`), Section 3.4.9 reflection answers, and flowchart & Gantt chart placeholders. |
| `README.md` | Build, execution, and verification guide. |

## Compilation and Execution

### Option 1: DOSBox / DOSBox-X with Open Watcom C (Target Lab Environment)

Inside DOSBox after mounting `D:\hoc\Experiment_3_4` (e.g., `mount c d:\hoc\Experiment_3_4` and `c:`):

```bat
wcl -bcl=dos lab04.c
lab04.exe
```

To run with the automated test script:

```bat
lab04.exe < test_input.txt > test_output.txt
```

### Option 2: Windows 11 with Microsoft Visual C/C++ Build Tools (Verified Environment)

From a Visual Studio 2022 Developer Command Prompt (or after calling `vcvars64.bat`):

```bat
cl /nologo /TC /Za /W4 /D_CRT_SECURE_NO_WARNINGS lab04.c /Fe:lab04.exe
lab04.exe < test_input.txt > test_output.txt
```

### Option 3: GCC / MinGW (Strict ANSI C89)

```sh
gcc -std=c89 -pedantic -Wall -Wextra lab04.c -o lab04
./lab04 < test_input.txt > test_output.txt
```

## Verification Summary (`T01`–`T10`)

- **Host & Compiler tested**: Windows 11 Pro for Workstations (Version 10.0.22621, 64-bit), Microsoft (R) C/C++ Optimizing Compiler Version 19.44.35228 for x64 (`/TC /Za /W4`, **0 errors, 0 warnings**).
- **T01 (Default 10 processes `P0`–`P9`)**: Total service = `35`, Total idle = `0`, Final completion = `35`, Average waiting time = `12.70`, Average turnaround time = `16.20`, CPU utilization = `100.00%`.
- **T02 (Equal arrival times / stable order)**: 3-way tie at `t = 0` strictly preserved creation order `P1 -> P2 -> P3` (`Avg WT = 2.33`, `Avg TAT = 5.33`, `CPU util = 100.00%`).
- **T03 (CPU idle intervals — Slide 15)**: `P1(5,2)`, `P2(10,3)` -> `IDLE 0..5 (5)`, `P1 5..7`, `IDLE 7..10 (3)`, `P2 10..13`; Total idle = `8`, Final completion = `13`, CPU utilization = `38.46%`.
- **T04 (Dynamic arrival modification x3+)**: `P9: 9->0` (`Avg WT = 11.30`), `P5: 5->0` (`Avg WT = 11.60`, 3-way tie `P0->P5->P9`), `P0: 0->12` (`Avg WT = 10.90`); Option 1 confirmed original PCB creation positions unchanged.
- **T05, T06, T09, T10**: Duplicate PID (`P3`), negative arrival (`-2`), zero service (`0`), invalid arrival updates (`-4`, `abc`), and nonexistent PID (`P99`) all rejected cleanly.
- **T07 (Empty process set)**: `Clear all` + `List` + `Schedule` handled safely with zero division-by-zero errors.
- **T08 (Upper time limit `30000 + 30000`)**: `P1(30000,30000)` finishes at `60000` and `P2(30000,10000)` finishes at `70000` with zero 16-bit integer overflow (`long` arithmetic).
- **Restore defaults & Exit**: Cleanly restored `P0`–`P9` baseline and exited with code `0`.

## Notes for Submission

1. Fill in your personal student details on the Cover Page of `Experiment_3_4_Report.docx`.
2. Insert your flowchart and Gantt chart at the dedicated placeholders in Section 5.4:
   - `[Insert Figure: Flowchart of the FCFS schedule() function here]`
   - `[Insert Figure: Gantt Chart of the FCFS execution timeline here]`
3. Four genuine execution screenshots are already embedded in Section 5.9 (`Figures 1–4`); you may replace them with DOSBox/Open Watcom screenshots if required by your instructor.
