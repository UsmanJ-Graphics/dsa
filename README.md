<p align="center"><img src="assets/banner.svg" alt="DSA Visualizer" width="100%"></p>

# DSA Visualizer

**An interactive C++/OpenGL visualizer for data structures and sorting algorithms — animated nodes and synthesized audio feedback.**

![C++](https://img.shields.io/badge/C%2B%2B-informational?style=flat-square) ![OpenGL](https://img.shields.io/badge/OpenGL-informational?style=flat-square) ![FreeGLUT](https://img.shields.io/badge/FreeGLUT-informational?style=flat-square) ![GLEW](https://img.shields.io/badge/GLEW-informational?style=flat-square) ![Algorithms](https://img.shields.io/badge/Algorithms-informational?style=flat-square)

## Overview

Built for a class presentation, this visualizer animates core data structures and sorting algorithms in real time, with smooth node movement and synthesized WAV audio cues on insert/remove/compare/swap. A screen recording of it running is included in the repository (`29.04.2026_12.09.40_REC.mp4`).

## Features

- **Data structures** — array (with search + step-by-step sorting), stack, simple/circular/priority queues, deque, singly/doubly/circular linked lists.
- **Sorting** — bubble, selection, insertion, merge and quick sort, stepped through with compare/swap highlights.
- **Audio system** — real-time synthesized tones via Windows `mmsystem` for operations and sort events.
- **Animation** — smooth node transitions instead of instant jumps.

## Demo preview

![Demo preview](assets/demo.svg)

*Animated preview illustrating the project's visuals (not a screen capture). Replace with a real capture when available.*

## Tech stack

- C++
- OpenGL
- FreeGLUT
- GLEW
- Algorithms

## Build & run

Windows + Code::Blocks: open `heartandbrain.cbp`, ensure the linker includes FreeGLUT/GLEW and `winmm`, then build and run. Requires a C++11-or-newer compiler and OpenGL libraries.

## Project structure

```text
main.cpp      application + visualizations + audio
include/ lib/ GLFW/GLAD headers and libraries
res/          resources
```

## Status

Complete coursework/presentation project. Animated demo preview is an illustrative preview; the included MP4 is a real recording.

---

Built by [Usman Javed](https://github.com/UsmanJ-Graphics) · Graphics programmer & systems developer
