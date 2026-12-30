/* compiler: 1.2/sp2p3  */
/* func_020a2774 from eyeshield-21/src/auto/func_020a2774.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef signed char s8;
typedef unsigned short u16;
typedef long s32;
typedef unsigned long u32;

/* Library function: returns the index following arg1 in the VRAM transfer queue. */
u16 GetNextIndex_(void *arg0, s32 arg1) {
    return (u16) ((u32) (arg1 + 1) % (u32) (*(u32 *) ((s8 *) (arg0) + (4))));
}
