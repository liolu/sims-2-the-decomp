/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VC0 {
    virtual void f0();
    virtual M2C_UNK f1();
};

struct Entry {
    u16 *def;
    u8 *obj;
    s32 x;
    s32 y;
    s32 pad;
};

extern "C" M2C_UNK CActorSprite_SetResource(...);
extern "C" M2C_UNK CActorSprite_SetPriority(...);
extern "C" void *CActorSprite_CtorAlloc(...);
extern "C" void *Mem_New(...);
extern "C" M2C_UNK CActorSprite_SetPaletteSlot(...);
extern "C" u8 data_021172b0[];

/* Destroys the sprites of hand oldHand and creates those of the 10 cards of hand newHand at their positions. */
extern "C" void CPirateCards_SwitchHandSprites(void *self, Entry *oldHand, Entry *newHand) {
    volatile s32 fr[2];
    u8 i;
    void *sprite;
    u16 t;
    s32 v;

    for (i = 0; i < 10; i++) {
        sprite = oldHand[i].obj;
        if (sprite != NULL) {
            if (sprite != NULL) {
                ((VC0 *) sprite)->f1();
            }
            oldHand[i].obj = 0;
        }
        if (newHand[i].def != NULL) {
            sprite = Mem_New(0x74, 0, 4);
            if (sprite != NULL) {
                sprite = CActorSprite_CtorAlloc(sprite, 0);
            }
            newHand[i].obj = (u8 *) sprite;
            t              = *newHand[i].def;
            if (t >= 9 && t <= 0x10) {
                CActorSprite_SetPaletteSlot(newHand[i].obj, 2);
            } else {
                CActorSprite_SetPaletteSlot(newHand[i].obj, 1);
            }
            CActorSprite_SetResource(newHand[i].obj, data_021172b0 + (*newHand[i].def * 8));
            CActorSprite_SetPriority(newHand[i].obj, 1);
            v                                = newHand[i].x;
            fr[0]                            = v;
            *(s32 *) (newHand[i].obj + 0x50) = v;
            v                                = newHand[i].y;
            fr[1]                            = v;
            *(s32 *) (newHand[i].obj + 0x54) = v;
        }
    }
}
