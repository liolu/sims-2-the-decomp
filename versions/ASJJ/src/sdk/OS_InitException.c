/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* OS_InitException from https://github.com/sturmds/advance-wars-dual-strike-decomp src/sdk/os/os_init_exception.c (license:
 * CC0-1.0), reused by tools/donor_match.py */
typedef unsigned int u32;
typedef volatile u32 vu32;
extern u32 data_02145d84;
extern u32 data_02145d8c;
extern void OSi_ExceptionHandler(void);
extern u32 OS_GetConsoleType(void);

/* Library function: initializes exception handling. */
void OS_InitException(void) {
    u32 userHandler = (*(vu32 *) 0x027ffd9c);
    vu32 *dtcm      = (vu32 *) 0x27e3000;

    if (userHandler >= 0x02600000 && userHandler < 0x02800000) {
        data_02145d8c = userHandler;
    } else {
        data_02145d8c = 0;
    }
    if (data_02145d8c == 0 || (OS_GetConsoleType() & 0x40000000) == 0) {
        (*(vu32 *) 0x027ffd9c) = (u32) OSi_ExceptionHandler;
        dtcm[0xfdc / 4]        = (u32) OSi_ExceptionHandler;
    }
    data_02145d84 = 0;
}
