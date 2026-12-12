# Custom Rshell C2 Agent Framework

A custom C++ Command & Control (C2) agent built entirely from scratch. This project serves as the post-exploitation payload designed to be delivered by the **Custom Win11 Defender Bypass Research Lab Pipeline**, replacing standard Meterpreter shells with a custom, modular implant.

## 🏗️ Architecture

The full attack chain consists of two separate repositories:
1. **The Evader (Win11 Bypass Pipeline):** A C Loader that handles AMSI bypassing, XOR decryption, and process injection into a target process.
2. **The Agent (This Repo):** A custom C++ executable that establishes a raw TCP connection back to the attacker, providing a fully interactive command prompt.

## 🚀 Current Features

- [x] **Raw Socket Connection:** Connects back to a Kali listener over TCP.
- [x] **Stateful Navigation:** Manually handles `cd` commands so directory changes persist across the session.
- [x] **Dynamic Prompt:** Uses `GetCurrentDirectoryA()` to send a realistic PowerShell-style prompt (`PS C:\...>`) back to the attacker.
- [x] **Command Execution:** Uses `_popen()` to execute native Windows commands and capture the output.
- [x] **`persist`:** Copies the agent to the Windows Startup folder (`%APPDATA%\Microsoft\Windows\Start Menu\Programs\Startup`) for persistence across reboots.
- [x] **`popup`:** Spawns a MessageBox on the victim's screen with custom text sent from the attacker.
- [x] **`exit`:** Gracefully terminates the socket and kills the agent.

## 🛠️ Usage

### 1. Compile the Agent
Using MinGW on Windows:
```powershell
g++ client.cpp -o client.exe -lws2_32 -static
```

2. Start the Listener
On your Kali machine:

```bash
rlwrap nc -lvnp 5555
```

3. Execute
Run client.exe on the target machine. You will be greeted with a dynamic command prompt.

🗺️ Roadmap
□ Error Flood: A command to spam the victim's screen with error messages.
□ BSOD Trigger: Attempt to trigger a Blue Screen of Death (requires admin privileges).
□ Screenshot: Capture the victim's screen using the Windows GDI API.
□ RDP Setup: Automatically enable RDP and firewall rules for xfreerdp access.
□ Live Feed: Stream webcam or screen data back to Kali.
□ Virus Replication: Basic spreading/dropping logic.
□ Weaponization (Final Boss): Convert client.exe to raw shellcode using Donut, encrypt it, and deliver it via the C Loader.

⚠️ Disclaimer
This project is for educational and authorized testing purposes only. It was built to understand Windows API networking, process execution, and C2 architecture. Do not use against systems you do not own or have explicit permission to test.
