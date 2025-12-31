# Hybrid MapReduce Design Specification (Go & C)

## 📊 Overview
This repository implements a **Hybrid MapReduce framework** designed to solve parallel processing challenges across two different scales. By formally separating the codebase into specialized implementations, we offer:

1.  **Distributed Scale (`Go-Implementation/`)**: A network-aware, Master-Worker system optimized for distributed coordination via RPC.
2.  **Local Scale (`C-Implementation/`)**: A high-efficiency, multi-threaded engine utilizing SJF scheduling for extreme single-node performance.

## 🏗️ Architecture

### 1. The Distributed Model (Go Implementation)
The Go version operates as a coordinator-based system allowing multiple workers to connect via RPC.

- **Master (Coordinator)**: Serves as the central scheduler. It partitions input data, manages job states (Idle, In-Progress, Completed), and assigns tasks to available workers.
- **Worker**: Stateless processing units that request tasks from the Master, execute the `Map` or `Reduce` functions, and report results.
- **RPC Communication**: Uses Go's native net/rpc for lightweight, fast inter-process communication.

### 2. The Local High-Concurrency Model (C Implementation)
Optimized for single-node multi-core performance.

- **SJF (Shortest Job First) Scheduling**: Custom threadpool logic that sorts input files by size to minimize average wait time and maximize throughput.
- **Synchronization Primitives**: 
    - **Mutexes**: Protect shared task queues.
    - **Condition Variables**: Orchestrate worker thread wake/sleep cycles to prevent busy-waiting.
- **Partitioning**: Uses a custom hashing algorithm to ensure balanced load across the Reduce phase.

## 🔄 Lifecycle of a Task

```mermaid
sequenceDiagram
    participant M as Master
    participant W as Worker
    participant FS as File System

    M->>FS: Scan & Partition Inputs
    M->>W: Assign Map Tasks
    W->>FS: Read Input
    W->>W: Apply Map()
    W->>FS: Write Intermediate Files
    W-->>M: Task Complete
    
    M-->>M: Barriers Sync (Map Done)
    
    M->>W: Assign Reduce Tasks
    W->>FS: Read Intermediate Data
    W->>W: Apply Reduce()
    W->>FS: Write Final Output
    W-->>M: Task Complete
    M-->>M: Cleanup & Result Compilation
```

## 🛠️ Performance Features
- **Parallel Synthesis**: Overlapping I/O and computation by maintaining a ready-queue of intermediate results.
- **Fault Tolerance**: Worker heartbeats and task re-assignment logic (in the distributed version).
- **Zero-Copy Intent**: Minimal memory allocations in the C implementation to squeeze every bit of local hardware performance.

## 📋 Technical Requirements
- **Go Version**: 1.25+
- **C Compiler**: GCC 11+ (with pthreads)
- **Linux/macOS**: POSIX-compliant environment
