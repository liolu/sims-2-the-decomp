/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* __read_console from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/Runtime/src/console_io.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned long __file_handle;
extern int __read_console(__file_handle handle, unsigned char *buffer, int *count, void *ref);
// clang-format off
asm int sys_ReadChar(void);

/* MSL library function: reads from the text console. */
// clang-format on
int __read_console(__file_handle handle, unsigned char *buffer, int *count, void *ref) {
    unsigned long i, n;

    for (i = 0, n = *count; i < n; i++) {
        buffer[i] = sys_ReadChar();
        if (buffer[i] == '\r' || buffer[i] == '\n') {
            *count = i + 1;
            break;
        }
    }

    return 0;
}
