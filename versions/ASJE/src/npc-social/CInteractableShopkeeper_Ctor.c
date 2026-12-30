/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern u8 IInteractable_vtable;
extern u8 CInteractableShopkeeper_vtable;
extern void *gState;

/* Creates the shopkeeper actions: build for NPC 0x2C, else buy; resale of bars to NPC 0x2C, gourds to 0x30 and
 * ship parts to 0x33. */
void CInteractableShopkeeper_Ctor(void *self, CActor *owner) {
    u8 *bytes = (u8 *) self;
    s32 i;
    s32 action;
    u8 *slot;
    u8 *state;

    *(u8 **) bytes          = &IInteractable_vtable;
    *(void **) (bytes + 4)  = owner;
    *(s32 *) (bytes + 8)    = 0;
    *(s32 *) (bytes + 0xC)  = 0;
    *(s32 *) (bytes + 0x14) = 0;
    bytes[0x1C]             = 1;
    *(u8 **) bytes          = &CInteractableShopkeeper_vtable;
    if (owner->id == 0x2C) {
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
        bytes[*(s32 *) (bytes + 0xc) + 0x10] = 0x2C;
        *(s32 *) (bytes + 0xc) += 1;
        *(s32 *) (bytes + 8) += 1;
    } else {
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
        bytes[*(s32 *) (bytes + 0xc) + 0x10] = 0x2B;
        *(s32 *) (bytes + 0xc) += 1;
        *(s32 *) (bytes + 8) += 1;
    }
    if (owner->id == 0x33) {
        state = *(u8 **) &gState;
        if (state[0x27] >= 0xA) {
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
            bytes[*(s32 *) (bytes + 0xc) + 0x10] = 0x42;
            *(s32 *) (bytes + 0xc) += 1;
            *(s32 *) (bytes + 8) += 1;
        }
        state = *(u8 **) &gState;
        if (state[0x27] < 1) {
            return;
        }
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
        bytes[*(s32 *) (bytes + 0xc) + 0x10] = 0x41;
        *(s32 *) (bytes + 0xc) += 1;
        *(s32 *) (bytes + 8) += 1;
        return;
    }
    if (owner->id == 0x30) {
        state = *(u8 **) &gState;
        if (state[0x26] >= 0xA) {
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
            bytes[*(s32 *) (bytes + 0xc) + 0x10] = 0x44;
            *(s32 *) (bytes + 0xc) += 1;
            *(s32 *) (bytes + 8) += 1;
        }
        state = *(u8 **) &gState;
        if (state[0x26] < 1) {
            return;
        }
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
        bytes[*(s32 *) (bytes + 0xc) + 0x10] = 0x43;
        *(s32 *) (bytes + 0xc) += 1;
        *(s32 *) (bytes + 8) += 1;
        return;
    }
    if (owner->id != 0x2C) {
        return;
    }
    state = *(u8 **) &gState;
    if (state[0x24] >= 0xA) {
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
        bytes[*(s32 *) (bytes + 0xc) + 0x10] = 0x46;
        *(s32 *) (bytes + 0xc) += 1;
        *(s32 *) (bytes + 8) += 1;
    }
    state = *(u8 **) &gState;
    if (state[0x24] < 1) {
        return;
    }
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
    bytes[*(s32 *) (bytes + 0xc) + 0x10] = 0x45;
    *(s32 *) (bytes + 0xc) += 1;
    *(s32 *) (bytes + 8) += 1;
}
