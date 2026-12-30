/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
extern s32 Goal_IsUnlocked(void *a, s32 b);
extern s32 Pocket_FindItem(void *a, s32 b);
extern u8 IInteractable_vtable;
extern u8 CInteractableCowthulu_vtable;
extern GameState *gState;

/* Creates the "Prime Heifer" interaction (object 0x21); the brand action (0x1F) only if goal 0x1A is unlocked and
 * the branding iron (0x26) is in a pocket. */
void *CInteractableCowthulu_Ctor(CInteractableCowthulu *self, s32 actor) {
    u8 *bytes = (u8 *) self;
    s32 i;
    s32 v;
    u8 *slotPtr;
    self->vtable                          = &IInteractable_vtable;
    *(s32 *) ((u8 *) ((void *) self) + 4) = actor;
    self->actionCount                     = 0;
    self->insertIndex                     = 0;
    self->savedActionCount                = 0;
    *((u8 *) &self->unk_1C)               = 1;
    self->vtable                          = &CInteractableCowthulu_vtable;
    if (Goal_IsUnlocked((u8 *) &gState->mission, 0x1A) != 0) {
        if (Pocket_FindItem(gState->player, 0x26) != 6) {
            i = self->actionCount;
            if (i > self->insertIndex) {
                do {
                    slotPtr = (u8 *) self + (i - 1);
                    v       = slotPtr[0x10];
                    slotPtr = bytes + i;
                    i -= 1;
                    slotPtr[0x10] = v;
                } while (i > self->insertIndex);
            }
            bytes[0x10 + self->insertIndex] = 0x1F;
            self->insertIndex               = self->insertIndex + 1;
            self->actionCount               = self->actionCount + 1;
        }
    }
    return self;
}
