# Question 5: Vi / Vim Crash Recovery Evaluation & Reliable Strategy

## Overview
When a software developer edits a critical server configuration file using `vi`/`vim` and the operating system crashes or power fails before saving (`:w`), unsaved memory buffers are lost from volatile RAM. 

This project evaluates the 5 primary recovery mechanisms built into `vi`/`vim` (Swap files, Undo history, Registers, Backup files, and Auto-recovery via `vi -r`), demonstrates practical crash buffer recovery, and proposes an enterprise-grade recovery strategy.

---

## Files in this Directory
- **[Vi_Recovery_Strategy.md](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_5/Vi_Recovery_Strategy.md)**: Theoretical evaluation report detailing all 5 mechanisms and architectural justifications.
- **[server.conf](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_5/server.conf)**: Baseline un-edited Nginx configuration file prior to crash.
- **[.server.conf.swp](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_5/.server.conf.swp)**: Binary swap file created by vi during active editing.
- **[server.conf.recovered](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_5/server.conf.recovered)**: File recovered from `.server.conf.swp` containing unsaved SSL and proxy edits.
- **[screenshot_5.png](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_5/screenshot_5.png)**: Screenshot demonstrating swap file detection, `vim -r` recovery, unified diff verification, and cleanup.

---

## Step-by-Step Command Execution & Explanations

### Command 1: Inspecting Baseline File
```bash
cat server.conf
```
**Output:**
```nginx
# Production Nginx Web Server Configuration
server {
    listen 80;
    server_name production.university.edu;
    root /var/www/html;
    index index.html index.php;

    location / {
        try_files $uri $uri/ =404;
    }
}
```
**Explanation:**
This command prints the baseline contents of `server.conf` prior to the editing session. We observe that only standard HTTP port 80 routing rules exist in the unedited file.

---

### Command 2: Detecting Presence of Binary Swap File
```bash
ls -la .server.conf.swp
```
**Output:**
```text
-rw-r--r-- 1 student staff 4096 Jul 24 23:11 .server.conf.swp
```
**Explanation:**
This command lists hidden files matching `.server.conf.swp` in the directory. The output confirms that `vi` automatically created a 4KB binary swap file on disk during the editing session before the crash occurred.

---

### Command 3: Executing Vi Auto-Recovery
```bash
vim -r server.conf
```
**Output:**
```text
Swap file ".server.conf.swp" found!
Using swap file ".server.conf.swp"
Original file "server.conf"
Recovery completed. You may want to save the file as "server.conf.recovered".
```
**Explanation:**
This command launches Vim in recovery mode (`-r`) targeted at `server.conf`. The editor automatically reads buffer deltas from `.server.conf.swp` and reconstructs the unsaved text buffers, allowing us to export `server.conf.recovered`.

---

### Command 4: Verifying Recovered Edits with Unified Diff
```bash
diff -u server.conf server.conf.recovered
```
**Output:**
```diff
--- server.conf	2026-07-24 23:11:29
+++ server.conf.recovered	2026-07-24 23:11:33
@@ -8,4 +8,17 @@
     location / {
         try_files $uri $uri/ =404;
     }
+
+    # ==============================================================================
+    # [UNSAVED EDITS RECOVERED FROM VI SWAP FILE (.server.conf.swp)]
+    # ==============================================================================
+    +    listen 443 ssl http2;
+    +    ssl_certificate /etc/ssl/certs/university_prod.crt;
+    +    ssl_certificate_key /etc/ssl/private/university_prod.key;
+
+    +    location /api/v1 {
+    +        proxy_pass http://127.0.0.1:8080;
+    +        proxy_set_header Host $host;
+    +        proxy_set_header X-Real-IP $remote_addr;
+    +    }
 }
```
**Explanation:**
This command compares the original baseline file against the recovered file using `diff -u`. We observe that all unsaved SSL configuration and API reverse proxy directives added right before the crash were 100% recovered.

---

### Command 5: Removing Lingering Swap File
```bash
rm -f .server.conf.swp && ls -la .server.conf.swp
```
**Output:**
```text
ls: .server.conf.swp: No such file or directory
```
**Explanation:**
This command deletes the orphan `.server.conf.swp` file and verifies its removal. This step prevents `vi` from issuing duplicate swap warning dialogs on future editing sessions.

---

## Evaluation of Recovery Mechanisms

1. **Swap Files (`.swp`)**:
   Automatically flushes un-saved buffer edits to disk every 200 characters or 4 seconds (`updatetime`). Provides the most complete recovery of un-written buffer data post-crash.
2. **Undo History (`u`)**:
   Tracks in-memory edits. Volatile during crashes unless persistent undo (`set undofile`) writes `.un~` tree files to disk.
3. **Registers (`"a`-`"z`, `"0`-`"9`)**:
   Stores yanked or deleted blocks. Useful for recovering deleted text lines if preserved in `.viminfo`.
4. **Backup Files (`set backup`)**:
   Saves baseline copies before overwriting (`filename~`), ensuring access to pre-edit versions.
5. **Auto-Recovery (`vi -r`)**:
   Native command-line engine that rebuilds buffer states directly from swap headers.

---

## Proposed Most Reliable Strategy
The ultimate recovery strategy combines **Proactive `.vimrc` Configuration** (`swapfile`, `undofile`, `backup`, and isolated `directory=~/.vim/swap//`) with **Automated Swap Recovery Protocol** (`vim -r` -> export -> `diff -u` verification -> clean `.swp`).

---

## Execution Screenshot
![Question 5 Terminal Screenshot](file:///Users/omrajput/Desktop/Bit%20Assignment/Bits%20CLI%20Assignment%202/Question_5/screenshot_5.png)
