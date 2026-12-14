# Custom Reverse Shell C2 Agent And Defender11 Bypass Framework Written With C/C++

![C++](https://img.shields.io/badge/Language-C%2B%2B-blue)
![C](https://img.shields.io/badge/Language-C-lightgrey)
![Python](https://img.shields.io/badge/Language-Python-yellow)
![Platform](https://img.shields.io/badge/Platform-Windows%2011-red)
![Category](https://img.shields.io/badge/Category-Red%20Team%20%2F%20C2-critical)
![Status](https://img.shields.io/badge/Status-Active-brightgreen)

An end-to-end, custom Command & Control (C2) framework built from scratch. This repository combines a custom C++ C2 Agent with a C-based Windows 11 Defender Bypass loader.

The goal of this project is to understand the full malware lifecycle: from weaponization and AV evasion to post-exploitation and command execution.

## 📸 Proof of Concept

Below is a demonstration of the C2 Agent running on a fully updated **Windows 11 Home** host with **Real-Time Protection**, **Tamper Protection**, and the **Firewall** all enabled. The payload successfully connects back to Kali, spawns an elevated interactive shell, and executes the custom `sysinfo` module.

<img width="1967" height="837" alt="Screenshot 2026-12-13 200502" src="https://github.com/user-attachments/assets/a8241b4e-f68e-45c4-a61e-8a43475814a5" />

## 🏗️ Architecture

The framework is split into two main components:

1. **The Evader (C Loader):** 
   - Handles AMSI bypassing.
   - XOR decrypts the payload in memory.
   - Injects the payload into a target process (e.g., `explorer.exe`) using `VirtualAllocEx` and `CreateRemoteThread` to evade Defender's static and behavioral analysis.
   
2. **The Agent (C++ Payload):**
   - A custom C2 implant delivered by the loader.
   - Establishes a raw TCP connection back to the attacker.
   - Provides an interactive command prompt to execute post-exploitation modules.

## 🚀 Current Features

- [x] **Raw Socket Connection:** Connects back to a Kali listener.
- [x] **Interactive Shell:** Dynamic prompt (`PS C:\...>`) with stateful navigation (`cd`).
- [x] **`sysinfo`:** Gathers Hostname, Username, Domain (or Workgroup), Admin status, and exact Windows Build version (bypassing API deprecation lies via `RtlGetVersion`).
- [x] **`persist`:** Copies the agent to the Windows Startup folder (`%APPDATA%\Microsoft\Windows\Start Menu\Programs\Startup`) for persistence across reboots.
- [x] **`popup`:** Spawns a custom MessageBox on the victim's screen.
- [x] **`popflood`:** A multi-threaded GUI flood that spawns popups at random screen coordinates (with a safety cap to prevent thread exhaustion).
- [x] **C2 Banner:** Color-coded ANSI banner and command panel displayed upon connection.

## 🛠️ Usage

### 1. Compile the Agent
Using MinGW on Windows:
```powershell
g++ agent/client.cpp -o agent/client.exe -lws2_32 -static
```

### 2. Start the Listener
On your Kali machine, start a raw listener (using rlwrap for arrow-key support):

```bash
rlwrap nc -lvnp 5555
```

### 3. Weaponize & Deliver (The Evader)
(In Progress) The C2 Agent is currently executed as a standalone .exe. The next phase involves converting client.exe to raw shellcode (using Donut), encrypting it via the existing Python scripts, and delivering it through the C Loader.

### 🗺️ Roadmap
□ Weaponization: Integrate the C++ agent into the C Loader pipeline (PE to Shellcode).
□ Screenshot: Capture the victim's screen using the GDI API.
□ RDP/VNC Setup: Remotely enable remote access protocols.
□ Live Feed: Stream webcam or screen data back to Kali.
□ Virus Replication: Basic spreading/dropping logic.
□ BSOD Trigger: Attempt to trigger a system crash (requires admin privileges).

### ⚠️ Disclaimer
This project is for educational and authorized testing purposes only. It was built to understand Windows API networking, process execution, AV evasion, and C2 architecture. Do not use against systems you do not own or have explicit permission to test.
