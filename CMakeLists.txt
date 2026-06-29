cmake_minimum_required(VERSION 3.16)
project(PacketAnalyzer VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Header files location
include_directories(${CMAKE_SOURCE_DIR}/include)

# Target 1: Packet Analyzer (Basic header parser)
add_executable(packet_analyzer
    src/main.cpp
    src/pcap_reader.cpp
    src/packet_parser.cpp
)

# Target 2: DPI Simple (Single-threaded filtering/blocking engine)
add_executable(dpi_simple
    src/main_working.cpp
    src/pcap_reader.cpp
    src/packet_parser.cpp
    src/sni_extractor.cpp
    src/types.cpp
)

# Target 3: DPI Engine (Multi-threaded modular filtering/blocking engine)
add_executable(dpi_engine
    src/main_dpi.cpp
    src/dpi_engine.cpp
    src/connection_tracker.cpp
    src/fast_path.cpp
    src/load_balancer.cpp
    src/rule_manager.cpp
    src/sni_extractor.cpp
    src/types.cpp
    src/pcap_reader.cpp
    src/packet_parser.cpp
)

# If compiling with MinGW, we might need to add specific compiler options
if(MINGW)
    # Ensure proper windows threading headers are used
    target_compile_definitions(dpi_engine PRIVATE _WIN32_WINNT=0x0501 WINVER=0x0501)
endif()

# For macOS, link against system libraries if needed
if(APPLE)
    # Add any macOS-specific settings here
endif()
