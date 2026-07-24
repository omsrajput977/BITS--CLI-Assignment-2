#!/bin/bash
# ==============================================================================
# Script Name: log_monitor.sh
# Purpose: Real-time log monitoring pipeline extracting ERROR messages,
#          writing filtered logs to error_report.log, and suppressing noise.
# Command Pipeline: tail -F server.log 2>/dev/null | grep --line-buffered "ERROR" >> error_report.log
# ==============================================================================

LOG_FILE="${1:-server.log}"
REPORT_FILE="${2:-error_report.log}"

# Ensure output report file is clean
> "$REPORT_FILE"

echo "======================================================================"
echo "          REAL-TIME LOG MONITORING PIPELINE STARTED                   "
echo "======================================================================"
echo "[MONITOR] Watching log file : $LOG_FILE"
echo "[MONITOR] Extracting pattern: ERROR"
echo "[MONITOR] Saving report to   : $REPORT_FILE"
echo "======================================================================"

# Execute continuous non-blocking pipe monitoring
# - tail -f / -F: Continuously follows newly appended lines
# - 2> /dev/null: Suppresses stderr messages (e.g. file truncation/rotation warnings)
# - grep --line-buffered "ERROR": Extracts lines containing "ERROR" immediately without buffering delay
# - >> error_report.log: Appends matching lines to report file
tail -n +1 -F "$LOG_FILE" 2>/dev/null | grep --line-buffered "ERROR" >> "$REPORT_FILE"
