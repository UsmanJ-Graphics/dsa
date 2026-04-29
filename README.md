# C++ OpenGL Data Structures & Algorithms Visualizer

This project is an interactive Data Structures and Algorithms (DSA) visualizer built in C++ using the OpenGL (FreeGLUT/GLEW) library. It uses smooth node animations and audio feedback to provide visually appealing and informative real-time visualizations.

## Features

- **Interactive Visualizations:** Watch real-time graphical representations of data structures.
- **Audio System:** Real-time audio cues through a built-in synthesized WAV system when data is inserted, removed, or manipulated.
- **Data Structures Included:**
  - **Array** (With searching and step-by-step sorting capabilities)
  - **Stack** (LIFO)
  - **Queues:** Simple Queue, Circular Queue, Priority Queue, and Double-Ended Queue (Deque)
  - **Linked Lists:** Singly, Doubly, and Circular Linked Lists
- **Sorting Algorithms:** Supported on the visual Arrays, illustrating stepping through arrays with highlights for comparing and swapping:
  - Bubble Sort
  - Selection Sort
  - Insertion Sort
  - Merge Sort
  - Quick Sort

## Requirements

- **C++ Compiler** (C++11 or higher)
- **OpenGL Libraries:** Ensure `FreeGLUT` / `GLUT` and `GLEW` are installed.
- **Windows Environment:** Uses `<mmsystem.h>` for real-time audio generation.

## Building and Running

### Using Code::Blocks
1. Open the project file `heartandbrain.cbp` in the Code::Blocks IDE.
2. Ensure that your IDE's linker settings include the OpenGL `freeglut` and `glew` libraries, as well as the Windows Audio library (`winmm`).
3. Press **Build and Run** (or `F9`).

### General Compilation (MinGW / GCC)
To compile from the command line, run:
```sh
g++ src/main.cpp -o dsa_visualizer.exe -lfreeglut -lglew32 -lopengl32 -lwinmm
```
*(Ensure that include directories and libraries for GLEW and GLUT are correctly set)*.

## How to use
Once executed, the application presents a graphical UI.
- Use the menu interface to select a data structure.
- Use your keyboard to prompt data insertion, deletion, and searching.
- For Arrays, you can trigger individual sorting operations to visually follow the algorithmic steps.
