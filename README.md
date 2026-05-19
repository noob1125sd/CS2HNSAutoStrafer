# Source 2 Raw Input Strafer

A high-performance, lightweight, and software-based **Auto-Strafer** designed for movement modifications (KZ, Bhop) in *Counter-Strike 2*. This tool bypasses standard input latency by utilizing Windows **Raw Input API** combined with an event-driven windows message loop.

## 🚀 Key Features

* **Zero Processor Overhead:** Completely eliminates the obsolete `while(true)` loops and inaccurate `Sleep(1)` delays. The application utilizes `GetMessage`, entering a suspended state and waking up exclusively when hardware mouse packets arrive.
* **Raw Input API Integration:** Operates via a hidden message-only window (`HWND_MESSAGE`) using `RIDEV_INPUTSINK`. This allows the script to read hardware mouse packets directly from the sensor, completely bypassing OS cursor acceleration and in-game sensitivity scaling.
* **Instant Null-Binds Transition:** Automatically sends anti-overlapping inputs. When changing mouse directions, it releases the opposite movement key (`A` or `D`) and presses the required one in a single hardware execution frame to maintain maximum velocity.
* **Intelligent Sub-Tick Filter:** Automatically drops button inputs if the mouse delta spikes too sharply (flicks above 40 pixels). This prevents the *Source 2* sub-tick engine from penalizing the player's air acceleration and capping their speed.
* **Real-Time Priority Scheduling:** Forces the operating system to process the hook data ahead of standard application frames using `REALTIME_PRIORITY_CLASS`.

---

## 🛠️ Performance Architecture

Unlike basic keyboard macros that introduce massive input lag and desynchronization (desync), this tool ties the `SendInput` execution directly to the **WM_INPUT** hardware interrupt handler:
[Hardware Mouse] ──> [OS Kernel] ──> [WM_INPUT Callback] ──> [Null-Binds Evaluation] ──> [Immediate SendInput]

This guarantees **100% Sync** during rapid short strafes and prevents stamina/speed reduction on landing.

---

## 💻 Requirements & Installation

1. A Windows-based operating system (x64 architecture).
2. **Visual Studio** or any C++ compiler supporting standard Windows SDK libraries (`User32.lib`).

### Compilation:
* Set your build configuration to **Release | x64**.
* Compile the project.

---

## ⚠️ Usage Instruction

Since the application requests `REALTIME_PRIORITY_CLASS` to completely eliminate Windows thread scheduling latency, **you must run the compiled executable as an Administrator**. 

1. Right-click the `.exe` file.
2. Select **"Run as Administrator"**.
3. Launch *Counter-Strike 2* (it is recommended to run the game in **Windowed Fullscreen** mode so Windows does not suspend background window threads).
4. Hold **SPACEBAR** and move your mouse to initiate automated perfect strafes.

---
