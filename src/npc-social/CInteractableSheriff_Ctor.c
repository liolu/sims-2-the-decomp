/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 IInteractable_vtable;
extern u8 CInteractableSheriff_vtable;
extern u8 gState;
extern s32 Npc_HasQuest(void *, s32, s32);

/* Creates the sheriff actions: sell 10 or 1 badge depending on the stock at State +0x25, and pay bail (0x5F) if
 * quest 0x89C is active. */
void *CInteractableSheriff_Ctor(void *self, s32 owner) {
    u8 *bytes;
    s32 i;
    s32 action;
    u8 *slot;
    u8 *state;

    bytes                   = (u8 *) self;
    *(u8 **) bytes          = &IInteractable_vtable;
    *(s32 *) (bytes + 4)    = owner;
    *(s32 *) (bytes + 8)    = 0;
    *(s32 *) (bytes + 0xc)  = 0;
    *(s32 *) (bytes + 0x14) = 0;
    bytes[0x1c]             = 1;
    *(u8 **) bytes          = &CInteractableSheriff_vtable;
    state                   = *(u8 **) &gState;
    if (state[0x25] >= 0xa) {
        i = *(s32 *) (bytes + 8);
        if (i > *(s32 *) (bytes + 0xc)) {
            do {
                slot   = bytes + (i - 1);
                action = slot[0x10];
                slot   = bytes + i;
                i -= 1;
                slot[0x10] = action;
            } while (i > *(s32 *) (bytes + 0xc));
        }
        bytes[*(s32 *) (bytes + 0xc) + 0x10] = 0x40;
        *(s32 *) (bytes + 0xc) += 1;
        *(s32 *) (bytes + 8) += 1;
    }
    state = *(u8 **) &gState;
    if (state[0x25] >= 1) {
        i = *(s32 *) (bytes + 8);
        if (i > *(s32 *) (bytes + 0xc)) {
            do {
                slot   = bytes + (i - 1);
                action = slot[0x10];
                slot   = bytes + i;
                i -= 1;
                slot[0x10] = action;
            } while (i > *(s32 *) (bytes + 0xc));
        }
        bytes[*(s32 *) (bytes + 0xc) + 0x10] = 0x3f;
        *(s32 *) (bytes + 0xc) += 1;
        *(s32 *) (bytes + 8) += 1;
    }
    if (Npc_HasQuest(*(u8 **) &gState + 0x21dc, 0x89c, -1) != 0) {
        i = *(s32 *) (bytes + 8);
        if (i > *(s32 *) (bytes + 0xc)) {
            do {
                slot   = bytes + (i - 1);
                action = slot[0x10];
                slot   = bytes + i;
                i -= 1;
                slot[0x10] = action;
            } while (i > *(s32 *) (bytes + 0xc));
        }
        bytes[*(s32 *) (bytes + 0xc) + 0x10] = 0x5f;
        *(s32 *) (bytes + 0xc) += 1;
        *(s32 *) (bytes + 8) += 1;
    }
    return bytes;
}
