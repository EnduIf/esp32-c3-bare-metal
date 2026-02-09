cmake_minimum_required(VERSION 3.20)
project(ESP32C3 C ASM)

# Toolchain-Flags setzen
set(COMMON_FLAGS "-march=rv32imc -mabi=ilp32 -nostartfiles -nostdlib")
set(CMAKE_C_FLAGS "${COMMON_FLAGS}")
set(CMAKE_ASM_FLAGS "${COMMON_FLAGS}")

# Das Binary definieren
add_executable(firmware.elf main.c)

# Dein Linker-Skript einbinden
target_link_options(firmware.elf PRIVATE "-T${CMAKE_CURRENT_SOURCE_DIR}/link.ld")