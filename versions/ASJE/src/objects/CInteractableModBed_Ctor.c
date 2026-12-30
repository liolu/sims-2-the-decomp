/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u8 IInteractableMonthly_vtable;
extern u8 IPocketable_vtable;
extern u8 CInteractableModBed_vtable;
extern u8 data_02134214;
extern u8 gState;
M2C_UNK IInteractablePlaceable_Ctor(void *, s32, s32, s32);
void *ObjectDef_GetObject(void *);

/* Creates the "Mod Bed" (0xB3) or the tanning bed (0xB6), with the use action (0) if State flag 0x20 is off. */
void *CInteractableModBed_Ctor(void *self, s32 owner, void *objectId) {
    u8 *bytes;
    s32 slot;
    s32 moved;
    u8 *entry;
    u32 stateFlags;

    bytes = (u8 *) self;
    IInteractablePlaceable_Ctor(self, owner, 0, 0);
    *(void **) bytes          = &IInteractableMonthly_vtable;
    *(void **) (bytes + 0x4C) = &IPocketable_vtable;
    *(void **) (bytes + 0x50) = objectId;
    *(s32 *) (bytes + 0x54)   = *(s16 *) ((u8 *) ObjectDef_GetObject(objectId) + 0xE);
    *(u8 *) (bytes + 0x58)    = 0;
    *(u8 *) (bytes + 0x59)    = 1;
    *(void **) bytes          = &CInteractableModBed_vtable;
    *(void **) (bytes + 0x4C) = &data_02134214;
    stateFlags                = **(u32 **) &gState;
    if ((stateFlags & 0x20) == 0) {
        slot = *(s32 *) (bytes + 0x8);
        if (slot > *(s32 *) (bytes + 0xc)) {
            do {
                entry = bytes + (slot - 1);
                moved = entry[0x10];
                entry = bytes + slot;
                slot -= 1;
                entry[0x10] = moved;
            } while (slot > *(s32 *) (bytes + 0xc));
        }
        bytes[*(s32 *) (bytes + 0xc) + 0x10] = 0;
        *(s32 *) (bytes + 0xc)               = *(s32 *) (bytes + 0xc) + 1;
        *(s32 *) (bytes + 0x8)               = *(s32 *) (bytes + 0x8) + 1;
    }
    return self;
}
