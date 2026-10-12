# CSOPESY MO3 -- Marquee Console
In partial fulfillment for AY2026-2027 Term 1 CSOPESY under DLSU CCS.

## Members:
- Hizon, Allen
- Infante, Charles
- Luna, Jacoba
- Marquez, Miguel

## Short Description:
An emulation of a Desktop-Style OS GUI made in C++.
Made using C++ 17, [Dear ImGui](https://github.com/ocornut/imgui), OpenGL3, and GLFW.

## Project Directory
```
CSOPESY-Marquee/
├── build/                      # Build output directory
├── src/
│   ├── App/                    # Primary application logic
│   │   ├── Application.cpp
│   │   └── Application.h
│   ├── Assets/                 # Various asset/s used
│   │   └── wallpaper.jpg
│   ├── UI/                     # Modules for the Application
│   │   ├── BootUp.cpp
│   │   ├── BootUp.h
│   │   ├── FileManager.cpp
│   │   ├── FileManager.h
│   │   ├── ImageViewer.cpp
│   │   ├── ImageViewer.h
│   │   ├── TaskManager.cpp
│   │   ├── TaskManager.h
│   │   ├── taskbar.cpp
│   │   └── taskbar.h
│   └── main.cpp                # Primary entry point
├── .gitignore
├── CMakeLists.txt
├── config.txt
└── README.md
```

## Requirements:
- CMake 3.16 or later;
- C++ 17 or later;
- A C++ compiler compatible with C++17. (ex. MSVC/G++/Clang)
- A Graphics Driver capable of running OpenGL 3.

## How to Run:
1. Clone this repository via `git clone https://github.com/kekekoby/CSOPESY-Marquee`
2. Compile and execute via the following steps in the Command Line:
  ```bash
  > cmake -S . -B build
  > cmake --build build --config Release
  > cd build/Release
  > ./NISANDME_OPESY
  ```

