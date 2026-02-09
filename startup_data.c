// startup_data.c - .data Section Copy (weil crt0.o das NICHT macht!)

#include <stdint.h>

// Symbole aus Linker-Skript
extern uint32_t _data_start, _data_end, _data_load;

// Diese Funktion wird in .init_array eingetragen und VOR main() aufgerufen!
void __attribute__((constructor)) copy_data_section(void) {
    uint32_t *src = &_data_load;   // Flash-Adresse
    uint32_t *dst = &_data_start;  // RAM-Adresse

    // Copy .data von Flash nach RAM
    while (dst < &_data_end) {
        *dst++ = *src++;
    }
}
