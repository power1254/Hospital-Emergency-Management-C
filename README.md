# 🏥 Hospital Emergency Management System (GUI in C)

A desktop application built in **C** using the **Win32 API** to manage hospital emergency room patients through a **Singly Linked List** data structure with real-time visual representation.

![Application Screenshot](screenshot.png)

## ✨ Key Features
* **Priority-Based Queue Management:** Automatically organizes patients by urgency level (`1 = Critical`, `2 = Urgent`, `3 = Standard`).
* **Real-Time Linked List Visualization:** Dynamically renders nodes, patient details, and pointers (`HEAD -> ... -> NULL`).
* **Complete Linked List Operations:**
  * Register, admit (dequeue), update urgency, search, and delete patients by ID.
  * Count total patients, find the *k*-th patient from the end, split lists by urgency, merge lists, and remove duplicates.
* **File Persistence:** Save and load patient records (`patients.txt`).
* **Manual Memory Management:** Strict dynamic allocation (`malloc` / `free`) with zero array usage and full memory cleanup on exit.

## 🛠️ Build & Run (Windows)
Compile using GCC (MinGW / WinLibs):
```bash
gcc gui_urgences.c urgences.c -o urgences.exe -lgdi32 -mwindows
./urgences.exe