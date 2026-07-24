/*
 * ==============================================================================
 * File: employee_db.c
 * Purpose: Secure Binary Employee Database Utility using Linux System Calls
 * System Calls Used: open(), read(), write(), lseek(), close()
 * Description: Implements direct low-level I/O operations without standard C I/O
 *              buffers, demonstrating record creation, direct random-access seeking,
 *              in-place modification, and binary data inspection.
 * ==============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define DB_FILE "employee_records.dat"

typedef struct {
    int emp_id;
    char name[50];
    char department[30];
    double salary;
} Employee;

// Function to print a single employee struct
void print_employee(const Employee *emp, int record_num) {
    printf("  Record #%d | ID: %d | Name: %-18s | Dept: %-12s | Salary: $%.2f\n",
           record_num, emp->emp_id, emp->name, emp->department, emp->salary);
}

// 1. Create database file and populate initial records using open() & write()
int init_database(const char *filename) {
    // Open file with flags: Create if missing, Read/Write mode, Truncate existing
    // Permissions set to 0644 (rw-r--r--)
    int fd = open(filename, O_CREAT | O_RDWR | O_TRUNC, 0644);
    if (fd < 0) {
        perror("[ERROR] Failed to create database file using open()");
        return -1;
    }

    Employee initial_records[] = {
        {101, "Alice Smith",    "Engineering", 85000.00},
        {102, "Bob Jones",      "Finance",     72000.00},
        {103, "Charlie Brown",  "HR",          64000.00},
        {104, "Diana Prince",   "Security",    95000.00},
        {105, "Edward Elric",   "Research",    88000.00}
    };

    int count = sizeof(initial_records) / sizeof(Employee);
    ssize_t bytes_written = write(fd, initial_records, sizeof(initial_records));
    if (bytes_written != (ssize_t)sizeof(initial_records)) {
        perror("[ERROR] Failed to write initial records using write()");
        close(fd);
        return -1;
    }

    printf("[SUCCESS] Database '%s' created via open(). Written %d records (%zd bytes) via write().\n",
           filename, count, bytes_written);
    return fd;
}

// 2. Display all employee records sequentially using lseek() & read()
void display_all_employees(int fd) {
    // Reset file offset to beginning (offset 0 from SEEK_SET)
    if (lseek(fd, 0, SEEK_SET) == (off_t)-1) {
        perror("[ERROR] lseek failed to rewind file");
        return;
    }

    printf("\n--------------------------------------------------------------------------------\n");
    printf("                      ALL EMPLOYEE RECORDS IN DATABASE                          \n");
    printf("--------------------------------------------------------------------------------\n");

    Employee emp;
    int record_idx = 0;
    ssize_t bytes_read;

    while ((bytes_read = read(fd, &emp, sizeof(Employee))) > 0) {
        if (bytes_read == sizeof(Employee)) {
            print_employee(&emp, record_idx++);
        }
    }
    printf("--------------------------------------------------------------------------------\n");
}

// 3. Random Access: Retrieve a specific record by index using lseek() & read()
int read_employee_by_index(int fd, int index, Employee *out_emp) {
    off_t offset = (off_t)(index * sizeof(Employee));

    // Move file pointer directly to target record position
    if (lseek(fd, offset, SEEK_SET) == (off_t)-1) {
        perror("[ERROR] lseek failed to position pointer");
        return -1;
    }

    ssize_t bytes_read = read(fd, out_emp, sizeof(Employee));
    if (bytes_read != sizeof(Employee)) {
        printf("[ERROR] Failed to read complete record at index %d.\n", index);
        return -1;
    }

    return 0;
}

// 4. Update specific record in-place without rewriting the whole file using lseek() & write()
int update_employee_salary(int fd, int emp_id, double new_salary) {
    if (lseek(fd, 0, SEEK_SET) == (off_t)-1) {
        perror("[ERROR] lseek rewind failed");
        return -1;
    }

    Employee emp;
    off_t current_pos = 0;
    ssize_t bytes_read;

    while ((bytes_read = read(fd, &emp, sizeof(Employee))) > 0) {
        if (emp.emp_id == emp_id) {
            printf("\n[UPDATE] Found Employee ID %d (%s). Current Salary: $%.2f\n",
                   emp.emp_id, emp.name, emp.salary);

            // Reposition offset back to start of this specific record
            if (lseek(fd, current_pos, SEEK_SET) == (off_t)-1) {
                perror("[ERROR] lseek repositioning failed");
                return -1;
            }

            // Update salary field
            emp.salary = new_salary;

            // Overwrite ONLY this record in-place
            ssize_t bytes_written = write(fd, &emp, sizeof(Employee));
            if (bytes_written != sizeof(Employee)) {
                perror("[ERROR] Failed to update record in-place via write()");
                return -1;
            }

            printf("[UPDATE] [SUCCESS] Updated ID %d salary to $%.2f in-place (%zd bytes written).\n",
                   emp_id, new_salary, bytes_written);
            return 0;
        }
        current_pos += sizeof(Employee);
    }

    printf("[ERROR] Employee ID %d not found in database.\n", emp_id);
    return -1;
}

int main() {
    printf("======================================================================\n");
    printf("    SECURE FILE-PROCESSING UTILITY VIA LINUX SYSTEM CALLS            \n");
    printf("======================================================================\n");

    // Step 1: Open/Create file and populate initial records
    int fd = init_database(DB_FILE);
    if (fd < 0) exit(EXIT_FAILURE);

    // Step 2: Display full database
    display_all_employees(fd);

    // Step 3: Random access read of record index 3 (Diana Prince)
    printf("\n[RANDOM ACCESS] Direct lookup for record index 3 (4th employee)...\n");
    Employee emp_target;
    if (read_employee_by_index(fd, 3, &emp_target) == 0) {
        printf("  Retrieved via lseek(fd, 3 * sizeof(Employee), SEEK_SET):\n");
        print_employee(&emp_target, 3);
    }

    // Step 4: In-Place Update: Update Bob Jones (ID 102) salary from $72,000 to $81,500
    update_employee_salary(fd, 102, 81500.00);

    // Step 5: Verify updated record via random access lookup at index 1
    printf("\n[VERIFICATION] Direct read of record index 1 after in-place update...\n");
    if (read_employee_by_index(fd, 1, &emp_target) == 0) {
        print_employee(&emp_target, 1);
    }

    // Step 6: Display entire updated database
    display_all_employees(fd);

    // Step 7: Close file descriptor using close()
    if (close(fd) == 0) {
        printf("\n[CLEANUP] File descriptor %d closed successfully via close().\n", fd);
    } else {
        perror("[ERROR] close() failed");
    }

    printf("======================================================================\n");
    return 0;
}
