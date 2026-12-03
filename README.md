# Paging Simulator

A C++17 teaching program that models virtual-address translation using a 32-frame physical-memory array, a hash-based inverted page table, and a four-entry TLB with least-recently-used replacement.

## Implemented behavior

- A virtual address is divided into a 20-bit page number and 12-bit page offset.
- The inverted page table maps `(PID, VPN)` pairs to physical frames.
- A TLB hit returns the cached frame; a miss consults the inverted page table.
- A page absent from the table receives a free frame while one is available.
- The TLB evicts its least-recently-used entry when full.

The simulator does not evict pages from physical memory. After all 32 frames are used, a new page mapping reports an out-of-memory page fault. It is a single-process executable with global simulation state, not an operating-system memory manager.

## Build and run

Requires CMake 3.10 or newer and a C++17 compiler.

```sh
cmake -S . -B build
cmake --build build
./build/paging_sim
```

The menu supports a built-in batch scenario, interactive reads and writes, and translation visualization. The batch scenario writes `input_tlb.txt` in the current working directory. There is no automated test suite.
