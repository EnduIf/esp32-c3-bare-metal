#include <stdint.h>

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

void app_main() {
    __asm__ volatile ("la sp, _stack_top");

    *((volatile uint32_t*)0x6001F064) = 0x50D83AA1;
    *((volatile uint32_t*)0x6001F048) = 0;
    *((volatile uint32_t*)0x600080B0) = 0x50D83AA1;
    *((volatile uint32_t*)0x60008098) = 0;


    // MCU_SEL [14:12] = 1 (GPIO function)
    IO_MUX_GPIO7_REG &= ~(0b111 << 12);
    IO_MUX_GPIO7_REG |= (0b001 << 12);

    // FUN_DRV [11:10] = 2 (medium drive strength)
    // IO_MUX_GPIO7_REG &= ~(0b11 << 10);
    // IO_MUX_GPIO7_REG |= (0b10 << 10);

    GPIO_ENABLE_REG |= 0x1 << 7;
    GPIO_FUNC7_OUT_SEL_CFG_REG = 0x80;
    GPIO_OUT_REG |= 0x1 << 7;


    volatile uint32_t* usb_fifo = (volatile uint32_t*)USB_SERIAL_JTAG_FIFO_REG;
    volatile uint32_t* usb_conf = (volatile uint32_t*)USB_SERIAL_JTAG_CONF_REG;

    while(1) {
        GPIO_OUT_REG |= (0x1 << 7);   // LED an
        for(volatile int i = 0; i < 400000; i++) {}

        GPIO_OUT_REG &= ~(0x1 << 7);  // LED aus
        for(volatile int i = 0; i < 400000; i++) {}

        *usb_fifo = 'M';
        *usb_fifo = 'A';
        *usb_fifo = 'T';
        *usb_fifo = 'Z';
        *usb_fifo = 'I';
        *usb_fifo = '!';
        *usb_fifo = '\n';

        *usb_conf = 0x01;

        for(volatile int i = 0; i < 4000000; i++);
    }
}