# Hybrid Distributed MapReduce Framework

A professional, dual-stack implementation of the MapReduce paradigm. This project showcases a **Hybrid Architecture** designed for both high-concurrency local tasks and distributed network-scale processing.

- **Primary (Go)**: A distributed Master-Worker system using RPC for network-scale scalability.
- **Secondary (C)**: A specialized, low-latency local engine utilizing a custom SJF (Shortest Job First) threadpool.

## 🏗️ Repository Architecture
This repository is organized specifically for a hybrid engineering experience:
- **`Go-Implementation/`**: (LATEST) The distributed Go framework with Docker support.
- **`C-Implementation/`**: The local threadpool-based implementation in C.
- **`/results`**: Centralized store for all execution outputs and partition results.
- **`/archive`**: Legacy versions and deprecated prototypes.

## 🚀 Getting Started

### 1. Distributed Go Implementation (Prioritized)
The distributed version allows multiple workers to coordinate over RPC:
```bash
cd Go-Implementation
# Start as Master
go run main.go master input1.txt
# Start as Worker
go run main.go worker wc-plugin.so
```
*Supports Docker-based deployments via `docker-compose.yml`.*

### 2. Local C Implementation
For specialized local high-concurrency tasks:
```bash
cd C-Implementation
make clean && make
./wordcount ../results/data/*
```

## 📜 Logs & Traceability
Execution data and results:
- [Sample Partition Results](results/)
- [Historical Debug Data](results/extended_logs.txt)

## � Design & Benchmarking
For a deep dive into the hybrid architecture, SJF scheduling, and network flow, see [DESIGN.md](DESIGN.md).
## � Benchmarks
The system was tested against various thread counts and partition sizes. Performance data shows optimal throughput scaling up to 4-8 threads on modern multi-core systems, demonstrating effective resource management.

## �📈 Project Evolution
For a detailed history of the project's evolution from a C-based local core to its current hybrid-distributed state, see the [CHANGELOG.md](CHANGELOG.md).

## 📝 License
This project is part of my technical portfolio. See the original [assignment notes](archive/assignment_notes.md) for academic context.
