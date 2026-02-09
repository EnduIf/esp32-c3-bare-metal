// stdio_usb.c - stdout/stderr über USB-Serial-JTAG für bare-metal ESP32-C3

#include <stdio.h>
#include <string.h>  // für memset
#include <reent.h>
#include <stdint.h>
#include <sys/reent.h>

#define USB_SERIAL_JTAG_FIFO_REG 0x60043000
#define USB_SERIAL_JTAG_CONF_REG 0x60043004

// ============================================================================
// USB-Serial-JTAG Write - GEMEINSAME Funktion für alles!
// ============================================================================
static int usb_write_bytes(const char *buf, int len) {
    volatile uint32_t *usb_fifo = (volatile uint32_t*)USB_SERIAL_JTAG_FIFO_REG;
    volatile uint32_t *usb_conf = (volatile uint32_t*)USB_SERIAL_JTAG_CONF_REG;

    // Schreibe in kleineren Chunks mit Flush (64 Byte FIFO!)
    for (int i = 0; i < len; i++) {
        *usb_fifo = (uint32_t)buf[i];

        // Alle 16 Bytes oder am Ende: Flush
        if ((i % 16 == 15) || (i == len - 1)) {
            *usb_conf = 0x01;
            // Kurz warten damit USB sendet
            for (volatile int j = 0; j < 1000; j++);
        }
    }

    return len;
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

    // Debug: Check
    char debug[100];
    int len = sprintf(debug, "DEBUG: _impure_ptr=%p stdout=%p\n", (void*)_impure_ptr, (void*)stdout);
    _write(1, debug, len);
}
