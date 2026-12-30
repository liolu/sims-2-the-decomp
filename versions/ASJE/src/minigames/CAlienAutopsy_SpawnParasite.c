/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
typedef struct {
    s32 x;
    s32 y;
} Vec;

extern u8 data_ov000_0214e84c;
extern u32 gAngle360Deg;

void *Mem_New(s32, s32, s32);
void *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetPaletteSlot(void *, s32);
void CActorSprite_SetResource(void *, void *);
void CActorSprite_SetPriority(void *, s32);
s32 Random_GetUpTo(s32);
s32 Random_GetRange(s32, s32);
void CAlienAutopsy_PickParasiteTarget(u8 *, s32);

/* Creates a parasite on a screen edge in the first of the 8 free slots (+0x58, 0x18 bytes each); returns its
 * index, or 8 if all are full. */
s32 CAlienAutopsy_SpawnParasite(u8 *self) {
    s32 scratchA[13];
    s32 scratchB[13];
    s32 i;
    u8 *e;
    u8 *slotPtr;
    void *sprite;
    s32 value;
    s32 zeroValue;

    slotPtr = self;
    for (i = 0; i < 8; i++) {
        if (*(s32 *) (slotPtr + 0x58) == 0) {
            e      = self + 0x58 + i * 0x18;
            sprite = Mem_New(0x74, 0, 4);
            if (sprite != 0) {
                sprite = CActorSprite_CtorAlloc(sprite, 0);
            }
            *(void **) e = sprite;
            CActorSprite_SetPaletteSlot(*(void **) e, 0xa);
            CActorSprite_SetResource(*(void **) e, &data_ov000_0214e84c);
            *(u32 *) (*(u8 **) e + 4) |= 0x10;
            CActorSprite_SetPriority(*(void **) e, 2);
            value                       = Random_GetUpTo((u16) gAngle360Deg);
            ((Vec *) &scratchA[0])->x   = value;
            ((Vec *) &scratchB[0])->x   = value;
            ((Parasite *) e)->angle     = value;
            ((Parasite *) e)->turnTimer = 1;
            value                       = 0;
            ((Vec *) &scratchA[1])->x   = value;
            ((Vec *) &scratchB[1])->x   = value;
            ((Parasite *) e)->turnSpeed = value;
            value                       = Random_GetRange(0x1000, 0x1800);
            ((Vec *) &scratchA[2])->x   = value;
            ((Vec *) &scratchB[2])->x   = value;
            ((Parasite *) e)->speed     = value;
            if (Random_GetUpTo(1) != 0) {
                value                        = Random_GetRange(0, 0xc0) << 12;
                ((Vec *) &scratchA[3])->x    = value;
                ((Vec *) &scratchB[3])->x    = value;
                *(s32 *) (*(u8 **) e + 0x54) = value;
                value                        = Random_GetRange(-16, 16) << 12;
                ((Vec *) &scratchA[4])->x    = value;
                ((Vec *) &scratchB[4])->x    = value;
                *(s32 *) (*(u8 **) e + 0x50) = value;
                zeroValue                    = 0;
                ((Vec *) &scratchA[5])->x    = zeroValue;
                ((Vec *) &scratchB[5])->x    = zeroValue;
                sprite                       = *(void **) e;
                if (*(s32 *) ((u8 *) sprite + 0x50) < ((Vec *) &scratchA[5])->x) {
                    value                           = 0x10000;
                    ((Vec *) &scratchA[6])->x       = value;
                    ((Vec *) &scratchB[6])->x       = value;
                    *(s32 *) ((u8 *) sprite + 0x50) = *(s32 *) ((u8 *) sprite + 0x50) - 0x10000;
                } else {
                    value                           = 0x110000;
                    ((Vec *) &scratchA[7])->x       = value;
                    ((Vec *) &scratchB[7])->x       = value;
                    *(s32 *) ((u8 *) sprite + 0x50) = *(s32 *) ((u8 *) sprite + 0x50) + 0x110000;
                }
            } else {
                value                        = Random_GetRange(0, 0x100) << 12;
                ((Vec *) &scratchA[8])->x    = value;
                ((Vec *) &scratchB[8])->x    = value;
                *(s32 *) (*(u8 **) e + 0x50) = value;
                value                        = Random_GetRange(-16, 16) << 12;
                ((Vec *) &scratchA[9])->x    = value;
                ((Vec *) &scratchB[9])->x    = value;
                *(s32 *) (*(u8 **) e + 0x54) = value;
                zeroValue                    = 0;
                ((Vec *) &scratchA[10])->x   = zeroValue;
                ((Vec *) &scratchB[10])->x   = zeroValue;
                sprite                       = *(void **) e;
                if (*(s32 *) ((u8 *) sprite + 0x54) < ((Vec *) &scratchA[10])->x) {
                    value                           = 0x10000;
                    ((Vec *) &scratchA[11])->x      = value;
                    ((Vec *) &scratchB[11])->x      = value;
                    *(s32 *) ((u8 *) sprite + 0x54) = *(s32 *) ((u8 *) sprite + 0x54) - 0x10000;
                } else {
                    value                           = 0xd0000;
                    ((Vec *) &scratchA[12])->x      = value;
                    ((Vec *) &scratchB[12])->x      = value;
                    *(s32 *) ((u8 *) sprite + 0x54) = *(s32 *) ((u8 *) sprite + 0x54) + 0xd0000;
                }
            }
            CAlienAutopsy_PickParasiteTarget(self, i);
            return i & 0xff;
        }
        slotPtr += 0x18;
    }
    return 8;
}
