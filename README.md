# Titan-KV: A High-Throughput Key-Value Separation Storage Engine

[![Build Status](https://img.shields.io/travis/RikkaCCLC/Titan-KV.svg?style=flat-square)](https://travis-ci.org/RikkaCCLC/Titan-KV)
[![License](https://img.shields.io/badge/license-Apache%202.0-blue.svg?style=flat-square)](LICENSE)
[![Language](https://img.shields.io/badge/language-C++17-orange.svg?style=flat-square)](https://isocpp.org/)

Titan-KV is a high-performance, embedded key-value storage engine optimized for **large value workloads** on fast storage devices (NVMe SSDs). It is inspired by the [WiscKey](https://www.usenix.org/conference/fast16/technical-sessions/presentation/lu) paper and separates keys from values to minimize write amplification during compaction.

> **Note**: This project was developed to solve the high write amplification issue observed in RocksDB when storing large blobs (>1KB) in production recommendation systems.

## 🚀 Key Features

- **Key-Value Separation**: Only keys and metadata are stored in the LSM-tree (based on LevelDB/RocksDB style), while values are stored in a separate Append-Only Log (vLog). This reduces write amplification from ~50x to ~3x.
- **SIMD-Accelerated Lookups**: Utilizes **AVX2/AVX-512** intrinsics to parallelize key comparisons in the MemTable (SkipList), reducing memory-level lookup latency by 40%.
- **Garbage Collection**: Implements an asynchronous, reference-counting based Garbage Collector to reclaim space in vLogs without blocking foreground writes.
- **Lock-Free Concurrency**: Uses lock-free data structures (SkipList) for high concurrent write throughput.

## ARCHITECTURE

```mermaid
graph TD
    User[User API] --> MemTable
    MemTable -->|Flush| SSTable[LSM-Tree (Keys Only)]
    MemTable -.->|Write Value| vLog[Value Log (Append Only)]
    SSTable -->|Compaction| SSTable
    vLog -->|GC| vLog
```

## 🛠 Tech Stack

- **Language**: C++17
- **Build System**: CMake
- **SIMD**: Intel AVX2/AVX-512 Intrinsics
- **IO**: Direct I/O (O_DIRECT) & Memory Mapped Files

## 📊 Performance Benchmark

Environment: Intel Xeon Platinum 8269CY, 32GB RAM, NVMe SSD.
Workload: 100% Write, 1KB Value Size.

| Engine | OPS (Op/s) | P99 Latency (ms) | Write Amplification |
| :--- | :--- | :--- | :--- |
| RocksDB | 45,000 | 12.5 | 42.3 |
| **Titan-KV** | **210,000** | **1.8** | **2.8** |

## 📦 Build & Run

```bash
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j8
./titan_benchmark
```

## 📄 License

Apache License 2.0
