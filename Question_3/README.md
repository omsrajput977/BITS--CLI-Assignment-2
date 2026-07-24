# Question 3: Secure File-Processing Utility using Low-Level Linux System Calls

## Overview
High-security utilities and high-performance database engines avoid high-level standard C library functions (`fopen`, `fprintf`, `fscanf`, `fread`) due to hidden memory buffers, lack of fine-grained file permission control, and inefficient file pointer rewinding.

This project implements a C binary database manager (`employee_db.c`) using raw Linux kernel system calls:
- `open()`: Creates and opens files with strict bitwise octal mode flags (`0644`).
- `write()`: Directly transfers byte buffers from process memory to disk blocks.
- `lseek()`: Positions the kernel file offset to precise byte positions for zero-copy random access and in-place updates.
- `read()`: Fetches binary data structures directly into process memory without string conversions.
- `close()`: Flushes pending kernel buffers and releases the file descriptor slot.

---

## Files in this Directory
- **[employee_db.c](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_3/employee_db.c)**: Source code implementing low-level file operations and binary record management.
- **[employee_db](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_3/employee_db)**: Compiled binary executable program.
- **[employee_records.dat](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_3/employee_records.dat)**: Binary file storing structured employee records.
- **[screenshot_3.png](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_3/screenshot_3.png)**: Visual screenshot of compilation, binary execution, in-place record modification, and hex dump inspection.

---

## Step-by-Step Command Execution & Explanations

### Command 1: Compiling the C Utility
```bash
gcc -Wall -Wextra employee_db.c -o employee_db
```
**Output:**
*(Compilation clean with 0 errors and 0 warnings)*

**Explanation:**
This command compiles `employee_db.c` using GCC with complete warning diagnostics enabled. We observe that the program compiles cleanly into the `employee_db` binary without any warnings or type mismatches.

---

### Command 2: Running the Binary Record Database
```bash
./employee_db
```
**Output:**
```text
======================================================================
    SECURE FILE-PROCESSING UTILITY VIA LINUX SYSTEM CALLS            
======================================================================
[SUCCESS] Database 'employee_records.dat' created via open(). Written 5 records (480 bytes) via write().

--------------------------------------------------------------------------------
                      ALL EMPLOYEE RECORDS IN DATABASE                          
--------------------------------------------------------------------------------
  Record #0 | ID: 101 | Name: Alice Smith        | Dept: Engineering  | Salary: $85000.00
  Record #1 | ID: 102 | Name: Bob Jones          | Dept: Finance      | Salary: $72000.00
  Record #2 | ID: 103 | Name: Charlie Brown      | Dept: HR           | Salary: $64000.00
  Record #3 | ID: 104 | Name: Diana Prince       | Dept: Security     | Salary: $95000.00
  Record #4 | ID: 105 | Name: Edward Elric       | Dept: Research     | Salary: $88000.00
--------------------------------------------------------------------------------

[RANDOM ACCESS] Direct lookup for record index 3 (4th employee)...
  Retrieved via lseek(fd, 3 * sizeof(Employee), SEEK_SET):
  Record #3 | ID: 104 | Name: Diana Prince       | Dept: Security     | Salary: $95000.00

[UPDATE] Found Employee ID 102 (Bob Jones). Current Salary: $72000.00
[UPDATE] [SUCCESS] Updated ID 102 salary to $81500.00 in-place (96 bytes written).

[VERIFICATION] Direct read of record index 1 after in-place update...
  Record #1 | ID: 102 | Name: Bob Jones          | Dept: Finance      | Salary: $81500.00

--------------------------------------------------------------------------------
                      ALL EMPLOYEE RECORDS IN DATABASE                          
--------------------------------------------------------------------------------
  Record #0 | ID: 101 | Name: Alice Smith        | Dept: Engineering  | Salary: $85000.00
  Record #1 | ID: 102 | Name: Bob Jones          | Dept: Finance      | Salary: $81500.00
  Record #2 | ID: 103 | Name: Charlie Brown      | Dept: HR           | Salary: $64000.00
  Record #3 | ID: 104 | Name: Diana Prince       | Dept: Security     | Salary: $95000.00
  Record #4 | ID: 105 | Name: Edward Elric       | Dept: Research     | Salary: $88000.00
--------------------------------------------------------------------------------

[CLEANUP] File descriptor 3 closed successfully via close().
======================================================================
```
**Explanation:**
This command executes `employee_db`, creating `employee_records.dat` with 5 struct records, jumping directly to index 3 via `lseek()`, updating Bob Jones's salary in-place without rewriting other records, and closing file descriptor 3 cleanly.

