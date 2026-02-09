#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>     // für write()

// stdio initialisieren (stdio_usb.c)
extern void stdio_usb_init(void);

// TEST: Globale Variable mit Startwert (liegt in .data!)
int test_data = 0x12345678;
const int test_rodata = 0xABCDEF00;  // Zum Vergleich (liegt in .rodata)

#define USB_SERIAL_JTAG_FIFO_REG      0x60043000
#define USB_SERIAL_JTAG_CONF_REG      0x60043004
#define USB_SERIAL_JTAG_EP1_CONF_REG  0x60043008

#define GPIO_BASE 0x60004000
#define IO_MUX_BASE 0x60009000

#define IO_MUX_GPIO10_REG (*(volatile uint32_t *)(IO_MUX_BASE + 0x0004 + 4 * 10))
#define IO_MUX_GPIO7_REG (*(volatile uint32_t *)(IO_MUX_BASE + 0x0004 + 4 * 7))

#define GPIO_FUNC10_OUT_SEL_CFG_REG (*(volatile uint32_t *)(GPIO_BASE + 0x0554 + 4*10))
#define GPIO_FUNC7_OUT_SEL_CFG_REG (*(volatile uint32_t *)(GPIO_BASE + 0x0554 + 4*7))
#define GPIO_OUT_REG  (*(volatile uint32_t *)(GPIO_BASE + 0x0004))
#define GPIO_ENABLE_REG  (*(volatile uint32_t *)(GPIO_BASE + 0x0020))

int main(void) {
    // Watchdog deaktivieren
    *((volatile uint32_t*)0x6001F064) = 0x50D83AA1;
    *((volatile uint32_t*)0x6001F048) = 0;
    *((volatile uint32_t*)0x600080B0) = 0x50D83AA1;
    *((volatile uint32_t*)0x60008098) = 0;

    *((volatile uint32_t*)0x60043004) = 0x01;  // Flush/Enable
    for(volatile int i = 0; i < 100000; i++) {}

    stdio_usb_init();

    // TEST: Wurde .data kopiert?
    printf("=== .data Copy Test ===\n");
    printf("test_data   = 0x%08X (expected: 0x12345678)\n", test_data);
    printf("test_rodata = 0x%08X (expected: 0xABCDEF00)\n", test_rodata);
    if (test_data == 0x12345678) {
        printf("SUCCESS: .data was copied!\n\n");
    } else {
        printf("FAILURE: .data was NOT copied! (got 0x%08X)\n\n", test_data);
    }

    // MCU_SEL [14:12] = 1 (GPIO function)
    IO_MUX_GPIO7_REG &= ~(0b111 << 12);
    IO_MUX_GPIO7_REG |= (0b001 << 12);

    // FUN_DRV [11:10] = 2 (medium drive strength)
    // IO_MUX_GPIO7_REG &= ~(0b11 << 10);
    // IO_MUX_GPIO7_REG |= (0b10 << 10);

    GPIO_ENABLE_REG |= 0x1 << 7;
    GPIO_FUNC7_OUT_SEL_CFG_REG = 0x80;
    GPIO_OUT_REG |= 0x1 << 7;

    while(1) {
        GPIO_OUT_REG |= (0x1 << 7);   // LED an
        for(volatile int i = 0; i < 2000000; i++) {}

        printf("Matzi\n");

        GPIO_OUT_REG &= ~(0x1 << 7);  // LED aus
        for(volatile int i = 0; i < 2000000; i++);
    }
}
