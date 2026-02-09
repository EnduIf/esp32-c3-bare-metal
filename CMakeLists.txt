cmake_minimum_required(VERSION 3.20)
project(ESP32C3 C ASM)

# ESP-IDF Toolchain Flags überschreiben - nano.specs für stdio
set(CMAKE_EXE_LINKER_FLAGS "-march=rv32imc_zicsr_zifencei --specs=nano.specs" CACHE STRING "Linker Flags" FORCE)

# Add HAL subdirectory (creates 'hal' library)
add_subdirectory(hal)

# Das Binary definieren
add_executable(firmware.elf main.c syscalls.c stdio_usb.c startup_data.c)

# Link HAL library
target_link_libraries(firmware.elf PRIVATE hal)

# Dein Linker-Skript einbinden + Map-File generieren
target_link_options(firmware.elf PRIVATE
    "-T${CMAKE_CURRENT_SOURCE_DIR}/link.ld"
    "-Wl,-Map=firmware.map"  # Linker-Map für Debug
)

# Setze TC_PATH (muss vor add_custom_command sein)
set(TC_PATH "F:/Espressif/tools/riscv32-esp-elf/esp-14.2.0_20251107/riscv32-esp-elf/bin")

# Binary (.bin) erstellen für Flash-Programmierung
add_custom_command(TARGET firmware.elf POST_BUILD
    COMMAND "${TC_PATH}/riscv32-esp-elf-objcopy.exe"
        -O binary
        firmware.elf
        firmware.bin
    COMMENT "Creating binary firmware.bin for flashing"
)
