set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR riscv32)

# PFADE ANPASSEN (Nutze / anstatt \)
set(TC_PATH "F:/Espressif/tools/riscv32-esp-elf/esp-14.2.0_20251107/riscv32-esp-elf/bin")
set(CMAKE_C_COMPILER "${TC_PATH}/riscv32-esp-elf-gcc.exe")
set(CMAKE_ASM_COMPILER "${TC_PATH}/riscv32-esp-elf-gcc.exe")

# Verhindert den Sanity-Check (kein Test-Kompilieren einer EXE)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)