#include "m2c.h"
#include "nds_regs.h"

M2C_UNK BinkPause();
M2C_UNK radfree();
M2C_UNK BinkAudio_Close();
M2C_UNK memset();

typedef struct Func020DC614Track {
    u8 unk_000[0x1C];
    void (*unk_01C)(struct Func020DC614Track *);
    u8 unk_020[0xC];
    void *unk_02C;
    u8 unk_030[0xC];
    void *unk_03C;
    u8 unk_040[0x13C];
} Func020DC614Track;

typedef struct Func020DC614Stream {
    u8 unk_00[0x14];
    void (*unk_14)(struct Func020DC614Stream *);
} Func020DC614Stream;

typedef struct Func020DC614Obj {
    u8 unk_000[0x20];
    s32 unk_020;
    u8 unk_024[0xC4];
    void *unk_0E8;
    u8 unk_0EC[4];
    Func020DC614Stream unk_0F0;
    u8 unk_108[0x12C];
    void *unk_234;
    u8 unk_238[0xB0];
    u32 unk_2E8;
    u8 unk_2EC[4];
    Func020DC614Track *unk_2F0;
    u8 unk_2F4[0x90];
    void *unk_384;
} Func020DC614Obj;

/* Closes a Bink video: pauses it, closes the sound tracks and the file, frees the buffers then the structure. */
void BinkClose(void *bink) {
    Func020DC614Obj *obj = bink;
    Func020DC614Track *track;
    s32 offset;
    u32 i;
    s32 flag;

    if (obj == NULL) {
        return;
    }
    BinkPause(obj, 1);
    i = 0;
    if (i < obj->unk_2E8) {
        offset = 0;
        do {
            track = (Func020DC614Track *) ((u8 *) obj->unk_2F0 + offset);
            track->unk_01C(track);
            track = (Func020DC614Track *) ((u8 *) obj->unk_2F0 + offset);
            BinkAudio_Close(track->unk_03C);
            track = (Func020DC614Track *) ((u8 *) obj->unk_2F0 + offset);
            if (track->unk_02C != NULL) {
                radfree(track->unk_02C);
            }
            i++;
            offset += sizeof(Func020DC614Track);
        } while (i < obj->unk_2E8);
    }
    if (obj->unk_0E8 != NULL) {
        flag = obj->unk_020 & REG_DISPCNT;
        if (flag == 0) {
            radfree(obj->unk_0E8, flag);
        }
    } else {
        obj->unk_0F0.unk_14(&obj->unk_0F0);
        radfree(obj->unk_234);
    }
    if (obj->unk_384 != NULL) {
        radfree(obj->unk_384);
    }
    memset(obj, 0, sizeof(Func020DC614Obj));
    radfree(obj);
}
