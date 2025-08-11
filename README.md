# Windows-Process-Spammer
## my first simple malwares for windows
## 📌 Overview
**Windows-Process-Spammer** is a proof-of-concept program for Windows that demonstrates how to create multiple processes using the Windows API (`CreateProcessA`) in a rapid loop.  
This can be used for educational purposes to understand process creation, memory allocation in remote processes, and basic multithreading with WinAPI.

⚠️ **Disclaimer:**  
This program can slow down or crash your system and will **force shutdown** the computer after execution.  
Do **NOT** run on a production machine or any environment containing important data.  
Author is not responsible for any damage caused by misuse.

---

## ⚙️ Features
- Spawns multiple processes (`Notepad`, `MS Paint`, `Microsoft Edge`) in rapid succession.
- Allocates memory in the target process (`VirtualAllocEx`).
- Creates threads using `CreateThread` (basic example, no payload injection).
- Forces system shutdown after execution.

---

## 🖥️ Technical Details
- **Language:** C  
- **Platform:** Windows  
- **API Used:**  
  - `CreateProcessA` – Start new processes.  
  - `VirtualAllocEx` – Allocate memory in another process.  
  - `CreateThread` – Launch a thread in the current process.  
  - `system("shutdown /s /f /t 0")` – Force shutdown.  

---

## 📜 How It Works
1. The program hides its console (by calling `system("exit")` — an unusual but functional approach).
2. Loops 100 times:
   - Launches Notepad, MS Paint, and Microsoft Edge.
   - Allocates 1KB of memory in each process.
   - Starts a thread that simply sleeps for 1 second.
3. After the loop ends, the system is immediately shut down.

---

## 🚀 Compilation
Use **MinGW** or **Microsoft Visual Studio** to compile:

### MinGW (GCC)
```bash
gcc process_spammer.c -o process_spammer.exe
