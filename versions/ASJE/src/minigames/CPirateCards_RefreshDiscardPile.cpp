/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VC0 {
    virtual void f0();
    virtual M2C_UNK f1();
};

extern "C" M2C_UNK CActorSprite_SetResource(...);
extern "C" M2C_UNK CActorSprite_SetPriority(...);
extern "C" void *CActorSprite_CtorAlloc(...);
extern "C" u16 **CListManager_GetTail(...);
extern "C" void *Mem_New(...);
extern "C" M2C_UNK CActorSprite_SetPaletteSlot(...);
extern "C" u8 data_02117688[];

/* Recreates the sprite of the top card of the discard pile (list +0x58) at (0xD0, 5) and sets state +0x2F0 to 1. */
extern "C" void CPirateCards_RefreshDiscardPile(void *self) {
    u16 *topCard;
    volatile s32 fr[4];
    u16 temp_r0_2;
    void *temp_r0;
    void *var_r0;

    temp_r0 = ((CPirateCards *) self)->discardSprite;
    if (temp_r0 != NULL) {
        if (temp_r0 != NULL) {
            ((VC0 *) (temp_r0))->f1();
        }
        ((CPirateCards *) self)->discardSprite = 0;
    }
    if (CListManager_GetTail((u8 *) self + 0x58) != NULL) {
        var_r0 = Mem_New(0x74, 0, 4);
        if (var_r0 != NULL) {
            var_r0 = CActorSprite_CtorAlloc(var_r0, 0);
        }
        ((CPirateCards *) self)->discardSprite = var_r0;
        topCard                                = *CListManager_GetTail((u8 *) self + 0x58);
        if (topCard != NULL) {
            temp_r0_2 = *topCard;
            if (((u32) temp_r0_2 >= 9U) && ((u32) temp_r0_2 <= 0x10U)) {
                CActorSprite_SetPaletteSlot(((CPirateCards *) self)->discardSprite, 2);
            } else {
                CActorSprite_SetPaletteSlot(((CPirateCards *) self)->discardSprite, 1);
            }
            CActorSprite_SetResource(((CPirateCards *) self)->discardSprite, data_02117688 + (*topCard * 8));
            CActorSprite_SetPriority(((CPirateCards *) self)->discardSprite, 1);
            fr[0]                                                          = 0xD0000;
            fr[2]                                                          = 0xD0000;
            M2C_FIELD(((CPirateCards *) self)->discardSprite, s32 *, 0x50) = 0xD0000;
            fr[1]                                                          = 0x5000;
            fr[3]                                                          = 0x5000;
            M2C_FIELD(((CPirateCards *) self)->discardSprite, s32 *, 0x54) = 0x5000;
        }
    }
    ((CPirateCards *) self)->phase = 1;
}
