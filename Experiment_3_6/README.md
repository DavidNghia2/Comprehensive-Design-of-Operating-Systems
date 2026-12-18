# Experiment 3.6 – Enhanced Clock Page-Replacement Algorithm

## Overview

This directory contains the complete ANSI C89 implementation, test suite, genuine **DOSBox-X + Open Watcom v2** execution results, and concise academic laboratory report (< 15 pages) for **Experiment 3.6: Implementation of the Enhanced Clock Page-Replacement Algorithm** in *Computer Operating Systems*.

The simulator models a process with **10 virtual pages (`P0`–`P9`)** mapped onto **5 physical frames (`F0`–`F4`)** using 1-bit reference (`A`) and modification (`M`) bitfields, circular traversal `k = (hand + i) % 5`, dynamic flag modification (`modify(p,A,M)`), simulated dirty-page write-backs, and comprehensive statistics tracking.

---

## Deliverables

| File | Description |
|---|---|
| `clock.c` | Complete ANSI C89 source code implementing the Enhanced Clock page-replacement algorithm (Open Watcom DOS & DOSBox-X compatible). |
| `CLOCK.EXE` | Genuine DOS/4GW 32-bit DOS executable compiled inside DOSBox-X using Open Watcom v2 (`wcl386 -bt=dos clock.c`, 0 warnings, 0 errors). |
| `dosbox_lab06.conf` | Ready-to-use DOSBox-X configuration mounting `D:\WATCOM` (`W:\`) and `D:\hoc\Experiment_3_6` (`C:\`). |
| `test_cases.txt` | Formal test specification (`T01`–`T07`) covering Slides 34–38, Case 3 restart scan, error handling, and reset. |
| `test_input.txt` | Deterministic input script reproducing all 7 test scenarios inside DOSBox-X. |
| `test_output.txt` | Verbatim execution output captured directly from `CLOCK.EXE` inside DOSBox-X 2026.10.01. |
| `Experiment_3_6_Report.docx` | Concise academic laboratory report (< 15 pages) with embedded genuine DOSBox-X screenshots, trace tables, flowchart placeholder, and reflection answers. |
| `README.md` | Project documentation and DOSBox-X build/run instructions. |

---

## Compilation and Execution in DOSBox-X (Open Watcom)

Launch DOSBox-X with the provided config:

```powershell
D:\DOSBox-X\dosbox-x.exe -conf D:\hoc\Experiment_3_6\dosbox_lab06.conf
```

Inside the DOSBox-X `C:\>` prompt, compile and run (per Lecture Slide 33):

```dos
wcl386 -bt=dos clock.c
clock.exe
```

To reproduce the automated test output inside DOSBox-X:

```dos
clock.exe < test_input.txt > test_output.txt
```

---

## Summary of Verified Results

- **T01 (Load 5 Pages, Slide 34)**: 5 faults, 0 hits, `F0:P0(1,0)..F4:P4(1,0)`, hand at `F0`.
- **T02 (6 Flag Modifications > 5, Slide 35)**: `F0:P0(1,0)`, `F1:P1(0,1)`, `F2:P2(1,1)`, `F3:P3(0,0)`, `F4:P4(1,0)`.
- **T03 (`access(5,R)`, Slide 36)**: First scan evicts `P3` (`F3`, clean, `WB=No`), hand -> `F4`.
- **T04 (`access(6,R)`, `access(7,W)`, `access(8,R)`, Slides 37–38)**:
  - `P6(R)` -> Second scan evicts `P1` (`F1`, dirty `WB=Yes`), hand -> `F2`.
  - `P7(W)` -> First scan evicts `P4` (`F4`, clean `WB=No`), hand -> `F0`.
  - `P8(R)` -> First scan evicts `P0` (`F0`, clean `WB=No`), hand -> `F1`.
  - Stats: `9 faults, 0 hits, 4 replacements, 1 write-back`, hand at `F1`.
- **T05 (`access(8,R)`, Slide 38)**: Page hit in `F0`; hand remains at `F1`.
- **T06 (`access(9,R)`, Case 3 Restart)**: All frames `A=1`; Scan 1 & Scan 2 fail (clearing all `A=0`); Restart-First scan evicts `P6` (`F1`, clean `WB=No`), hand -> `F2`.
- **T07 (Validation & Reset)**: Out-of-range page, invalid op, non-resident modify, and invalid bit rejected cleanly; `reset` restores empty frames and `hand = F0`.
