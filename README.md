# Cube Rotation Demo

A lightweight 3D wireframe cube renderer written in pure C using **ncurses**.

## Features
- **Real-time 3D rotation:** Smooth animation using fixed-step updates.
- **Pure C99:** Zero heavy dependencies (only `ncurses` and `math.h`).
- **Matrix Transformations:** Implementation of rotation matrices for 3D space.
- **Terminal Optimized:** Designed to run in any standard Unix-like terminal.

## Prerequisites

* A C compiler (GCC or Clang).
* Make

* Terminal with color support
* POSIX-compatible system (Linux, macOS, WSL)
* `ncurses` library installed

## Project Structure

```
ccube/
├─ include/
│  ├─ input.h
│  ├─ render.h
│  ├─ transform.h
│  ├─ types.h
├─ src/
│  ├─ ccube.c
│  ├─ input.c
│  ├─ render.c
│  ├─ utils.c
│  ├─ utils.h
└── Makefile

```

## Clone and build

```bash
# System-wide(requires sudo)
git clone https://github.com/nwpm/cube-rotation.git
cd cube-rotation
sudo make BUILD_TYPE=release install
```

```bash
# Local install(no sudo required)
# NOTE: Ensure '$HOME/.local/bin' is in your PATH
git clone https://github.com/nwpm/cube-rotation.git
cd cube-rotation
make BUILD_TYPE=release install PREFIX=$HOME/.local
```

