/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 IInteractable_vtable;
extern u8 CInteractableConcierge_vtable;
extern GameState *gState;

s32 Npc_GetConversation(s32, u16);

/* Creates the concierge actions: register (0x47), chat (4) and "What's up?" (6) if a conversation is waiting
 * (value other than 0xD8). */
void *CInteractableConcierge_Ctor(CInteractableConcierge *self, CActor *owner) {
    u8 *bytes = ((u8 *) self);
    s32 i;
    s32 action;
    u8 *slot;
    volatile s32 fr[1];
    s32 n;

    self->vtable           = &IInteractable_vtable;
    self->actor            = owner;
    self->actionCount      = 0;
    self->insertIndex      = 0;
    self->savedActionCount = 0;
    self->unk_1C           = 1;
    self->vtable           = &CInteractableConcierge_vtable;
    i                      = self->actionCount;
    if (i > self->insertIndex) {
        do {
            slot   = bytes + (i - 1);
            action = slot[0x10];
            slot   = bytes + i;
            i -= 1;
            slot[0x10] = action;
        } while (i > self->insertIndex);
    }
    bytes[0x10 + self->insertIndex] = 0x47;
    self->insertIndex               = self->insertIndex + 1;
    self->actionCount               = self->actionCount + 1;
    i                               = self->actionCount;
    if (i > self->insertIndex) {
        do {
            slot   = bytes + (i - 1);
            action = slot[0x10];
            slot   = bytes + i;
            i -= 1;
            slot[0x10] = action;
        } while (i > self->insertIndex);
    }
    bytes[0x10 + self->insertIndex] = 4;
    self->insertIndex               = self->insertIndex + 1;
    self->actionCount               = self->actionCount + 1;
    if (Npc_GetConversation(((s32) gState) + 0x2FA4, *(u16 *) (((void *) owner) + 0xA)) != 0xD8) {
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
        bytes[0x10 + self->insertIndex] = 6;
        self->insertIndex               = self->insertIndex + 1;
        self->actionCount               = self->actionCount + 1;
    }
    return self;
}
