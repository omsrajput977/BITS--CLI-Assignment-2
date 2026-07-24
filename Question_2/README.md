# Question 2: Web Server Child Process Monitor & Zombie Prevention System

## Overview
High-concurrency web servers rely on process isolation to handle incoming HTTP requests. However, unmonitored child processes can crash, hang indefinitely due to deadlocks, or turn into **Zombie processes** (defunct process entries that consume system process table slots).

This project presents a robust C program (`process_monitor.c`) that:
1. Spawns child worker processes using `fork()`.
2. Monitors worker execution using process tables and signal handlers.
3. Prevents zombie accumulation asynchronously via `SIGCHLD` handlers and non-blocking `waitpid()` calls.
4. Detects hung/unresponsive processes and terminates them cleanly using `SIGTERM` and `SIGKILL` signals.

---

## Files in this Directory
- **[process_monitor.c](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_2/process_monitor.c)**: C source code for worker process creation, signal handling, and monitoring.
- **[process_monitor](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_2/process_monitor)**: Compiled executable binary program.
- **[screenshot_2.png](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_2/screenshot_2.png)**: Screenshot showing compilation, program execution, signal handling, and clean process exit.

---

## Step-by-Step Command Execution & Explanations

### Command 1: Compiling the C Program
```bash
gcc -Wall -Wextra process_monitor.c -o process_monitor
```
**Output:**
*(Compilation clean with zero errors and zero warnings)*

**Explanation:**
This command uses the GCC compiler with all strict warning flags (`-Wall -Wextra`) to compile `process_monitor.c` into an executable named `process_monitor`. We observe that the code compiled cleanly without any warnings or syntax errors.

---

### Command 2: Running the Process Monitor Binary
```bash
./process_monitor
```
**Output:**
```text
======================================================================
        WEB SERVER PROCESS MONITOR & ZOMBIE PREVENTION DEMO           
======================================================================
[MONITOR] Master Process (PID: 40917) initializing...
[MONITOR] Forked Child Worker 0 assigned PID: 40921.
[MONITOR] Forked Child Worker 1 assigned PID: 40922.
[MONITOR] Forked Child Worker 2 assigned PID: 40923.
[MONITOR] Forked Child Worker 3 assigned PID: 40924.
[MONITOR] All 4 child workers spawned. Monitoring execution (Timeout = 5s)...

  [WORKER 0] Processing lightweight web request... sleeping 1s.
  [WORKER 3] Processing image thumbnail request... sleeping 2s.
  [WORKER 1] Processing database query request... sleeping 3s.
  [WORKER 2] [CRITICAL] Request encountered deadlock! Entering infinite hang state...
[MONITOR] Child Worker 0 (PID: 40921) exited normally with status 0.
[MONITOR] Child Worker 3 (PID: 40924) exited normally with status 0.
[MONITOR] Child Worker 1 (PID: 40922) exited normally with status 0.

[MONITOR] [WARNING] Worker 2 (PID: 40923) exceeded timeout limit (Elapsed: 5s >= 5s)!
[MONITOR] Sending SIGTERM (Signal 15) to Worker 2 (PID: 40923)...
[MONITOR] Child Worker 2 (PID: 40923) was terminated by signal 15 (Terminated: 15).

======================================================================
[MONITOR] All worker processes terminated cleanly.
[MONITOR] Active workers remaining: 0
[MONITOR] Zombie process count: 0 (All reaped via SIGCHLD & waitpid)
======================================================================
```
**Explanation:**
This command executes the compiled monitor program, spawning 4 child workers and actively tracking their status. We observe that fast workers (0, 1, 3) exit cleanly, while unresponsive Worker 2 is detected after a 5-second timeout and forcibly terminated via `SIGTERM`, leaving zero active or zombie processes.

---

### Command 3: Verifying Clean Process Table Removal
```bash
ps aux | grep process_monitor | grep -v grep
```
**Output:**
*(No matching processes found)*

**Explanation:**
This command queries the operating system's process table using `ps aux` and filters for any active or defunct entries matching `process_monitor`. The empty output confirms that all worker processes were completely reaped and no zombie processes remain in the system kernel table.

---

## Technical Explanation: Process Creation, Waiting & Signal Handling

### 1. Process Creation with `fork()`
When the web server calls `fork()`, the kernel creates an exact duplicate child process with a unique Process ID (PID). 
- In the **child process**, `fork()` returns `0`, allowing it to branch into worker routines (`worker_behavior()`) to handle client requests independently.
- In the **parent process**, `fork()` returns the child's positive PID, enabling the master monitor to track worker PIDs in a monitoring table (`workers[]`).

### 2. Zombie Process Prevention via Asynchronous `SIGCHLD` & `waitpid()`
When a child process finishes execution, it does not immediately vanish from kernel memory; it becomes a **Zombie (defunct)** process holding its exit status until its parent reads it. If a web server forks thousands of workers without reaping them, the kernel process table becomes exhausted (`out of PIDs`).

**Solution**:
- We register a signal handler for `SIGCHLD` using `sigaction()`. Whenever any child process exits, the kernel sends `SIGCHLD` to the master process.
- Inside `sigchld_handler()`, we invoke `waitpid(-1, &status, WNOHANG)`.
  - `-1` instructs `waitpid` to reap *any* terminated child.
  - `WNOHANG` ensures the handler returns immediately if no child has exited, preventing the main server loop from blocking.
  - A `while` loop reaps multiple children if several terminate simultaneously.

### 3. Unresponsive Process Termination using Signals (`kill()`)
When a child process enters an infinite loop, resource deadlock, or third-party library hang:
1. The monitor loop calculates `difftime(current_time, start_time)`.
2. If `elapsed >= TIMEOUT_SECONDS`, the monitor sends a graceful termination request via `kill(pid, SIGTERM)`. `SIGTERM` (Signal 15) allows the child to run cleanup handlers.
3. If the process remains unresponsive after a brief grace period, the monitor issues `kill(pid, SIGKILL)`. `SIGKILL` (Signal 9) cannot be caught or ignored, forcing immediate kernel termination of the hung process.

---

## Execution Screenshot
![Question 2 Terminal Screenshot](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_2/screenshot_2.png)
