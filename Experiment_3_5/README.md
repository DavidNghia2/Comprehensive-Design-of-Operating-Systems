# Experiment 3.5 – Simulation of the Banker's Algorithm

## Overview

This directory contains the complete ANSI C89 implementation, test suite, genuine **DOSBox-X + Open Watcom v2** execution results, and academic laboratory report for **Experiment 3.5: Simulation of the Banker's Algorithm (Deadlock Avoidance)** in *Computer Operating Systems*.

The simulator implements Dijkstra's **Banker's Algorithm** and **Safety Algorithm** for multi-process, multi-resource systems (`n >= 3` processes, `m >= 3` resource types; default preset `n = 5`, `m = 3` from Lecture Slide 10). It supports both single-resource requests `(Process ID, Resource ID, Quantity)` per Lab Manual Section 3.5.6 and full-vector requests `(Process ID, r0, r1, ..., rm-1)` per Lecture Slides 17–21, complete with provisional allocation, local-copy safety verification (`Work`), and automatic rollback when a request would transition the system into an unsafe state.

---

## Deliverables

| File | Description |
|---|---|
| `lab05.c` | Complete ANSI C89 source code implementing the Banker's Algorithm and Safety Algorithm (compatible with 16-bit DOS via Open Watcom and DOSBox-X). |
| `LAB05.EXE` | Genuine 16-bit DOS executable compiled inside DOSBox-X using Open Watcom v2 (`wcl -bcl=dos lab05.c`, 0 warnings, 0 errors). |
| `dosbox_lab05.conf` | Ready-to-use DOSBox-X configuration that mounts `D:\WATCOM` (`W:\`) and `D:\hoc\Experiment_3_5` (`C:\`) and configures Open Watcom environment variables. |
| `test_cases.txt` | Formal specification of test scenarios `T01`–`T09` (initial safety check, safe requests, wait condition, unsafe request with rollback, exceeds-need error, invalid inputs, release, and custom 3×3 configuration). |
| `test_input.txt` | Deterministic input script reproducing all 9 test scenarios inside DOSBox-X. |
| `test_output.txt` | Verbatim execution output captured directly from `LAB05.EXE` running inside DOSBox-X 2026.10.01. |
| `Experiment_3_5_Report.docx` | Complete academic laboratory report in English with embedded genuine DOSBox-X screenshots, trace tables, test analysis, and reflection answers. |
| `README.md` | Project documentation and DOSBox-X + Open Watcom build/run instructions. |

---

## Verified Experimental Environment

- **Host Operating System**: Windows 11 (64-bit)
- **DOS Emulator**: **DOSBox-X 2026.10.01** (`D:\DOSBox-X\dosbox-x.exe`, TrueType `output = ttf`)
- **Compiler Toolchain**: **Open Watcom C/C++ x86 16-bit Version 2.0 beta (Dec 10 2026)** (`D:\WATCOM\BINW\wcl.exe`)
- **Language Standard**: Strict ANSI C89

---

## Compilation and Execution in DOSBox-X (Open Watcom)

### Option 1: Launch Using Provided DOSBox-X Config
Run from PowerShell or Windows Run dialog:

```powershell
D:\DOSBox-X\dosbox-x.exe -conf D:\hoc\Experiment_3_5\dosbox_lab05.conf
```

Once inside the DOSBox-X `C:\>` prompt, compile and execute:

```dos
wcl -bcl=dos lab05.c
lab05.exe
```

### Option 2: Manual Mount Inside DOSBox-X

```dos
mount W D:\WATCOM
mount C D:\hoc\Experiment_3_5
set WATCOM=W:
set PATH=W:\BINW;%PATH%
set INCLUDE=W:\H
set EDPATH=W:\EDDAT
C:
wcl -bcl=dos lab05.c
lab05.exe
```

### Reproducing Automated Test Output Inside DOSBox-X

```dos
lab05.exe < test_input.txt > test_output.txt
```

---

## Summary of Verified Results (Default 5×3 System)

- **Initial State (`Available = (3, 3, 2)`)**: **SAFE**, Safe Sequence `P1 -> P3 -> P4 -> P0 -> P2`, Final `Work = (10, 5, 7)`.
- **T02 (`P1` requests `(1, 0, 2)`)**: **GRANTED**, Safe Sequence `P1 -> P3 -> P4 -> P0 -> P2`, New `Available = (2, 3, 0)`.
- **T03 (`P4` requests `(3, 3, 0)` on updated state)**: **DENIED (Step 2 Wait)** — `Request[A]=3 > Available[A]=2`.
- **T04 (`P4` single-resource request: 3 units of `A`, i.e., `(3, 0, 0)`)**: **GRANTED**, 3-pass Safe Sequence `P3 -> P4 -> P1 -> P2 -> P0`, New `Available = (0, 3, 2)`.
- **T05 (`P0` single-resource request: 3 units of `B`, i.e., `(0, 3, 0)`)**: Passes Step 1 (`<= Need`) and Step 2 (`<= Available`), tentative `Available = (3, 0, 2)` leaves all 5 processes unable to finish -> **DENIED (UNSAFE)** and **ROLLED BACK** cleanly to `Available = (3, 3, 2)`.
- **T06–T09**: Post-rollback safe allocation, exceeds-need rejection, invalid PID / resource ID / negative quantity handling, resource release, and custom 3×3 system verification all **PASS**.
