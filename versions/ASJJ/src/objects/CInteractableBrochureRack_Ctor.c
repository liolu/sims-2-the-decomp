/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern M2C_UNK IInteractable_vtable;
extern M2C_UNK CInteractableBrochureRack_vtable;
extern M2C_UNK gState;

/* Creates the brochure rack: "Restock"(0x3D) if fewer than 12 brochures are left (State +0x44C5), otherwise"Fully
 * Stocked" (0x3E). */
void CInteractableBrochureRack_Ctor(u8 *self, s32 owner) {
    u8 *stockBase;
    s32 moved;
    s32 slot;
    u8 *entry;

    ((CInteractableBrochureRack *) self)->vtable           = &IInteractable_vtable;
    *(s32 *) (self + 4)                                    = owner;
    ((CInteractableBrochureRack *) self)->actionCount      = 0;
    ((CInteractableBrochureRack *) self)->insertIndex      = 0;
    ((CInteractableBrochureRack *) self)->savedActionCount = 0;
    ((CInteractableBrochureRack *) self)->unk_1C           = 1;
    ((CInteractableBrochureRack *) self)->vtable           = &CInteractableBrochureRack_vtable;
    stockBase                                              = *(u8 **) &gState + 0x4000;
    if (stockBase[0x4c5] < 12) {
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
        *(s8 *) (self + ((CInteractableBrochureRack *) self)->insertIndex + 0x10) = 0x3D;
        ((CInteractableBrochureRack *) self)->insertIndex = ((CInteractableBrochureRack *) self)->insertIndex + 1;
        ((CInteractableBrochureRack *) self)->actionCount = ((CInteractableBrochureRack *) self)->actionCount + 1;
    } else {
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
        *(s8 *) (self + ((CInteractableBrochureRack *) self)->insertIndex + 0x10) = 0x3E;
        ((CInteractableBrochureRack *) self)->insertIndex = ((CInteractableBrochureRack *) self)->insertIndex + 1;
        ((CInteractableBrochureRack *) self)->actionCount = ((CInteractableBrochureRack *) self)->actionCount + 1;
    }
}
