/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 gBrochureStockImages;
extern void *gState;

void IInteractable_RemoveAction(void *p, s32 k);
void ModelRes_SetImage(void *p, void *q);
void TexImage_LoadRawWithPalette(void *p, u16 a, s32 b, s32 c, s32 d);
void TexImage_Dtor(void *p);
void TexImage_Ctor(void *p, s32 k);

/* Action 0x3D "Restock": puts back 12 brochures (State +0x44C5), changes the rack texture and replaces the action
 * with "Fully Stocked" (0x3E). */
s32 CInteractableBrochureRack_DoAction(u8 *self, s32 action) {
    u8 texImage[0x28];
    s32 slot;
    u8 stock;
    u8 moved;
    u8 *entry;

    if (*(u8 *) (self + action + 0x10) == 0x3D) {
        ((GameState *) gState)->unk_44C5 = 12;
        stock                            = ((GameState *) gState)->unk_44C5;
        TexImage_Ctor(texImage, 0xFFFF);
        TexImage_LoadRawWithPalette(texImage, *(u16 *) ((u8 *) &gBrochureStockImages + (stock * 2)), 0x40, 0x40, 4);
        ModelRes_SetImage((u8 *) ((u8 *) ((CInteractableBrochureRack *) self)->actor) + 0x1A4, texImage);
        TexImage_Dtor(texImage);
        IInteractable_RemoveAction(self, 0x3D);
        slot = ((CInteractableBrochureRack *) self)->actionCount;
        if (slot > ((CInteractableBrochureRack *) self)->insertIndex) {
            do {
                entry = self + (slot - 1);
                moved = entry[0x10];
                entry = self + slot;
                slot -= 1;
                entry[0x10] = moved;
            } while (slot > ((CInteractableBrochureRack *) self)->insertIndex);
        }
        *(u8 *) (self + ((CInteractableBrochureRack *) self)->insertIndex + 0x10) = 0x3E;
        ((CInteractableBrochureRack *) self)->insertIndex = ((CInteractableBrochureRack *) self)->insertIndex + 1;
        ((CInteractableBrochureRack *) self)->actionCount = ((CInteractableBrochureRack *) self)->actionCount + 1;
        return 4;
    }
    return 0;
}
