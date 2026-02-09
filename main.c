#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// ESP-IDF HAL Headers
#include "hal/gpio_hal.h"
#include "hal/gpio_types.h"
#include "soc/gpio_num.h"
#include "hal/wdt_hal.h"
#include "soc/timer_group_struct.h"
#include "soc/soc.h"

extern void stdio_usb_init(void);

#define LED_GPIO GPIO_NUM_7

static gpio_hal_context_t gpio_context = {
    .dev = GPIO_HAL_GET_HW(GPIO_PORT_0)
};


int main(void) {
    wdt_hal_context_t wdt0_context;
    wdt_hal_init(&wdt0_context, WDT_MWDT0, 0, false);

    wdt_hal_write_protect_disable(&wdt0_context);
    wdt_hal_disable(&wdt0_context);
    wdt_hal_write_protect_enable(&wdt0_context);

    stdio_usb_init();

    printf("=== GPIO HAL Init ===\n");
    printf("TIMERG0 Adresse: %d\n", wdt0_context.mwdt_dev->wdtconfig0.wdt_en);

    gpio_hal_output_enable(&gpio_context, LED_GPIO);
    gpio_hal_func_sel(&gpio_context, LED_GPIO, PIN_FUNC_GPIO);
    gpio_hal_set_level(&gpio_context, LED_GPIO, 1);

    printf("LED initialized on GPIO%d\n\n", LED_GPIO);

    while(1) {
        gpio_hal_set_level(&gpio_context, LED_GPIO, 1);  // LED an
        for(volatile int i = 0; i < 2000000; i++) {}

        printf("Matzi\n");

        gpio_hal_set_level(&gpio_context, LED_GPIO, 0);  // LED aus
        for(volatile int i = 0; i < 2000000; i++);
    }
}