/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Ent {
    u8 a;
    u8 b;
} Ent;

typedef struct Res {
    u8 pad0[2];
    u16 id;
} Res;

typedef struct Sub {
    u8 cnt;
    u8 pad1[2];
    u8 frame;
    u8 pad4[4];
    Res *res;
    u16 id;
    u8 pad0e[2];
    s32 idx;
    s32 base;
} Sub;

typedef struct Obj {
    u8 pad0[4];
    u32 flags;
    u8 pad8[8];
    u32 lo : 28;
    u32 b28 : 1;
    u32 b29 : 1;
    u32 hi : 2;
    u8 pad14[4];
    Sub sub;
    u8 pad30[0x28];
    s32 x;
    s32 y;
} Obj;

Ent *RomBin_Get(u16);

/* Interprets the sprite script as byte pairs: image and duration, 0xFF end, 0xFE pause, 0xFD jump, 0xFC X offset,
 * 0xFB Y offset. */
void CActorSprite_RunAnimScript(Obj *self) {
    Sub *animState;
    Ent *tbl;
    Ent *command;
    s32 offset;
    int loop;
    volatile s32 t0;
    volatile s32 t1;
    volatile s32 t2;
    volatile s32 t3;

    animState = &self->sub;
    self->flags &= ~0x400000;
    tbl     = RomBin_Get(animState->id);
    command = &tbl[animState->idx];
    RomBin_Get(self->sub.res->id);
    loop = 1;
    do {
        if (command->a < 0xf1) {
            animState->frame = command->a;
            loop             = 0;
            animState->cnt   = command->b;
        } else {
            switch (command->a) {
                case 0xff:
                    loop = 0;
                    self->flags |= 0x400000;
                    break;
                case 0xfe:
                    loop           = 0;
                    animState->cnt = 1;
                    break;
                case 0xfd:
                    self->sub.idx = self->sub.base + command->b;
                    command       = &tbl[animState->idx];
                    break;
                case 0xfc:
                    if (self->b28) {
                        offset = (s8) -command->b;
                    } else {
                        offset = (s8) command->b;
                    }
                    t0 = offset << 16;
                    t2 = offset << 16;
                    self->x += offset << 16;
                    animState->idx++;
                    command = &tbl[animState->idx];
                    break;
                case 0xfb:
                    if (self->b29) {
                        offset = (s8) -command->b;
                    } else {
                        offset = (s8) command->b;
                    }
                    t1 = offset << 16;
                    t3 = offset << 16;
                    self->y += offset << 16;
                    animState->idx++;
                    command = &tbl[animState->idx];
                    break;
                case 0xf6:
                    animState->idx++;
                    command = &tbl[animState->idx];
                    break;
                case 0xf5:
                    break;
            }
        }
    } while (loop == 1);
}
