// syscalls.c - Syscall-Implementierungen für newlib auf bare-metal ESP32-C3

#include <stdint.h>
#include <sys/stat.h>
#include <sys/reent.h>
#include <errno.h>

// Externe USB-Write Funktion aus stdio_usb.c (gemeinsame Implementierung!)
extern int usb_write_bytes_public(const char *buf, int len);

// ============================================================================
// Externe Symbole aus dem Linker-Skript
// ============================================================================
extern char _bss_end;      // Ende von .bss (Start des Heap)
extern char _stack_top;    // Ende des SRAM (Stack-Top)

// ============================================================================
// _write() - Low-level write syscall
// ============================================================================
// Wird von write() aufgerufen - nutzt die GLEICHE USB-Funktion wie printf!
int _write(int fd, char *ptr, int len) {
    (void)fd;  // Ignoriere File-Descriptor
    return usb_write_bytes_public(ptr, len);
}

// ============================================================================
// _write_r() - Reentrant version (für newlib printf)
// ============================================================================
int _write_r(struct _reent *r, int fd, const void *ptr, int len) {
    (void)r;  // Ignoriere reent struct
    return _write(fd, (char*)ptr, len);
}


// ============================================================================
// _sbrk() - Für malloc/free
// ============================================================================
// Erweitert den Heap um 'incr' Bytes
void *_sbrk(int incr) {
    static char *heap_ptr = NULL;
    char *old_heap_ptr;

    // Beim ersten Aufruf: Heap startet nach .bss
    if (heap_ptr == NULL) {
        heap_ptr = &_bss_end;
    }

    old_heap_ptr = heap_ptr;

    // Neuer Heap-Pointer
    char *new_heap_ptr = heap_ptr + incr;

    // Check: Heap kollidiert nicht mit Stack
    // Lasse 1KB Puffer zwischen Heap und Stack
    if (new_heap_ptr >= ((char*)&_stack_top - 1024)) {
        errno = ENOMEM;  // Out of memory
        return (void*)-1;
    }

    heap_ptr = new_heap_ptr;
    return (void*)old_heap_ptr;
}

// ============================================================================
// _exit() - Programm beenden
// ============================================================================
// Wird von exit() aufgerufen
void _exit(int status) {
    (void)status;

    // Endless loop mit Wait-For-Interrupt (Strom sparen)
    while(1) {
        __asm__ volatile ("wfi");
    }
}

// ============================================================================
// _kill() - Signal senden (nicht implementiert auf bare-metal)
// ============================================================================
int _kill(int pid, int sig) {
    (void)pid;
    (void)sig;
    errno = EINVAL;
    return -1;
}

// ============================================================================
// _getpid() - Prozess-ID holen (immer 1 auf bare-metal)
// ============================================================================
int _getpid(void) {
    return 1;
}

// ============================================================================
// _fstat() - File-Status (nur für stdout/stderr)
// ============================================================================
int _fstat(int fd, struct stat *st) {
    (void)fd;
    st->st_mode = S_IFCHR;  // Character device
    return 0;
}

// ============================================================================
// _isatty() - Ist es ein Terminal? (stdout/stderr = ja)
// ============================================================================
int _isatty(int fd) {
    return (fd <= 2) ? 1 : 0;  // stdin/stdout/stderr sind TTY
}

// ============================================================================
// _close() - Datei schließen (nicht implementiert)
// ============================================================================
int _close(int fd) {
    (void)fd;
    return -1;
}

// ============================================================================
// _lseek() - File-Position ändern (nicht implementiert)
// ============================================================================
int _lseek(int fd, int offset, int whence) {
    (void)fd;
    (void)offset;
    (void)whence;
    return -1;
}

// ============================================================================
// _read() - Lesen von stdin (nicht implementiert)
// ============================================================================
int _read(int fd, char *ptr, int len) {
    (void)fd;
    (void)ptr;
    (void)len;
    return -1;
}

// ============================================================================
// __getreent() - Thread-lokaler Speicher für newlib
// ============================================================================
// Auf Single-Thread bare-metal: Einfach globalen _reent nutzen
struct _reent *__getreent(void) {
    return _impure_ptr;  // Globaler newlib reent struct
}
