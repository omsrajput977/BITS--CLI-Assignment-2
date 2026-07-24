# Question 1: University Assignment Duplicate Submission Identifier & Backup System

## Overview
This solution provides an automated shell script (`duplicate_backup.sh`) designed for university Linux servers. The script processes student assignment submissions, computes content-based checksums to identify identical files regardless of file names, creates a secure backup of unique submissions, generates a comprehensive audit report, and isolates all error messages into a dedicated log file.

---

## Files in this Directory
- **[duplicate_backup.sh](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_1/duplicate_backup.sh)**: Executable shell script for identifying duplicate submissions and backing up unique files.
- **[submissions/](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_1/submissions)**: Directory containing student submission files for lab testing.
- **[backup/](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_1/backup)**: Destination directory containing only verified unique student submission files.
- **[report.txt](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_1/report.txt)**: Generated summary report logging processed files, identified duplicates, and backup statistics.
- **[error.log](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_1/error.log)**: Log file containing any warnings or standard error messages produced during script execution.
- **[screenshot_1.png](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_1/screenshot_1.png)**: Visual screenshot of terminal commands, execution output, and file inspection.

---

## Step-by-Step Command Execution & Explanations

### Command 1: Inspecting the Submissions Directory
```bash
ls -l submissions/
```
**Output:**
```text
-rw-r--r-- 1 student staff 103 Jul 24 23:06 student1_lab1.c
-rw-r--r-- 1 student staff 103 Jul 24 23:06 student2_lab1.c
-rw-r--r-- 1 student staff 123 Jul 24 23:06 student3_lab1.c
-rw-r--r-- 1 student staff 103 Jul 24 23:06 student4_lab1.c
-rw-r--r-- 1 student staff 110 Jul 24 23:06 student5_lab1.c
```
**Explanation:**
This command lists all student submission files present in the `submissions/` directory along with file sizes and timestamp metadata. It allows us to observe that 5 student files exist prior to running our duplicate filtering logic.

---

### Command 2: Making the Script Executable
```bash
chmod +x duplicate_backup.sh
```
**Output:**
*(No output returned on success)*

**Explanation:**
This command modifies the file permissions of `duplicate_backup.sh` to add execute permissions (`+x`) for the user. This ensures the Linux shell can execute the script directly as a standalone binary program.

---

### Command 3: Executing the Duplicate & Backup Utility
```bash
./duplicate_backup.sh ./submissions ./backup ./report.txt ./error.log
```
**Output:**
```text
Processing complete. Report saved to './report.txt'.
Execution completed with 0 errors.
```
**Explanation:**
This command runs the shell script with explicitly declared paths for source submissions, backup directory, report file, and error log. The script successfully processed all files, created the backup folder, filtered duplicates, and reported 0 execution errors.

---

### Command 4: Displaying the Generated Processing Report
```bash
cat report.txt
```
**Output:**
```text
==================================================
  University Assignment Duplicate & Backup Log
  Execution Timestamp: 2026-07-24 23:07:44
==================================================
[INFO] Processing submission files from: ./submissions
[UNIQUE] File 'student4_lab1.c' backed up to './backup/'.
[DUPLICATE] File 'student2_lab1.c' is a duplicate of 'student4_lab1.c'.
[UNIQUE] File 'student5_lab1.c' backed up to './backup/'.
[UNIQUE] File 'student3_lab1.c' backed up to './backup/'.
[DUPLICATE] File 'student1_lab1.c' is a duplicate of 'student4_lab1.c'.
--------------------------------------------------
                  SUMMARY REPORT                  
--------------------------------------------------
Total Files Processed : 5
Total Duplicate Files : 2
Total Unique Backed Up: 3
--------------------------------------------------
Backup Location       : ./backup
Error Log Location    : ./error.log
==================================================
```
**Explanation:**
This command prints the full contents of `report.txt` to the terminal screen. We observe that out of 5 submission files, 2 duplicates (`student2_lab1.c` and `student1_lab1.c`) were correctly flagged, and 3 unique files were successfully backed up.

---

### Command 5: Verifying the Contents of the Backup Directory
```bash
ls -la backup/
```
**Output:**
```text
total 24
drwxr-xr-x 5 student staff 160 Jul 24 23:07 .
drwxr-xr-x 7 student staff 224 Jul 24 23:07 ..
-rw-r--r-- 1 student staff 123 Jul 24 23:07 student3_lab1.c
-rw-r--r-- 1 student staff 103 Jul 24 23:07 student4_lab1.c
-rw-r--r-- 1 student staff 110 Jul 24 23:07 student5_lab1.c
```
**Explanation:**
This command inspects the target `backup/` directory to confirm that only unique student files were copied. The output verifies that duplicate files were omitted and only the 3 unique submissions are stored safely.

---

### Command 6: Inspecting the Isolated Error Log
```bash
cat error.log
```
**Output:**
*(Empty file)*

**Explanation:**
This command reads the `error.log` file created by error redirection during script execution. An empty output confirms that all command executions and file I/O operations completed cleanly without standard error warnings.

---

## Technical Justifications

### 1. Linux Commands Used
- **`find "$SRC_DIR" -maxdepth 1 -type f`**: Safely scans only regular files inside the target directory without recursing into unwanted subdirectories or processing non-file sockets.
- **`md5sum` / `md5`**: Computes cryptographic 128-bit hashes based on raw file byte content. Comparing hash digests guarantees accurate duplicate identification even if students rename their submission files.
- **`mkdir -p`**: Ensures target directories are created automatically without throwing errors if the directory already exists.
- **`cp -p` / `shutil.copy2`**: Preserves original file attributes, mode permissions, and timestamps during backup creation.

### 2. Redirection Operators & Error Handling
- **`>` (Truncate & Write)**: Used to re-initialize `report.txt` and `error.log` at the start of each execution, ensuring legacy log data is cleared.
- **`>>` (Append & Write)**: Appends formatted log strings, execution timestamps, and summary statistics to `report.txt` without overwriting prior entries.
- **`2>>` (Stderr Append Redirection)**: Redirects Standard Error (file descriptor 2) from commands like `md5sum`, `find`, and `cp` into `error.log`. This isolates system diagnostics and prevents corrupt error text from cluttering the primary user report.

---

## Execution Screenshot
![Question 1 Terminal Screenshot](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_1/screenshot_1.png)
