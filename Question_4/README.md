# Question 4: Log Monitoring Tool - Real-Time Command Pipeline & I/O Redirection

## Overview
Enterprise system administrators require lightweight, continuous log monitoring utilities that track production server logs, isolate critical errors in real time, persist extracted log entries to disk, and run silently without consuming excessive system RAM or CPU resources.

This project implements an efficient continuous Unix command pipeline:
```bash
tail -F server.log 2>/dev/null | grep --line-buffered "ERROR" >> error_report.log
```

---

## Files in this Directory
- **[log_monitor.sh](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_4/log_monitor.sh)**: Executable shell script encapsulating the log monitoring pipeline.
- **[log_generator.sh](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_4/log_generator.sh)**: Helper script simulating real-time web server event logs.
- **[server.log](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_4/server.log)**: Input server log file containing mixed `INFO`, `DEBUG`, `WARN`, and `ERROR` streams.
- **[error_report.log](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_4/error_report.log)**: Persistent destination log file storing extracted `ERROR` entries.
- **[screenshot_4.png](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_4/screenshot_4.png)**: Screenshot demonstrating log generation, pipeline execution, and filtered error report output.

---

## Step-by-Step Command Execution & Explanations

### Command 1: Making Scripts Executable
```bash
chmod +x log_generator.sh log_monitor.sh
```
**Output:**
*(No output returned on success)*

**Explanation:**
This command applies executable permissions (`+x`) to both `log_generator.sh` and `log_monitor.sh`. This ensures both scripts can be executed directly by the shell process.

---

### Command 2: Running the Log Generator Simulation
```bash
./log_generator.sh
```
**Output:**
```text
[INIT] Log Generator started. Writing entries to server.log...
[COMPLETED] Log generation finished.
```
**Explanation:**
This command executes `log_generator.sh`, creating `server.log` and populating it with 10 real-time sample log lines spanning `INFO`, `DEBUG`, `WARN`, and `ERROR` categories. We observe that the generator executed and completed cleanly.

---

### Command 3: Inspecting Unfiltered Raw Log File
```bash
tail -n 10 server.log
```
**Output:**
```text
[2026-07-24 23:10:47] INFO [Auth] User alice_23 logged in successfully.
[2026-07-24 23:10:48] DEBUG [DB] Connection pool initialized with 10 active sockets.
[2026-07-24 23:10:48] ERROR [Payment] Credit card gateway timeout for transaction #84920.
[2026-07-24 23:10:49] INFO [HTTP] GET /api/v1/products - 200 OK (14ms)
[2026-07-24 23:10:49] WARN [Disk] Disk space usage on /var/log exceeded 82% threshold.
[2026-07-24 23:10:50] ERROR [Database] Failed to acquire row lock on table 'orders' (Deadlock detected).
[2026-07-24 23:10:50] INFO [Auth] User bob_admin updated security profile.
[2026-07-24 23:10:51] ERROR [System] Memory allocation failure in worker thread #4 (OOM).
[2026-07-24 23:10:51] DEBUG [Cache] Cache hit ratio: 94.2% on Redis cluster.
[2026-07-24 23:10:52] ERROR [API] 500 Internal Server Error - NullPointerException in OrderController.java:142
```
**Explanation:**
This command prints the last 10 lines of `server.log` to demonstrate the raw, unfiltered stream of log messages. We observe that the log contains mixed severity levels including non-critical `INFO` and `DEBUG` statements.

---

### Command 4: Executing the Filter Pipeline & Redirection
```bash
tail -n +1 server.log 2>/dev/null | grep --line-buffered "ERROR" >> error_report.log 2>/dev/null
```
**Output:**
*(Pipeline operates silently via stdout/stderr redirection)*

**Explanation:**
This command runs the Unix pipeline: `tail` streams incoming lines, `grep` filters only lines matching `"ERROR"`, `>>` appends them to `error_report.log`, and `2>/dev/null` suppresses diagnostic noise. We observe that the pipeline ran silently without printing junk text to stdout.

---

### Command 5: Inspecting the Filtered Error Report
```bash
cat error_report.log
```
**Output:**
```text
[2026-07-24 23:10:48] ERROR [Payment] Credit card gateway timeout for transaction #84920.
[2026-07-24 23:10:50] ERROR [Database] Failed to acquire row lock on table 'orders' (Deadlock detected).
[2026-07-24 23:10:51] ERROR [System] Memory allocation failure in worker thread #4 (OOM).
[2026-07-24 23:10:52] ERROR [API] 500 Internal Server Error - NullPointerException in OrderController.java:142
```
**Explanation:**
This command reads the resulting `error_report.log` file created by the monitoring pipeline. We observe that all non-error entries were filtered out and exactly 4 `ERROR` entries were extracted into the report.

---

## Technical Deep-Dive: Pipeline Architecture & Efficiency

### 1. Unix Pipes (`|`) & Inter-Process Communication
- The pipe operator (`|`) connects the Standard Output (file descriptor 1) of `tail` directly to the Standard Input (file descriptor 0) of `grep` via an in-memory kernel buffer ring.
- **Efficiency**: Avoids writing intermediate temporary files to disk, reducing disk I/O latency to zero and allowing real-time processing in RAM.

### 2. Real-Time Streaming with `tail -F`
- `-f` / `-F` monitors file growth, continuously reading new bytes appended to `server.log`.
- Flag `-F` tracks file rotation (if log rotation scripts rename or recreate `server.log`), ensuring uninterrupted log monitoring.

### 3. Line Buffering (`grep --line-buffered`)
- By default, standard output from utilities in a pipeline is block-buffered (e.g., waiting for 4KB of data before flushing).
- Adding `--line-buffered` forces `grep` to flush every single matching line immediately upon detection, guaranteeing real-time alerting for server monitors.

### 4. Append Redirection (`>>`)
- Using `>>` instead of `>` ensures that new error messages are appended to `error_report.log` without overwriting historical error logs.

### 5. Suppressing Noise with `/dev/null`
- `2> /dev/null` redirects Standard Error (FD 2) to the Unix null device (black hole pseudo-device).
- Suppresses file access warnings, line count notifications, or permission warnings, keeping system daemons silent and clean.

---

## Execution Screenshot
![Question 4 Terminal Screenshot](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_4/screenshot_4.png)
