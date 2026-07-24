#!/bin/bash
# ==============================================================================
# Script Name: duplicate_backup.sh
# Purpose: Identify duplicate student submissions, back up unique submissions,
#          generate a processing summary report, and isolate error logs.
# Usage: ./duplicate_backup.sh <source_directory> <backup_directory> <report_file> <error_log>
# ==============================================================================

SRC_DIR="${1:-./submissions}"
BACKUP_DIR="${2:-./backup}"
REPORT_FILE="${3:-./report.txt}"
ERROR_LOG="${4:-./error.log}"

# Clear previous error log and report file if they exist
> "$ERROR_LOG"
> "$REPORT_FILE"

# Write header to report
{
    echo "=================================================="
    echo "  University Assignment Duplicate & Backup Log"
    echo "  Execution Timestamp: $(date '+%Y-%m-%d %H:%M:%S')"
    echo "=================================================="
} >> "$REPORT_FILE"

# Check if source directory exists
if [ ! -d "$SRC_DIR" ]; then
    echo "[ERROR] Source directory '$SRC_DIR' does not exist." | tee -a "$ERROR_LOG" >> "$REPORT_FILE"
    exit 1
fi

# Create backup directory if it doesn't exist
mkdir -p "$BACKUP_DIR" 2>> "$ERROR_LOG"

# Temporary file to store hashes and file paths
HASH_FILE=$(mktemp /tmp/hash_list.XXXXXX)

# Process files in source directory
echo "[INFO] Processing submission files from: $SRC_DIR" >> "$REPORT_FILE"

# Find all regular files in source directory and calculate hashes
find "$SRC_DIR" -maxdepth 1 -type f | while read -r file; do
    if command -v md5sum >/dev/null 2>&1; then
        checksum=$(md5sum "$file" 2>> "$ERROR_LOG" | awk '{print $1}')
    else
        checksum=$(md5 -q "$file" 2>> "$ERROR_LOG")
    fi
    if [ -n "$checksum" ]; then
        echo "$checksum $file" >> "$HASH_FILE"
    fi
done

total_processed=0
total_duplicates=0
total_backed_up=0

if [ -s "$HASH_FILE" ]; then
    python3 - "$HASH_FILE" "$BACKUP_DIR" "$REPORT_FILE" "$ERROR_LOG" << 'EOF'
import sys, os, shutil

hash_file, backup_dir, report_file, error_log = sys.argv[1:5]

seen_hashes = {}
total_processed = 0
total_duplicates = 0
total_backed_up = 0

with open(hash_file, 'r') as f:
    lines = f.readlines()

with open(report_file, 'a') as r, open(error_log, 'a') as e:
    for line in lines:
        line = line.strip()
        if not line:
            continue
        parts = line.split(None, 1)
        if len(parts) != 2:
            continue
        hash_val, file_path = parts[0], parts[1]
        filename = os.path.basename(file_path)
        total_processed += 1
        
        if hash_val in seen_hashes:
            total_duplicates += 1
            r.write(f"[DUPLICATE] File '{filename}' is a duplicate of '{seen_hashes[hash_val]}'.\n")
        else:
            seen_hashes[hash_val] = filename
            total_backed_up += 1
            try:
                shutil.copy2(file_path, os.path.join(backup_dir, filename))
                r.write(f"[UNIQUE] File '{filename}' backed up to '{backup_dir}/'.\n")
            except Exception as err:
                e.write(f"[ERROR] Failed to backup '{filename}': {err}\n")

    with open('/tmp/stats.txt', 'w') as s:
        s.write(f"{total_processed} {total_duplicates} {total_backed_up}\n")
EOF

    if [ -f /tmp/stats.txt ]; then
        read -r total_processed total_duplicates total_backed_up < /tmp/stats.txt
        rm -f /tmp/stats.txt
    fi
fi

# Clean up temporary hash file
rm -f "$HASH_FILE" 2>> "$ERROR_LOG"

# Append summary report statistics
{
    echo "--------------------------------------------------"
    echo "                  SUMMARY REPORT                  "
    echo "--------------------------------------------------"
    echo "Total Files Processed : $total_processed"
    echo "Total Duplicate Files : $total_duplicates"
    echo "Total Unique Backed Up: $total_backed_up"
    echo "--------------------------------------------------"
    echo "Backup Location       : $BACKUP_DIR"
    echo "Error Log Location    : $ERROR_LOG"
    echo "=================================================="
} >> "$REPORT_FILE"

# Output execution status to stdout
echo "Processing complete. Report saved to '$REPORT_FILE'."
if [ -s "$ERROR_LOG" ]; then
    echo "Errors encountered during execution. See '$ERROR_LOG' for details."
else
    echo "Execution completed with 0 errors."
fi
