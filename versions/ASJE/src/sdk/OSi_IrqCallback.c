/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_02077360 from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/os/os_irqwait.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef volatile u32 vu32;
typedef struct UnkIrqCallbackInfo {
    void (*func)(void *);
    u32 enable;
    void *arg;
} UnkIrqCallbackInfo;
extern u8 gScreen[];
extern UnkIrqCallbackInfo data_02145e40[8];
extern u16 data_02138bec[8];
extern u32 OS_DisableIrqMask(u32 mask);

/* Library function: calls the registered callback of an interrupt source. */
void OSi_IrqCallback(int index) {
    u32 mask             = 1 << data_02138bec[index];
    void (*func)(void *) = data_02145e40[index].func;

    data_02145e40[index].func = 0;
    if (func != 0) {
        func(data_02145e40[index].arg);
    }

    (*(vu32 *) ((u32) gScreen + 0x3FF8)) |= mask;

    if (!data_02145e40[index].enable) {
        OS_DisableIrqMask(mask);
    }
}
