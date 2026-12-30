/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_020ee810 from projets/sims-2-the/src/donor/func_020ee810.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef unsigned int u32;
typedef void (*ModeCallback)(void);
typedef struct Mode {
    u32 unknown_00;
    void *resource;
    u32 unknown_08;
    ModeCallback callback_0c;
    u32 unknown_10;
    ModeCallback callback_14;
    u32 unknown_18;
    ModeCallback callback_1c;
    u8 unknown_20[0x34];
} Mode;
extern void MIi_CpuClear32(u32 value, void *destination, u32 size);
extern ModeCallback data_021385ac;
extern ModeCallback data_021385b0;
extern ModeCallback data_021385b4;

/* Prepares a 0x54-byte 3D render object for the model resource: all zero, then the three default animation blend
 * functions. */
void NNS_G3dRenderObjInit(Mode *renderObj, void *resource) {
    volatile u32 clearValue = 0;

    MIi_CpuClear32(clearValue, renderObj, 0x54);
    renderObj->callback_0c = data_021385b4;
    renderObj->callback_14 = data_021385b0;
    renderObj->callback_1c = data_021385ac;
    renderObj->resource    = resource;
}
