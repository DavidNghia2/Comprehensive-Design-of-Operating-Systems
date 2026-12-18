# Comprehensive Design of Operating Systems

Laboratory implementations, test suites, execution logs, and academic reports for **Experiments 3.1 through 3.6** in *Comprehensive Design of Computer Operating Systems* (ANSI C89, Open Watcom / DOSBox-X compatible).

## Repository Structure

| Folder | Experiment | Source Code | Report (DOCX / PDF) |
|---|---|---|---|
| [`Experiment_3_1/`](Experiment_3_1/) | **3.1** – Simulation of Process Creation | `lab01.c` | `Experiment_3_1_Report.docx` / `.pdf` |
| [`Experiment_3_2/`](Experiment_3_2/) | **3.2** – Simulation of Process Termination | `lab02.c` | `Experiment_3_2.docx` / `.pdf` |
| [`Experiment_3_3/`](Experiment_3_3/) | **3.3** – Simulation of Process Synchronization (Semaphores) | `lab03.c` | `Experiment_3_3.docx` / `.pdf` |
| [`Experiment_3_4/`](Experiment_3_4/) | **3.4** – Simulation of FCFS Process Scheduling | `lab04.c` | `Experiment_3_4.docx` / `.pdf` |
| [`Experiment_3_5/`](Experiment_3_5/) | **3.5** – Implementation of the Banker's Algorithm | `lab05.c` | `Experiment_3_5_Report.docx` / `.pdf` |
| [`Experiment_3_6/`](Experiment_3_6/) | **3.6** – Implementation of the Enhanced Clock Page-Replacement Algorithm | `clock.c` | `Experiment_3_6_Report.docx` / `.pdf` |

## Build & Run (DOSBox-X + Open Watcom)

All C source files adhere strictly to **ANSI C89** and compile cleanly under **Open Watcom v2** inside **DOSBox-X**:

- **16-bit DOS target** (`Experiment 3.1`–`3.5`):
  ```dos
  wcl -bcl=dos lab05.c
  lab05.exe
  ```
- **32-bit DOS/4GW target** (`Experiment 3.6`):
  ```dos
  wcl386 -bt=dos clock.c
  clock.exe
  ```

See the individual `README.md` inside each experiment folder for detailed test cases and usage instructions.
