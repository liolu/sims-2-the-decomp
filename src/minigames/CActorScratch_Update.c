/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FuncOv013_02149bdcEnt {
    u8 unk_00[9];
    u8 state;
    u8 unk_0A[2];
} FuncOv013_02149bdcEnt;

typedef struct FuncOv013_02149bdcMgr {
    u8 unk_00[0x24];
    FuncOv013_02149bdcEnt ent[15];
    u16 count;
    u8 unk_DA[2];
    u8 unk_DC;
    u8 unk_DD;
    u16 unk_DE;
} FuncOv013_02149bdcMgr;

typedef struct FuncOv013_02149bdcObj {
    u8 unk_00[0xA];
    u16 idx;
    u8 unk_0C[0x3A];
    u16 tile;
    u8 unk_48[0x454];
    s32 timer;
    s32 state;
    s32 wait;
    s32 snd;
    FuncOv013_02149bdcMgr *mgr;
} FuncOv013_02149bdcObj;

void Sound_Stop(s32);
void Sound_Play(s32);
void IActorStylus_Update(FuncOv013_02149bdcObj *);

/* Scratch panel update: in state 2, erases the rest diagonally over 32 frames, then reports the panel as revealed
 * to the menu (+0x4AC). */
void CActorScratch_Update(FuncOv013_02149bdcObj *self) {
    s32 diagonal;
    s32 k;
    s32 x;
    s32 y;
    s32 column;
    u16 *pixels;

    if (self->state == 2) {
        if (self->snd != -1) {
            Sound_Stop(self->snd);
            self->snd = -1;
            Sound_Play(0x165);
        }
        diagonal = (0x20 - self->timer) * 2;
        for (k = 0; k <= 1; k++) {
            x = diagonal - 0x20;
            if (x > 0) {
                y = 0x1f;
            } else {
                y = diagonal;
                x = 0;
            }
            do {
                pixels = (u16 *) (((self->tile + (y >> 3) * 4 + (x >> 3)) << 5) + 0x6600000 + (y & 7) * 4);
                column = x & 7;
                pixels[column >> 2] &= ~(0xf << ((column & 3) * 4));
            } while (x++ < 0x1f && y-- != 0);
            diagonal++;
        }
        if (self->timer-- == 0) {
            self->state                     = 3;
            self->mgr->unk_DC               = 0;
            self->mgr->unk_DE               = 0xffff;
            self->mgr->ent[self->idx].state = 2;
            self->mgr->count++;
        }
    } else if (self->state == 1) {
        if (self->snd != -1) {
            self->wait--;
            if (self->wait == 0) {
                Sound_Stop(self->snd);
                self->snd = -1;
            }
        }
    }
    IActorStylus_Update(self);
}
