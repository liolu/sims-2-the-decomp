#include "m2c.h"
#include "nds_regs.h"

M2C_UNK BinkPause();
M2C_UNK radfree();
M2C_UNK BinkAudio_Close();
M2C_UNK memset();

/* Closes a Bink video: pauses it, closes the sound tracks and the file, frees the buffers then the structure. */
void BinkClose(void *bink) {
    s32 var_r4;
    u32 var_r5;

    if (bink == NULL) {
        return;
    }
    BinkPause(bink, 1);
    var_r5 = 0;
    {
        u32 nz   = (u32) M2C_FIELD(bink, u32 *, 0x2E8);
        u32 zero = 0;
        if (nz > zero) {
            var_r4 = 0;
            do {
                {
                    u8 *obj;
                    void *fp;
                    obj = (u8 *) (*(u8 **) ((u8 *) bink + 0x2F0)) + var_r4;
                    fp  = *(void **) (obj + 0x1C);
                    ((void (*)(void *)) fp)(obj);
                }
                BinkAudio_Close(M2C_FIELD((M2C_FIELD(bink, s32 *, 0x2F0) + var_r4), s32 *, 0x3C));
                if (M2C_FIELD((M2C_FIELD(bink, s32 *, 0x2F0) + var_r4), s32 *, 0x2C) != 0) {
                    radfree();
                }
                var_r5 += 1;
                var_r4 += 0x17C;
            } while (var_r5 < (u32) M2C_FIELD(bink, u32 *, 0x2E8));
        }
    }
    {
        s32 e8 = M2C_FIELD(bink, s32 *, 0xE8);
        s32 fl;
        if (e8 != 0) {
            fl = M2C_FIELD(bink, s32 *, 0x20) & REG_DISPCNT;
            if (fl == 0) {
                radfree(e8, fl);
            }
        } else {
            M2C_FIELD(bink, M2C_UNK(**)(void *), 0x104)(bink + 0xF0);
            radfree(M2C_FIELD(bink, void **, 0x234));
        }
    }
    if (M2C_FIELD(bink, s32 *, 0x384) != 0) {
        radfree();
    }
    memset(bink, 0, 0x388);
    radfree(bink);
}