---

### Command 3: Hex Dump Binary Data Inspection
```bash
hexdump -C employee_records.dat | head -n 12
```
**Output:**
```text
00000000  65 00 00 00 41 6c 69 63  65 20 53 6d 69 74 68 00  |e...Alice Smith.|
00000010  00 00 00 00 00 00 00 00  00 00 00 00 00 00 00 00  |................|
*
00000030  00 00 00 00 00 00 45 6e  67 69 6e 65 65 72 69 6e  |......Engineerin|
00000040  67 00 00 00 00 00 00 00  00 00 00 00 00 00 00 00  |g...............|
00000050  00 00 00 00 00 00 00 00  00 00 00 00 80 c0 f4 40  |...............@|
00000060  66 00 00 00 42 6f 62 20  4a 6f 6e 65 73 00 00 00  |f...Bob Jones...|
00000070  00 00 00 00 00 00 00 00  00 00 00 00 00 00 00 00  |................|
*
00000090  00 00 00 00 00 00 46 69  6e 61 6e 63 65 00 00 00  |......Finance...|
000000a0  00 00 00 00 00 00 00 00  00 00 00 00 00 00 00 00  |................|
000000b0  00 00 00 00 00 00 00 00  00 00 00 00 c0 e5 f3 40  |...............@|
```
**Explanation:**
This command prints the raw binary byte layout of `employee_records.dat` in hexadecimal format. We observe that fixed-size 96-byte `Employee` structs (containing integer IDs, string arrays, and double-precision IEEE 754 floating point numbers) are stored sequentially in raw binary format.

---

## Technical Analysis: Role of System Calls in Secure File Processing

### 1. `open()`
- **Security & Mode Control**: Unlike `fopen()` which relies on high-level mode strings (`"w+"`, `"rb"`), `open()` accepts direct bitwise flags (`O_CREAT | O_RDWR | O_TRUNC`) and explicit file permission bitmasks (`0644`).
- **File Descriptors**: Returns an integer file descriptor (`fd`), which indexes directly into the process's file descriptor table inside the kernel, bypassing user-space I/O stream buffers.

### 2. `write()`
- **Direct Byte Transfer**: Writes raw byte chunks directly from process user-space memory to kernel page cache.
- **Atomicity & Accuracy**: Avoids string formatting overhead (`fprintf`), preventing memory leakage and binary corruption.

### 3. `lseek()`
- **Random Access Efficiency**: Moves the kernel file offset without reading or writing data.
- **Formula**: `lseek(fd, index * sizeof(Employee), SEEK_SET)`.
- **In-Place Mutation**: Enables seeking directly to record #1 and executing `write()` to overwrite *only* that record, achieving $O(1)$ updates without rewriting the entire file.

### 4. `read()`
- **Direct Buffer Population**: Populates `Employee` struct memory buffers directly from disk blocks, ensuring maximum performance and zero memory copying overhead.

### 5. `close()`
- **Resource Cleanup**: Immediately flushes unwritten kernel pages, releases disk file locks, and frees the file descriptor integer for reuse.

---

## Execution Screenshot
![Question 3 Terminal Screenshot](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_3/screenshot_3.png)
