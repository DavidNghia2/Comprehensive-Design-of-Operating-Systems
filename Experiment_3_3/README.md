# Experiment 3.3 – Simulation of the P and V Primitives (Process Synchronization)

Complete ANSI C89 source extraction, interactive and self-test verification suite, captured genuine execution outputs, and academic laboratory report for **Experiment 3.3: Simulation of the P and V Primitives** (Chapter 3 – *Comprehensive Design of Computer Operating Systems*).

## Deliverables (`Experiment_3_3/`)

| File | Description |
| :--- | :--- |
| `lab03.c` | Complete ANSI C (C89) source code extracted verbatim from Appendix A, preserving record-based semaphores (`s0`–`s4`, initial `count = 1`), 20 processes (`P0`–`P19`), FIFO waiting queues, `blocked_on` tracking, `invariant_ok()`, and `--selftest`. |
| `test_input.txt` | Reproducible interactive test suite containing the Slide 10 / Slide 12 worked example on `s1`, extended independent tests across all five semaphores `s0`–`s4` (28 valid P/V operations total), and 9 error/boundary tests. |
| `test_output.txt` | Genuine interactive execution output captured from `lab03.exe < test_input.txt > test_output.txt`. |
| `selftest_output.txt` | Genuine built-in self-test output captured from `lab03.exe --selftest > selftest_output.txt` (16/16 PASS, `ALL TESTS PASSED`). |
| `Experiment_3_3_Report.docx` | Complete academic laboratory report in English matching the Experiment 3.1/3.2 layout, including semaphore theory, busy-waiting vs. record-based comparison, `Semaphore`/`Simulator` & `wait_operation()`/`signal_operation()` analysis, complete code, test & state transition tables, real outputs, 3 genuine embedded console screenshots (`Figures 1–3`), reflection answers (Section 3.3.9), and two separate flowchart placeholders. |
| `README.md` | Build, test, and submission guide. |

## Compilation and Execution

### Option 1: DOSBox / DOSBox-X with Open Watcom C (Target Lab Environment)

Inside DOSBox after mounting `D:\hoc\Experiment_3_3`:

```bat
wcl -bcl=dos lab03.c
lab03.exe
```

To run the test suite and built-in self-test:

```bat
lab03.exe < test_input.txt > test_output.txt
lab03.exe --selftest > selftest_output.txt
```

### Option 2: Windows 11 with Microsoft Visual C/C++ Build Tools (Verified Environment)

From a Visual Studio 2022 Developer Command Prompt (or after calling `vcvars64.bat`):

```bat
cl /nologo /TC /Za /W4 /D_CRT_SECURE_NO_WARNINGS lab03.c /Fe:lab03.exe
lab03.exe < test_input.txt > test_output.txt
lab03.exe --selftest > selftest_output.txt
```

### Option 3: GCC / MinGW (Strict ANSI C89)

```sh
gcc -std=c89 -pedantic -Wall -Wextra lab03.c -o lab03
./lab03 < test_input.txt > test_output.txt
./lab03 --selftest > selftest_output.txt
```

## Verification Summary

- **Compiler tested**: Microsoft (R) C/C++ Optimizing Compiler Version 19.44.35228 for x64 on Windows 11 Pro for Workstations (Version 10.0.22621, 64-bit).
- **Strict ANSI C89 compilation**: `cl /nologo /TC /Za /W4 /D_CRT_SECURE_NO_WARNINGS lab03.c /Fe:lab03.exe` -> **0 errors, 0 warnings**.
- **Interactive run**: **28 valid P/V operations** (14 `wait` + 14 `signal`) across all five semaphores `s0`–`s4` (including Slide 10 worked example on `s1`, boundary PIDs `P0` and `P19`, negative counts `-1`/`-2`, FIFO queues `[P3, P4]`, `[P8, P9]`, `[P12, P19]`) + **9 negative/error tests** -> exit code `0`.
- **Self-test run (`--selftest`)**: **16/16 PASS** with `invariant_ok(&sim)` verified at every step -> `ALL TESTS PASSED`, exit code `0`.

## Notes for Submission

1. Fill in your personal student details on the Cover Page of `Experiment_3_3_Report.docx`.
2. Insert both flowcharts at their dedicated placeholders in Sections 5.4 and 5.5:
   - `[Insert Figure: Flowchart of the wait_operation() function here]`
   - `[Insert Figure: Flowchart of the signal_operation() function here]`
3. Three genuine execution screenshots are already embedded in Section 5.9 (`Figures 1–3`); you may replace them with DOSBox/Open Watcom screenshots if required by your instructor.
