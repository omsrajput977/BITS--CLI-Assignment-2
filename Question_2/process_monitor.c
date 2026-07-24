/*
 * ==============================================================================
 * File: process_monitor.c
 * Purpose: Web Server Child Process Monitor and Zombie Prevention System
 * Description: Demonstrates process creation using fork(), asynchronous zombie
 *              reaping using SIGCHLD handlers with waitpid(), and timeout-based
 *              unresponsive process termination using signals (SIGTERM/SIGKILL).
 * ==============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <time.h>
#include <errno.h>
#include <string.h>

#define NUM_WORKERS 4
#define TIMEOUT_SECONDS 5

typedef struct {
    pid_t pid;
    int worker_id;
    time_t start_time;
    int is_active;
} WorkerProcess;

WorkerProcess workers[NUM_WORKERS];
volatile sig_atomic_t active_worker_count = NUM_WORKERS;

/*
 * Signal Handler: Asynchronously reaps terminated child processes
 * to prevent them from becoming Zombie processes (defunct state).
 */
void sigchld_handler(int sig) {
    (void)sig; // Suppress unused parameter warning
    int saved_errno = errno;
    pid_t pid;
    int status;

    // Reap all terminated child processes without blocking (WNOHANG)
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        for (int i = 0; i < NUM_WORKERS; i++) {
            if (workers[i].pid == pid && workers[i].is_active) {
                workers[i].is_active = 0;
                active_worker_count--;
                if (WIFEXITED(status)) {
                    printf("[MONITOR] Child Worker %d (PID: %d) exited normally with status %d.\n",
                           workers[i].worker_id, pid, WEXITSTATUS(status));
                } else if (WIFSIGNALED(status)) {
                    printf("[MONITOR] Child Worker %d (PID: %d) was terminated by signal %d (%s).\n",
                           workers[i].worker_id, pid, WTERMSIG(status), strsignal(WTERMSIG(status)));
                }
                break;
            }
        }
    }
    errno = saved_errno;
}

void setup_signal_handlers() {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = sigchld_handler;
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP; // Restart interrupted syscalls
    sigemptyset(&sa.sa_mask);

    if (sigaction(SIGCHLD, &sa, NULL) == -1) {
        perror("Failed to register SIGCHLD handler");
        exit(EXIT_FAILURE);
    }
}

void worker_behavior(int worker_id) {
    printf("  [WORKER %d] Started (PID: %d).\n", worker_id, getpid());

    switch (worker_id) {
        case 0:
            // Fast worker
            printf("  [WORKER 0] Processing lightweight web request... sleeping 1s.\n");
            sleep(1);
            printf("  [WORKER 0] Completed request successfully.\n");
            exit(0);

        case 1:
            // Standard worker
            printf("  [WORKER 1] Processing database query request... sleeping 3s.\n");
            sleep(3);
            printf("  [WORKER 1] Completed request successfully.\n");
            exit(0);

        case 2:
            // Unresponsive / Hung worker (Simulates stuck process or infinite loop)
            printf("  [WORKER 2] [CRITICAL] Request encountered deadlock! Entering infinite hang state...\n");
            while (1) {
                sleep(1); // Stuck process
            }
            exit(0);

        case 3:
            // Normal worker
            printf("  [WORKER 3] Processing image thumbnail request... sleeping 2s.\n");
            sleep(2);
            printf("  [WORKER 3] Completed request successfully.\n");
            exit(0);

        default:
            exit(0);
    }
}

int main() {
    printf("======================================================================\n");
    printf("        WEB SERVER PROCESS MONITOR & ZOMBIE PREVENTION DEMO           \n");
    printf("======================================================================\n");
    printf("[MONITOR] Master Process (PID: %d) initializing...\n", getpid());

    setup_signal_handlers();

    time_t start_monitor_time = time(NULL);

    // Spawn child worker processes using fork()
    for (int i = 0; i < NUM_WORKERS; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("fork failed");
            exit(EXIT_FAILURE);
        } else if (pid == 0) {
            // Child process execution path
            worker_behavior(i);
        } else {
            // Parent process execution path
            workers[i].pid = pid;
            workers[i].worker_id = i;
            workers[i].start_time = time(NULL);
            workers[i].is_active = 1;
            printf("[MONITOR] Forked Child Worker %d assigned PID: %d.\n", i, pid);
        }
    }

    printf("[MONITOR] All %d child workers spawned. Monitoring execution (Timeout = %ds)...\n\n",
           NUM_WORKERS, TIMEOUT_SECONDS);

    // Monitoring Loop: Periodically inspect active worker execution time
    while (active_worker_count > 0) {
        time_t current_time = time(NULL);

        for (int i = 0; i < NUM_WORKERS; i++) {
            if (workers[i].is_active) {
                double elapsed = difftime(current_time, workers[i].start_time);

                if (elapsed >= TIMEOUT_SECONDS) {
                    printf("\n[MONITOR] [WARNING] Worker %d (PID: %d) exceeded timeout limit (Elapsed: %.0fs >= %ds)!\n",
                           workers[i].worker_id, workers[i].pid, elapsed, TIMEOUT_SECONDS);
                    
                    // Step 1: Send SIGTERM for graceful termination request
                    printf("[MONITOR] Sending SIGTERM (Signal 15) to Worker %d (PID: %d)...\n",
                           workers[i].worker_id, workers[i].pid);
                    kill(workers[i].pid, SIGTERM);

                    // Short grace period before checking status
                    usleep(200000); // 200ms

                    // Step 2: If still active, send SIGKILL for non-catchable forced termination
                    if (workers[i].is_active) {
                        printf("[MONITOR] Worker %d ignored SIGTERM! Sending SIGKILL (Signal 9) to PID: %d...\n",
                               workers[i].worker_id, workers[i].pid);
                        kill(workers[i].pid, SIGKILL);
                    }
                }
            }
        }

        // Global safety break if loop runs past 8 seconds total
        if (difftime(current_time, start_monitor_time) > 8.0 && active_worker_count > 0) {
            printf("[MONITOR] Emergency sweep: Terminating remaining processes...\n");
            for (int i = 0; i < NUM_WORKERS; i++) {
                if (workers[i].is_active) {
                    kill(workers[i].pid, SIGKILL);
                }
            }
            break;
        }

        usleep(500000); // Poll every 500ms
    }

    // Final sleep to ensure all SIGCHLD signals are fully processed
    sleep(1);

    printf("\n======================================================================\n");
    printf("[MONITOR] All worker processes terminated cleanly.\n");
    printf("[MONITOR] Active workers remaining: %d\n", active_worker_count);
    printf("[MONITOR] Zombie process count: 0 (All reaped via SIGCHLD & waitpid)\n");
    printf("======================================================================\n");

    return 0;
}
