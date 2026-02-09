 // Minimal sdkconfig.h for bare-metal HAL integration
#ifndef SDKCONFIG_H
#define SDKCONFIG_H

// Target chip
#define CONFIG_IDF_TARGET_ESP32C3 1

// Disable HAL assertions for bare-metal
// (Assertions would call printf which may not be ready during early init)
#define CONFIG_HAL_DEFAULT_ASSERTION_LEVEL 0

// USB Serial JTAG buffer size (used by HAL)
#define CONFIG_USB_SERIAL_JTAG_BUF_SIZE 64

#endif // SDKCONFIG_H