# Multi-Container Runtime in C

## Overview
This project implements a lightweight **multi-container runtime** in C, designed to demonstrate key operating system concepts such as process isolation, resource management, and kernel-user communication.

The system consists of a **user-space runtime (engine)** and a **kernel-space memory monitor**, enabling execution and analysis of multiple workloads in isolated environments.

---

## Objectives
- Build a basic container runtime using low-level Linux primitives  
- Simulate isolated execution environments  
- Implement kernel-level memory monitoring  
- Analyze CPU, memory, and I/O workload behavior  
- Understand scheduling and resource contention  

---

## Key Concepts
- Process creation and execution (`fork`, `exec`)  
- Filesystem isolation (rootfs)  
- Kernel module development  
- ioctl-based communication  
- Multi-process scheduling  

---

## System Components

### 🔹 Runtime Engine (`engine.c`)
- Acts as the **supervisor**
- Creates and manages container processes
- Executes workloads inside containers

### 🔹 Kernel Monitor (`monitor.c`)
- Linux kernel module
- Tracks memory usage
- Communicates with user-space via `ioctl`

### 🔹 Workloads
- `cpu_hog.c` → CPU-intensive workload  
- `memory_hog.c` → memory-consuming workload  
- `io_pulse.c` → I/O-bound workload  

---

## Project Structure
boilerplate/
│── engine.c
│── monitor.c
│── monitor_ioctl.h
│── cpu_hog.c
│── memory_hog.c
│── io_pulse.c
│── Makefile
│── environment-check.sh
│── .monitor.*
│── .modules.*


---

## Setup Requirements
- Ubuntu 22.04 / 24.04 (VM required, WSL not supported)
- Secure Boot OFF

## Build
cd boilerplate
make

## Run
./engine
