/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_0214b6a0 from https://github.com/RonyxDumb/mkds src/arm9/0214b6a0_func_0214b6a0.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned long u32;
extern void MIi_CpuCopy32(register const void *srcp, register void *destp, register u32 size);
typedef void (*MIDmaCallback)(void *);
extern void MI_DmaCopy32Async(u32 dmaNo, const void *src, void *dest, u32 size, MIDmaCallback callback, void *arg);
extern void GX_LoadBGExtPltt(void *src, u32 offset, u32 size);
static inline void GXi_DmaCopy32Async(u32 dmaNo, const void *src, void *dest, u32 size, MIDmaCallback callback, void *arg) {
    if (dmaNo != -1) {
        MI_DmaCopy32Async(dmaNo, src, dest, size, callback, arg);
    } else {
        MIi_CpuCopy32(src, dest, size);
    }
}
extern u32 data_02145e14;
extern u32 data_02145e10;
extern u32 data_02138be8;

/* Library function: copies a background extended palette of the main screen to VRAM. */
#pragma thumb off
void GX_LoadBGExtPltt(void *src, u32 offset, u32 size) {
    GXi_DmaCopy32Async(data_02138be8, src, (void *) (data_02145e14 + offset - data_02145e10), size, ((void *) 0),
                       ((void *) 0));
}
