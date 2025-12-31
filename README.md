# Distributed MapReduce Framework

A high-performance, dual-stack implementation of the MapReduce paradigm. This project showcases two distinct approaches to parallel processing: a **high-concurrency C core** for local threadpool-based execution and a **distributed Go system** for networked master-worker scalability.

## ✨ Core Features
- **Scalable Architecture**: Distribute tasks across multiple workers via RPC.
- **Optimized Scheduling**: Custom C threadpool implementing **Shortest Job First (SJF)** logic for maximum CPU utilization.
- **Robust Sync**: Advanced use of POSIX threads, mutexes, and condition variables.
- **Flexible Plugins**: Support for dynamic Map/Reduce function loading via Go plugins.

## 📁 System Design
For a deep dive into the architecture, sequencing, and performance tuning, see [DESIGN.md](DESIGN.md).

## 🚀 Getting Started

### 1. Local C Implementation
To run the high-concurrency local wordcount:
```bash
make clean && make
./wordcount ./testcase/*
```

### 2. Distributed Go Implementation
Navigate to the Go implementation:
```bash
cd go-mapreduce
# Start as Master
go run main.go master input1.txt input2.txt
# Start as Worker (in separate terminal)
go run main.go worker wc-plugin.so
```

## 📊 Benchmarks
The system was tested against various thread counts and partition sizes. Performance data shows optimal throughput scaling up to 4-8 threads on modern multi-core systems, demonstrating effective resource management.

## 📝 License
This project is part of my technical portfolio. See the original [assignment notes](assignment_notes.md) for academic context.
