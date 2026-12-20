# Custom Reverse Shell C2 Agent And Defender11 Bypass Framework Written With C/C++

![C++](https://img.shields.io/badge/Language-C%2B%2B-blue)
![C](https://img.shields.io/badge/Language-C-lightgrey)
![Python](https://img.shields.io/badge/Language-Python-yellow)
![Platform](https://img.shields.io/badge/Platform-Windows%2011-red)
![Category](https://img.shields.io/badge/Category-Red%20Team%20%2F%20C2-critical)
![Status](https://img.shields.io/badge/Status-Active-brightgreen)

An end-to-end, custom Command & Control (C2) framework built from scratch. This repository combines a custom C++ post-exploitation agent with a C-based Windows 11 Defender Bypass loader pipeline.

The goal of this project is to understand the full malware lifecycle: from low-level Windows API usage and post-exploitation to AV evasion and memory injection.

---

## 📸 Proof of Concept

Below is a demonstration of the C2 Agent running on a fully updated **Windows 11 Home** host with **Real-Time Protection**, **Tamper Protection**, and the **Firewall** enabled. The agent connects back to Kali, spawns an interactive shell, and runs the custom `sysinfo` and `screenshot` modules.

<img width="1967" height="837" alt="Screenshot 2026-12-13 200502" src="https://github.com/user-attachments/assets/a8241b4e-f68e-45c4-a61e-8a43475814a5" />

---

## 🏗️ Architecture

The framework is split into two main components:

1. **The Agent (C++ Payload):**
   - A custom implant built directly against the Windows API (`winsock2`, `windows.h`, `gdi32`, `urlmon`, `user32`).
   - Establishes a raw TCP connection back to the operator and provides a stateful shell with custom post-exploitation modules.

2. **The Evader (C Loader — Stage 2):**
   - Handles AMSI patching, XOR decryption (`0xB5`), and process injection into `explorer.exe` via `VirtualAllocEx` + `WriteProcessMemory` + `CreateRemoteThread`.
   - Converts the agent to raw shellcode via Donut for memory-only execution.

---

## 🚀 Current Features

- [x] **Interactive Reverse Shell:** Raw TCP connection with dynamic directory prompt (`PS C:\...>`).
- [x] **Stateful Navigation:** Manually handles `cd` via `SetCurrentDirectoryA()`.
- [x] **`sysinfo`:** Hostname, Username, Domain (or `None`), OS build (`RtlGetVersion` for accurate Win10/Win11 detection), Admin status.
- [x] **`persist`:** Copies `client.exe` to the user's Windows Startup folder.
- [x] **`popup <msg>`:** Displays a MessageBox on the victim screen.
- [x] **`popflood <msg> <count>`:** Multi-threaded popup flood across randomized screen coordinates.
- [x] **`download <url> <dest>`:** Downloads a remote file to the target via `URLDownloadToFileA`.
- [x] **`screenshot [path]`:** Captures the full screen via GDI (`BitBlt` / `GetDIBits`), writes a 24-bit BMP, and streams it back to Kali.
- [x] **`getclipboard`:** Reads and exfiltrates current clipboard text via `OpenClipboard` / `GetClipboardData`.
- [x] **`kill <pid>`:** Terminates a target process with full `OpenProcess`/`TerminateProcess` error handling (`5` / `87`).
- [x] **`show cmd`:** Re-displays the command panel in-session.
- [x] **`exit`:** Gracefully closes the socket and exits.
- [x] **Color-Coded C2 Banner & Custom Listener:** `listener.py` supports both interactive text and binary `FILE_START` exfiltration.

---

## 🛠️ Quick Start

### 1. Clone
```bash
git clone https://github.com/narkisiuria/Custom-Rshell-C2-Defender11-Bypass-Agent-Framework.git
cd Custom-Rshell-C2-Defender11-Bypass-Agent-Framework
```

### 2. Compile the Agent (Windows)
```powershell
g++ agent/code/client.cpp -o agent/code/client.exe -lws2_32 -lurlmon -lgdi32 -luser32 -static
```

### 3. Start the Listener (Kali)
```bash
python3 listener.py
```

### 4. Run the Agent (Windows)
```powershell
.\client.exe
```

See INSTRUCTIONS.md for full setup, commands, and argument reference.

### 🗺️ Roadmap
□ upload <local> <remote>: Push files from Kali to target.
□ ps / Process Enumeration: List running processes with PIDs.
□ Keylogger / Live Screen Stream.
□ Weaponized Pipeline Evasion: Replace Donut stub / CreateRemoteThread with Early Bird APC or direct syscalls to bypass behavioral detection.

### ⚠️ Disclaimer
This project is for educational, research, and authorized testing purposes only. All testing is performed in an isolated lab environment. Do not use against systems you do not own or have explicit written permission to test.
