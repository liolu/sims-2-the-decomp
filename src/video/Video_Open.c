/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
#include "nds_regs.h"

extern s32 Mem_AllocRaw(s32, s32, s32);
extern void String_Append(void *, void *);
extern void Sound_ReserveVideoChannels();
extern void FS_ConvertPathToFileID(void *, void *);
extern void RADSetMemory(void *, void *);
extern void *BinkOpen_FromFileId(void *, s32);
extern s32 G2_GetBG3ScrPtr();
extern s32 G2_GetBG2ScrPtr();
extern void MIi_CpuClearFast(s32, s32, s32);
extern u8 data_021319b8;
extern u8 Video_FreeCallback;
extern u8 Video_AllocCallback;

typedef struct {
    u8 obj[8];
    u8 key[8];
    volatile s32 w[6];
    u8 tmp[0x80];
} Fr;

/* Opens the Bink video whose name is at params+4, adding the ".bik" extension. */
s32 Video_Open(void *player, void *params) {
    Fr f;
    u8 *a0      = (u8 *) player;
    u8 *options = (u8 *) params;
    u8 *p;
    s32 v;
    s32 z;

    f.key[0] = data_021319b8;
    f.key[1] = (&data_021319b8)[1];
    f.key[2] = (&data_021319b8)[2];
    f.key[3] = (&data_021319b8)[3];
    f.key[4] = (&data_021319b8)[4];
    f.key[5] = (&data_021319b8)[5];
    f.tmp[0] = 0;
    String_Append(f.tmp, ((VideoParams *) options)->path);
    String_Append(f.tmp, f.key);
    FS_ConvertPathToFileID(f.obj, f.tmp);
    RADSetMemory(&Video_AllocCallback, &Video_FreeCallback);
    Sound_ReserveVideoChannels();
    *(s32 *) (a0 + 8) = 0;
    if (((VideoParams *) options)->hasAlpha == 1) {
        *(s32 *) (a0 + 8) = *(s32 *) (a0 + 8) | 0x100000;
    }
    a0[1]                  = options[0xD];
    *(void **) (a0 + 0x10) = BinkOpen_FromFileId(f.obj, *(s32 *) (a0 + 8) | 0x08000000);
    *(s32 *) (a0 + 0x20)   = **(s32 **) (a0 + 0x10);
    *(s32 *) (a0 + 0x24)   = *(s32 *) (*(u8 **) (a0 + 0x10) + 4);
    if (a0[3] != 1) {
        v                    = 0x100000;
        f.w[0]               = v;
        f.w[2]               = v;
        *(s32 *) (a0 + 0x40) = v;
        v                    = 0xC0000;
        f.w[1]               = v;
        f.w[3]               = v;
        *(s32 *) (a0 + 0x44) = v;
    }
    a0[2]                = options[0xE];
    z                    = 0;
    *(u32 *) (a0 + 0x14) = *(u32 *) (options + 8);
    *(s32 *) (a0 + 0xC)  = *(s32 *) options;
    a0[4]                = z;
    a0[0]                = options[0xC];
    if (a0[0] == 1) {
        *(s32 *) (a0 + 8)    = *(s32 *) (a0 + 8) | 0x80000000;
        *(s32 *) (a0 + 0x18) = HW_LCDC_VRAM;
        f.w[4]               = z;
        MIi_CpuClearFast(f.w[4], *(s32 *) (a0 + 0x18), 0x40000);
        *(s32 *) REG_DISPCNT = 0x60000;
    } else {
        switch (((VideoParams *) options)->bgLayer) {
            case 0:
            case 1:
                break;
            case 2:
                *(s32 *) (a0 + 0x1C) = G2_GetBG2ScrPtr();
                break;
            case 3:
                *(s32 *) (a0 + 0x1C) = G2_GetBG3ScrPtr();
                break;
        }
        *(s32 *) (a0 + 0x18) = Mem_AllocRaw(0x18000, 3, 4);
        z                    = 0;
        f.w[5]               = z;
        MIi_CpuClearFast(f.w[5], *(s32 *) (a0 + 0x18), 0x18000);
    }
    a0[5] = options[0x10];
    return *(void **) (a0 + 0x10) != NULL ? 1 : 0;
}
