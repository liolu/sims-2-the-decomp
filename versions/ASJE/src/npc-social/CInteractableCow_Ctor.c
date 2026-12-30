/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

s32 State_GetFlag(s32, s32);
s32 Pocket_FindItem(u8 *, u32);
extern u8 IInteractable_vtable;
extern u8 CInteractableCow_vtable;
extern GameState *gState;

/* Creates the cow actions (NPC 0x35): tip, milk, gift, and take the bell if flag 0x25 is set and item 0x4D is not
 * in the pockets. */
u8 *CInteractableCow_Ctor(CInteractableCow *self, CActor *owner) {
    u8 *bytes = ((u8 *) self);
    s32 i;
    s32 action;
    u8 *slot;

    self->vtable           = &IInteractable_vtable;
    self->actor            = owner;
    self->actionCount      = 0;
    self->insertIndex      = 0;
    self->savedActionCount = 0;
    self->unk_1C           = 1;
    self->vtable           = &CInteractableCow_vtable;
    if (owner->id == 0x35) {
        i = self->actionCount;
        if (i > self->insertIndex) {
            do {
                slot   = bytes + (i - 1);
                action = slot[0x10];
                slot   = bytes + i;
                i -= 1;
                slot[0x10] = action;
            } while (i > self->insertIndex);
        }
        bytes[0x10 + self->insertIndex] = 0x59;
        self->insertIndex               = self->insertIndex + 1;
        self->actionCount               = self->actionCount + 1;

        i = self->actionCount;
        if (i > self->insertIndex) {
            do {
                slot   = bytes + (i - 1);
                action = slot[0x10];
                slot   = bytes + i;
                i -= 1;
                slot[0x10] = action;
            } while (i > self->insertIndex);
        }
        bytes[0x10 + self->insertIndex] = 0x5A;
        self->insertIndex               = self->insertIndex + 1;
        self->actionCount               = self->actionCount + 1;

        i = self->actionCount;
        if (i > self->insertIndex) {
            do {
                slot   = bytes + (i - 1);
                action = slot[0x10];
                slot   = bytes + i;
                i -= 1;
                slot[0x10] = action;
            } while (i > self->insertIndex);
        }
        bytes[0x10 + self->insertIndex] = 0x5;
        self->insertIndex               = self->insertIndex + 1;
        self->actionCount               = self->actionCount + 1;
    }
    if (owner->id == 0x35) {
        if (State_GetFlag(((s32) gState), 0x25) != 0) {
            if (Pocket_FindItem(gState->player, 0x4D) == 6) {
                i = self->actionCount;
                if (i > self->insertIndex) {
                    do {
                        slot   = bytes + (i - 1);
                        action = slot[0x10];
                        slot   = bytes + i;
                        i -= 1;
                        slot[0x10] = action;
                    } while (i > self->insertIndex);
                }
                bytes[0x10 + self->insertIndex] = 0x1D;
                self->insertIndex               = self->insertIndex + 1;
                self->actionCount               = self->actionCount + 1;
            }
        }
    }
    self->wasTipped = 0;
    self->unk_1E    = 0;
    return ((u8 *) self);
}
