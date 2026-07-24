# Graded Lab Assignment (Modules 5-10)

**Course**: Linux Operating System & Systems Programming  
**Submission Format**: Public GitHub Repository  

---

## Repository Structure

This repository is organized into **5 dedicated folders** corresponding to Question 1 through Question 5. Each folder contains source code, input/output data files, visual PNG terminal screenshots, and a detailed `README.md` file featuring **step-by-step command execution logs with mandatory 1-2 sentence explanations after every command**.

| Folder | Topic & Description | Key Deliverables & Code |
| :--- | :--- | :--- |
| **[Question_1/](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_1)** | **Duplicate Submission & Backup Utility**<br>Shell script to identify duplicate student files, back up unique submissions, write summary reports, and isolate errors. | [`duplicate_backup.sh`](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_1/duplicate_backup.sh), [`report.txt`](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_1/report.txt), [`error.log`](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_1/error.log), [`screenshot_1.png`](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_1/screenshot_1.png) |
| **[Question_2/](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_2)** | **Web Server Process Monitor & Zombie Prevention**<br>C program managing child processes with `fork()`, reaping zombies asynchronously via `SIGCHLD` handlers, and terminating hung workers with `SIGTERM`/`SIGKILL`. | [`process_monitor.c`](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_2/process_monitor.c), [`process_monitor`](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_2/process_monitor), [`screenshot_2.png`](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_2/screenshot_2.png) |
| **[Question_3/](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_3)** | **Secure File-Processing System Calls Utility**<br>C program using low-level Linux system calls (`open`, `read`, `write`, `lseek`, `close`) for binary record management and in-place updates. | [`employee_db.c`](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_3/employee_db.c), [`employee_records.dat`](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_3/employee_records.dat), [`screenshot_3.png`](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_3/screenshot_3.png) |
| **[Question_4/](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_4)** | **Real-Time Log Monitoring Pipeline**<br>Continuous Unix pipeline using `tail -F`, `grep --line-buffered`, append redirection `>>`, and `/dev/null` for noise suppression. | [`log_monitor.sh`](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_4/log_monitor.sh), [`log_generator.sh`](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_4/log_generator.sh), [`error_report.log`](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_4/error_report.log), [`screenshot_4.png`](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_4/screenshot_4.png) |
| **[Question_5/](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_5)** | **Vi/Vim Crash Recovery Evaluation & Strategy**<br>Evaluation report of 5 recovery mechanisms, demonstration of swap buffer recovery (`vim -r`), diff verification, and reliable strategy proposal. | [`Vi_Recovery_Strategy.md`](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_5/Vi_Recovery_Strategy.md), [`server.conf`](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_5/server.conf), [`server.conf.recovered`](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_5/server.conf.recovered), [`screenshot_5.png`](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_5/screenshot_5.png) |

---

## Assignment Guidelines Compliance Checklist

- [x] **5 Distinct Folders**: Created `Question_1`, `Question_2`, `Question_3`, `Question_4`, `Question_5`.
- [x] **Commands Executed**: Listed exact terminal command lines in each folder's `README.md`.
- [x] **Corresponding Outputs**: Provided complete stdout/stderr outputs for every command.
- [x] **1-2 Sentence Explanations After EVERY Command**: Included mandatory 1-2 sentence explanations detailing actions and empirical observations.
- [x] **Created Files**: Included all script files (`.sh`), C binaries/source (`.c`), input data, reports (`.txt`, `.log`), and recovered configuration files.
- [x] **Screenshots**: High-resolution terminal screenshot images (`screenshot_1.png` to `screenshot_5.png`) in every folder.
- [x] **Public Repository Ready**: Prepared for public GitHub push.
