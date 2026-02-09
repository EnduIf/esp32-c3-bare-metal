// stdio_usb.c - stdout/stderr über USB-Serial-JTAG für bare-metal ESP32-C3

#include <stdio.h>
#include <string.h>  // für memset
#include <reent.h>
#include <stdint.h>
#include <sys/reent.h>

// ESP-IDF HAL Headers
#include "hal/usb_serial_jtag_hal.h"
#include "hal/usb_serial_jtag_ll.h"
#include "hal/usb_serial_jtag_types.h"

// USB-Serial-JTAG HAL Context
static usb_serial_jtag_hal_context_t usb_hal_context;

// ============================================================================
// USB-Serial-JTAG Write - GEMEINSAME Funktion für alles!
// ============================================================================
static int usb_write_bytes(const char *buf, int len) {
    if (len == 0) return 0;

    const int CHUNK_SIZE = 64;
    int written = 0;

    for (int chunk_start = 0; chunk_start < len; chunk_start += CHUNK_SIZE) {
        int chunk_end = chunk_start + CHUNK_SIZE;
        if (chunk_end > len) {
            chunk_end = len;
        }
        int chunk_len = chunk_end - chunk_start;

        // Note: In ESP-IDF v5.4, USJ HAL expects use of LL functions for I/O.
        // We use the hardware instance from our HAL context.
        usb_serial_jtag_ll_write_txfifo((const uint8_t*)(buf + chunk_start), chunk_len);
        usb_serial_jtag_ll_txfifo_flush();

        written += chunk_len;

        // Kleine Pause
        for (volatile int i = 0; i < 1000; i++);
    }

    return written;
}

// USB write Wrapper für FILE* (wird von printf genutzt)
static int usb_write(struct _reent *r, void *cookie, const char *buf, int len) {
    (void)r;
    (void)cookie;
    return usb_write_bytes(buf, len);
}

// Dummy Funktionen (nicht benutzt, aber newlib braucht sie)
static int usb_read(struct _reent *r, void *cookie, char *buf, int len) {
    (void)r; (void)cookie; (void)buf; (void)len;
    return 0;
}

static _fpos_t usb_seek(struct _reent *r, void *cookie, _fpos_t pos, int whence) {
    (void)r; (void)cookie; (void)pos; (void)whence;
    return 0;
}

static int usb_close(struct _reent *r, void *cookie) {
    (void)r; (void)cookie;
    return 0;
}

// Statischer _reent struct (DAS ist der Trick!)
static struct _reent __my_reent;

// Statische FILE structs
static FILE __stdout_file;
static FILE __stderr_file;
static FILE __stdin_file;

// USB write für externe Nutzung (z.B. von _write() in syscalls.c)
int usb_write_bytes_public(const char *buf, int len) {
    return usb_write_bytes(buf, len);
}

// stdout/stderr initialisieren
void stdio_usb_init(void) {
    extern int _write(int fd, char *ptr, int len);

    // USB HAL initialisieren
    usb_serial_jtag_hal_init(&usb_hal_context);

    // *** DER TRICK: _impure_ptr auf unseren _reent setzen! ***
    _impure_ptr = &__my_reent;

    // _reent initialisieren
    _REENT_INIT_PTR(&__my_reent);

    // stdout initialisieren
    __stdout_file._flags = __SWR | __SNBF;  // Write, unbuffered
    __stdout_file._file = 1;                 // fd = 1
    __stdout_file._cookie = (void*)1;        // Cookie = fd
    __stdout_file._read = usb_read;
    __stdout_file._write = usb_write;
    __stdout_file._seek = usb_seek;
    __stdout_file._close = usb_close;

    // stderr initialisieren (gleich wie stdout)
    __stderr_file = __stdout_file;
    __stderr_file._file = 2;  // fd = 2
    __stderr_file._cookie = (void*)2;

    // stdin (dummy, kein Input)
    __stdin_file._flags = __SRD;  // Read
    __stdin_file._file = 0;       // fd = 0
    __stdin_file._cookie = (void*)0;
    __stdin_file._read = usb_read;
    __stdin_file._write = NULL;
    __stdin_file._seek = usb_seek;
    __stdin_file._close = usb_close;

    // Setze FILE* in _reent
    __my_reent._stdin = &__stdin_file;
    __my_reent._stdout = &__stdout_file;
    __my_reent._stderr = &__stderr_file;
}