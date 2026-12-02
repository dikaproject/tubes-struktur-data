cmake_minimum_required(VERSION 3.16)
project(laundry_kiloan LANGUAGES CXX)

# Semua file .exe dikumpulkan di build/bin (sama untuk MSVC maupun MinGW)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
foreach(cfg DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${cfg} "${CMAKE_BINARY_DIR}/bin")
endforeach()

# Tambahkan file .cpp baru di sini kalau ada modul tambahan
add_executable(laundry
    src/main.cpp
    src/laundry.cpp
    src/pesanan.cpp
    src/antrian.cpp
    src/undo.cpp
    src/statistik.cpp
)
target_compile_features(laundry PRIVATE cxx_std_17)
