# Custom Reverse Shell C2 Agent And Defender11 Bypass Framework Written With C/C++/Python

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

Below is a demonstration of the C2 Agent running on a fully updated **Windows 11 Home** host with **Real-Time Protection**, **Tamper Protection**, and the **Firewall** enabled. The agent connects back to Kali, spawns an interactive shell, and runs custom modules.

<img width="1967" height="837" alt="Screenshot 2026-12-13 200502" src="https://github.com/user-attachments/assets/a8241b4e-f68e-45c4-a61e-8a43475814a5" />

---

## 🏗️ Architecture

1. **The Agent (C++ Payload):**
   - Built directly against the Windows API (`winsock2`, `windows.h`, `gdi32`, `urlmon`, `user32`, `advapi32`).
   - Establishes a raw TCP connection back to the operator and provides a stateful shell with custom post-exploitation modules.
   - Paired with a binary-safe Python listener (`listener.py`) that supports `FILE_START` transfers for exfiltrated files.

2. **The Evader (C Loader : Stage 2):**
   - Handles AMSI patching, XOR decryption (`0xB5`), and process injection into `explorer.exe` via `VirtualAllocEx` + `WriteProcessMemory` + `CreateRemoteThread`.
   - Converts the agent to raw shellcode via Donut for memory-only execution.

---

## 🚀 Current Features

- [x] **Interactive Reverse Shell:** Raw TCP connection with dynamic directory prompt (`C:\...>`).
- [x] **Stateful Navigation:** Manually handles `cd` via `SetCurrentDirectoryA()`.
- [x] **`sysinfo`:** Hostname, Username, Domain, OS build (`RtlGetVersion` for Win10/11 detection), Admin status.
- [x] **`persist`:** Copies `client.exe` to the Windows Startup folder.
- [x] **`rg_persist`:** Adds a Registry Run key (`HKCU\Software\Microsoft\Windows\CurrentVersion\Run`) for persistence.
- [x] **`popup <msg>`:** Displays a MessageBox on the victim screen.
- [x] **`popflood <msg> <count>`:** Multi-threaded popup flood across randomized screen coordinates.
- [x] **`download <url> <dest>`:** Downloads a remote file via `URLDownloadToFileA`.
- [x] **`screenshot [path]`:** Full-screen capture via GDI (`BitBlt` / `GetDIBits`), 24-bit BMP, streamed back over the socket.
- [x] **`getclipboard`:** Reads and exfiltrates current clipboard text via `OpenClipboard` / `GetClipboardData`.
- [x] **`kill <pid>`:** Terminates a process with `OpenProcess` / `TerminateProcess` and full error handling (`5` / `87`).
- [x] **`wifi`:** Enumerates saved Wi-Fi profiles and extracts plaintext PSKs (`netsh wlan show profile name="..." key=clear`), formatted as a table.
- [x] **`histenum`:** Scans PowerShell `PSReadLine` history for sensitive keywords (passwords, tokens, API keys, ssh, env, etc.) and sends the matched lines back.
- [x] **`show cmd`:** Re-displays the command panel via a single `returnCommandPannel()` source.
- [x] **`exit`:** Gracefully closes the socket and exits.
- [x] **Color-Coded C2 Banner & Custom Listener:** ANSI panel, binary-safe `FILE_START` exfil.

---

## 🛠️ Quick Start

### 1. Clone
```bash
git clone https://github.com/narkisiuria/Custom-Rshell-C2-Defender11-Bypass-Agent-Framework.git
cd Custom-Rshell-C2-Defender11-Bypass-Agent-Framework
```

### 2. Compile the Agent (Windows)
```powershell
g++ client.cpp -o client.exe -lws2_32 -lurlmon -lgdi32 -luser32 -ladvapi32 -static
```

Required libraries:

-lws2_32 — Winsock networking

-lurlmon — URLDownloadToFileA (download)

-lgdi32 — GDI (screenshot)

-luser32 — clipboard, MessageBox (getclipboard, popup)

-ladvapi32 — Registry APIs (rg_persist)

-static — standalone executable

-lwinmm — needed for record library 

-lshell32 — needed for shellexec calls

### 3. Start the Listener (Kali)
Use listener.py instead of raw nc so binary transfers (screenshots) don't corrupt the terminal:

```bash
python3 listener.py
```

4. Run the Agent (Windows)
```powershell
.\client.exe
```

See INSTRUCTIONS.md for full setup, command reference, and argument examples.

## 🗺️ Roadmap
□ lockkeys: Global keyboard hook (WH_KEYBOARD_LL) blocking all keys incl. Alt+F4.
□ creds / filesystem grep: Targeted credential hunting (.env, web.config, etc.).
□ Live screen / webcam stream.
□ Weaponized Pipeline Evasion: Replace Donut stub / CreateRemoteThread with Early Bird APC or direct syscalls to bypass behavioral detection.

## ⚠️ Disclaimer
This project is for educational, research, and authorized testing purposes only. All testing is performed in an isolated lab environment. Do not use against systems you do not own or have explicit written permission to test.
