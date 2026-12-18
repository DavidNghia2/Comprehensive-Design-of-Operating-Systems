# Experiment 3.2 – Simulation of Process Termination

Complete ANSI C89 implementation, automated test suite, genuine execution output, memory-safety verification, and academic laboratory report for **Experiment 3.2: Simulation of Process Termination** (Chapter 3 – *Comprehensive Design of Computer Operating Systems*).

## Deliverables (`Experiment_3_2/`)

| File | Description |
| :--- | :--- |
| `lab02.c` | Complete ANSI C (C89) source code built upon Experiment 3.1 (`lab01.c`), adding recursive cascade process termination (`terminatepc()`, `detach_from_parent()`, `remove_from_list()`, `destroy_subtree()`) and root `PID 0` protection. |
| `test_input.txt` | Deterministic 46-command test suite creating 20 new processes (`PID 1`–`PID 20`, 21 total including root `PID 0`) across 5 tree levels, testing leaf/parent/grandparent cascade termination, error cases, root protection, and post-termination process creation. |
| `test_output.txt` | Genuine console output captured by executing `lab02.exe < test_input.txt > test_output.txt`. |
| `Experiment_3_2_Report.docx` | Complete academic laboratory report in English matching the Experiment 3.1 format, including PCB/tree/list/algorithm analysis, full source code, test & hierarchy comparison tables, actual output, 4 genuine embedded console screenshots (`Figures 1–4`), reflection answers (Section 3.2.9), and flowchart placeholder. |
| `README.md` | Build, test, memory-verification, and submission guide. |

## Compilation and Execution

### Option 1: DOSBox / DOSBox-X with Open Watcom C (Target Lab Environment)

Inside DOSBox after mounting `D:\hoc\Experiment_3_2`:

```bat
wcl lab02.c
lab02.exe
```

To execute with the automated test script:

```bat
lab02.exe < test_input.txt > test_output.txt
```

### Option 2: Windows 11 with Microsoft Visual C/C++ Build Tools (Verified Environment)

From a Visual Studio 2022 Developer Command Prompt (or after calling `vcvars64.bat`):

```bat
cl /nologo /TC /Za /W4 /D_CRT_SECURE_NO_WARNINGS lab02.c /Fe:lab02.exe
lab02.exe < test_input.txt > test_output.txt
```

### Option 3: Memory-Safety Verification (AddressSanitizer)

```bat
cl /nologo /TC /W4 /Zi /fsanitize=address /D_CRT_SECURE_NO_WARNINGS lab02.c /Fe:lab02_asan.exe
lab02_asan.exe < test_input.txt
```

### Option 4: GCC / MinGW (Strict ANSI C89)

```sh
gcc -std=c89 -pedantic -Wall -Wextra lab02.c -o lab02
./lab02 < test_input.txt > test_output.txt
```

## Verification Summary

- **Strict ANSI C89 build**: `cl /nologo /TC /Za /W4 /D_CRT_SECURE_NO_WARNINGS lab02.c /Fe:lab02.exe` -> **0 errors, 0 warnings**, exit code `0`.
- **AddressSanitizer check**: `cl /nologo /TC /W4 /Zi /fsanitize=address ...` -> **0 ASan errors**, exit code `0`, byte-for-byte identical output to standard build.
- **CRT Debug Heap leak check**: `_CrtDumpMemoryLeaks()` -> **`CRT_LEAKS_DETECTED=0`** (0 bytes leaked).
- **Initial hierarchy**: 20 new processes (`PID 1`–`PID 20`), 21 total including root `PID 0`, **5 levels**.
- **Terminations verified** (with `showdetail` and `showtree` after each):
  - `terminatepc(20)` — Leaf process & global list `tail` (`removed 1`, remaining `20`, levels `5`).
  - `terminatepc(4)` — Middle sibling with direct children `11, 12` (`removed 3`, remaining `17`, levels `5`).
  - `terminatepc(3)` — First child with children `9, 10` and grandchildren `18, 19` (`removed 5` in post-order `18, 19, 9, 10, 3`, remaining `12`, levels `5 -> 4`).
  - `terminatepc(8)` — Last sibling with child `17` (`removed 2`, remaining `10`, levels `4`).
- **Error handling verified**: non-existent PID (`99`), negative PID (`-5`), already terminated target (`3`), already cascade-terminated grandchild (`18`), root protection (`0` — additional design decision), malformed syntax (`abc`).
- **Post-termination creation verified**: `createpc(21,1,2)`, `createpc(22,14,5)`, and reused freed PID `createpc(4,21,3)` -> total `13`, levels restored to `5`.

## Notes for Submission

1. Fill in your personal student details on the Cover Page of `Experiment_3_2_Report.docx`.
2. Insert your flowchart at `[Insert Figure: Flowchart of the terminatepc() function here]` in Section 5.5 (see Section 5.4 for the companion recursive helper `destroy_subtree()`).
3. Four genuine execution screenshots are already embedded in Section 5.10 (`Figures 1–4`); you may replace them with DOSBox/Open Watcom screenshots if required by your instructor.
