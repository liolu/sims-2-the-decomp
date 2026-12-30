/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_02147cd8 from https://github.com/RonyxDumb/mkds src/arm9/02147cd8_func_02147cd8.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned short int u16;
typedef unsigned long u32;
typedef unsigned long long int u64;
typedef signed long s32;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile u64 vu64;
typedef vu16 REGType16v;
typedef vu32 REGType32v;
typedef vu64 REGType64v;
typedef s32 fx32;
extern fx32 Music_HwDivide(fx32 num, fx32 mod);

/* Divides num by mod with the DS hardware divider, waits for the end and returns the 32-bit quotient; helper of
 * the tempo computation. */
#pragma thumb off
#pragma thumb off
/* Divides numerator by divisor with the DS hardware divider, waits for it and returns the 32-bit quotient; tempo
 * computation helper. */
fx32 Music_HwDivide(fx32 numerator, fx32 divisor) {
    (*(REGType16v *) 0x4000280)                  = 0x0;
    *(REGType32v *) &(*(REGType64v *) 0x4000290) = (u32) numerator;
    (*(REGType64v *) 0x4000298)                  = (u32) divisor;
    while ((*(REGType16v *) 0x4000280) & 0x8000) {
    }
    return (fx32) (*(REGType32v *) &(*(REGType64v *) 0x40002A0));
}
