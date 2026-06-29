# Deep Packet Inspection System: Build & Run Guide

This guide provides step-by-step instructions to generate test data, build all targets using **CMake** or standard **g++**, and execute the Deep Packet Inspection (DPI) System.

---

## Step 1: Open Terminal & Generate Test PCAP File

Open PowerShell (or Command Prompt) in the project root directory and generate a simulated packet capture containing TLS (with SNI), HTTP, DNS, and SSH/Telnet traffic:

```powershell
python generate_test_pcap.py
```

*Expected Output:*
```
Created test_dpi.pcap with test traffic
  - 16 TLS connections with SNI
  - 2 HTTP connections
  - 4 DNS queries
  - 2 Port-blocking test packets (SSH/Telnet)
  - 5 packets from blocked IP 192.168.1.50
```

---

## Step 2: Build the System

You can build the applications either using **CMake** (recommended) or compiling directly with **g++**.

### Option A: Build with CMake (Recommended)

Generate the build system and build the executables in a separate `build` directory:

```powershell
mkdir build
cd build
cmake -G "MinGW Makefiles" ..
cmake --build .
cd ..
```

This builds three binaries inside the `build` directory:
1. `packet_analyzer.exe` - Basic packet structure and header parser.
2. `dpi_simple.exe` - Single-threaded DPI engine.
3. `dpi_engine.exe` - High-performance multi-threaded modular DPI engine with load balancing.

---

### Option B: Compile Directly with g++

If you prefer compiling without CMake, you can run the following commands from the root directory:

```powershell
# 1. Packet Analyzer
g++ -std=c++17 -O2 -I include -o packet_analyzer.exe src/main.cpp src/pcap_reader.cpp src/packet_parser.cpp

# 2. Single-threaded Engine (dpi_simple)
g++ -std=c++17 -O2 -I include -o dpi_simple.exe src/main_working.cpp src/pcap_reader.cpp src/packet_parser.cpp src/sni_extractor.cpp src/types.cpp

# 3. Multi-threaded Engine (dpi_engine)
g++ -std=c++17 -O2 -I include -o dpi_engine.exe src/main_dpi.cpp src/dpi_engine.cpp src/connection_tracker.cpp src/fast_path.cpp src/load_balancer.cpp src/rule_manager.cpp src/sni_extractor.cpp src/types.cpp src/pcap_reader.cpp src/packet_parser.cpp
```

---

## Step 3: Run the Engines (Filtering and Rule Enforcement)

You can run either the single-threaded `dpi_simple` engine or the high-performance multi-threaded `dpi_engine`.

### 1. Running the Simple Single-Threaded Engine

Run `dpi_simple.exe` to filter the pcap file, block **YouTube** traffic, block destination port **22 (SSH)**, and drop packets from source IP **`192.168.1.50`**:

Using CMake build:
```powershell
.\build\dpi_simple.exe test_dpi.pcap output.pcap --block-app YouTube --block-ip 192.168.1.50 --block-port 22
```

Using g++ direct build:
```powershell
.\dpi_simple.exe test_dpi.pcap output.pcap --block-app YouTube --block-ip 192.168.1.50 --block-port 22
```

### 2. Running the Multi-Threaded Engine (DPI Engine)

The multi-threaded `dpi_engine` distributes packets using a hash of their 5-tuple across worker threads (Fast Path Processors) via lock-free or thread-safe queues.

Run the multi-threaded DPI engine with **2 load balancer threads** and **2 Fast Path processors per load balancer**:

Using CMake build:
```powershell
.\build\dpi_engine.exe test_dpi.pcap output.pcap --lbs 2 --fps 2 --block-app YouTube --block-ip 192.168.1.50 --block-port 22 --verbose
```

---

## Step 4: Verify the Filtered Output File

Use the compiled Packet Analyzer to read the resulting `output.pcap` file and print a summary of the packets:

Using CMake build:
```powershell
.\build\packet_analyzer.exe output.pcap 20
```

This prints a packet-by-packet breakdown confirming that YouTube, IP 192.168.1.50, and Port 22 (SSH) packets have been successfully blocked and dropped.
