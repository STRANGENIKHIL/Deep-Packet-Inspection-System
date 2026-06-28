# How to Run the DPI Engine on Windows

This guide provides step-by-step copy-pasteable commands to build, generate data, and run the Deep Packet Inspection (DPI) System on Windows.

---

### Step 1: Open PowerShell
Open your Windows PowerShell (or Command Prompt) and run the following command to navigate to the project directory:

```powershell
cd c:\Users\ASUS\Downloads\Packet_analyzer-main
```

---

### Step 2: Generate the Mock Capture (PCAP) File
Run the Python script to generate a simulated packet capture containing TLS, HTTP, and DNS traffic:

```powershell
python generate_test_pcap.py
```

*Expected Output:*
```
Created test_dpi.pcap with test traffic
  - 16 TLS connections with SNI
  - 2 HTTP connections
  - 4 DNS queries
  - 5 packets from blocked IP 192.168.1.50
```

---

### Step 3: Compile the DPI Engine
Compile the single-threaded working DPI Engine using the MinGW `g++` compiler:

```powershell
g++ -std=c++17 -O2 -I include -o dpi_simple.exe src/main_working.cpp src/pcap_reader.cpp src/packet_parser.cpp src/sni_extractor.cpp src/types.cpp
```

---

### Step 4: Compile the Packet Analyzer
Compile the basic packet-by-packet header summary analyzer:

```powershell
g++ -std=c++17 -O2 -I include -o packet_analyzer.exe src/main.cpp src/pcap_reader.cpp src/packet_parser.cpp
```

---

### Step 5: Run the DPI Engine (Filter and Block Traffic)
Run the compiled DPI Engine to process the capture, block **YouTube** traffic, and drop all packets from source IP **`192.168.1.50`**:

```powershell
.\dpi_simple.exe test_dpi.pcap output.pcap --block-app YouTube --block-ip 192.168.1.50
```

*Expected Output:*
```
[Rules] Blocked app: YouTube
[Rules] Blocked IP: 192.168.1.50

+--------------------------------------------------------------+
|                    DPI ENGINE v1.0                           |
+--------------------------------------------------------------+

Opened PCAP file: test_dpi.pcap
...
[BLOCKED] 192.168.1.100 -> 142.250.185.110 (YouTube: www.youtube.com)
...
Total Packets:              77
Forwarded:                  71
Dropped:                     6
```

---

### Step 6: Verify the Filtered Output File
Use the compiled Packet Analyzer to read the resulting `output.pcap` file and print a summary of the first 10 packets:

```powershell
.\packet_analyzer.exe output.pcap 10
```

*This prints the packet-by-packet breakdown confirming that YouTube and IP 192.168.1.50 packets have been removed.*
