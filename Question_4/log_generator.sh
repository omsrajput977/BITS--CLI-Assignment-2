#!/bin/bash
# ==============================================================================
# Script Name: log_generator.sh
# Purpose: Simulates real-time application log generation by periodically
#          appending INFO, WARN, DEBUG, and ERROR entries to server.log.
# ==============================================================================

LOG_FILE="server.log"

echo "[INIT] Log Generator started. Writing entries to $LOG_FILE..."

# Clear previous server log
> "$LOG_FILE"

messages=(
    "INFO [Auth] User alice_23 logged in successfully."
    "DEBUG [DB] Connection pool initialized with 10 active sockets."
    "ERROR [Payment] Credit card gateway timeout for transaction #84920."
    "INFO [HTTP] GET /api/v1/products - 200 OK (14ms)"
    "WARN [Disk] Disk space usage on /var/log exceeded 82% threshold."
    "ERROR [Database] Failed to acquire row lock on table 'orders' (Deadlock detected)."
    "INFO [Auth] User bob_admin updated security profile."
    "ERROR [System] Memory allocation failure in worker thread #4 (OOM)."
    "DEBUG [Cache] Cache hit ratio: 94.2% on Redis cluster."
    "ERROR [API] 500 Internal Server Error - NullPointerException in OrderController.java:142"
)

for msg in "${messages[@]}"; do
    timestamp=$(date '+%Y-%m-%d %H:%M:%S')
    echo "[$timestamp] $msg" >> "$LOG_FILE"
    sleep 0.5
done

echo "[COMPLETED] Log generation finished."
