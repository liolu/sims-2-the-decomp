/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_0210e6f8 from https://github.com/sturmds/advance-wars-dual-strike-decomp src/sdk/os/func_0210e6f8.c (license: CC0-1.0),
 * reused by tools/donor_match.py */
extern void OSi_SetExContext(void);
extern void OSi_DisplayExContext(void);

/* Library function: reads and displays the processor context. */
// clang-format off
asm void OSi_GetAndDisplayContext(void)
{
    stmdb sp!, {lr}
    bl OSi_SetExContext
    bl OSi_DisplayExContext
    ldmia sp!, {lr}
    bx lr
}
// clang-format on
