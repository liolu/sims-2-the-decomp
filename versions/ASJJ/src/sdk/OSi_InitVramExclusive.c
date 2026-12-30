/* compiler: 2.0/sp1p5 -O4,p -lang c99 -ipa file -inline on,noauto */
/* func_0200eb58 from projets/rayman-rr/src/donor/func_0200eb58.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned short int u16;
typedef unsigned long u32;
typedef signed long s32;
extern void OSi_InitVramExclusive(void);
extern u32 data_02145e4c;
extern u16 data_02145e50[9];

/* Library function: initializes the VRAM bank locks. */
#pragma thumb off
void OSi_InitVramExclusive(void) {
    s32 i;

    data_02145e4c = 0x0000;

    for (i = 0; i < 9; i++) {
        data_02145e50[i] = 0;
    }
}
