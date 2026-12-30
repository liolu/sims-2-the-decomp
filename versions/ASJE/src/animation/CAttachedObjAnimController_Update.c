/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void Actor_PlayAnim(u8 *, s32, s32, s32, s32);

typedef struct {
    u8 pad[0x1c];
    u8 *t[2];
} Tab;

/* Plays animation +0x2A on the object held in hand 0, 1 or both, then finishes, or waits for the end if +0x2E is
 * set. */
void CAttachedObjAnimController_Update(CAttachedObjAnimController *self) {
    s32 hand;
    s32 i;
    u8 *heldObject;

    if (self->started == 0) {
        hand = self->hand;
        if (hand == 2) {
            for (i = 0; i < 2; i++) {
                heldObject = ((Tab *) ((u8 *) self->actor))->t[i];
                if (heldObject != 0) {
                    Actor_PlayAnim(heldObject, self->animId, self->looping != 0, self->restart != 0, 0);
                }
            }
        } else {
            heldObject = ((Tab *) ((u8 *) self->actor))->t[hand];
            Actor_PlayAnim(heldObject, self->animId, self->looping != 0, self->restart != 0, 0);
        }
        self->started = 1;
    }
    if (self->looping != 0 || self->waitForEnd == 0) {
        self->finished = 1;
        return;
    }
    heldObject = ((Tab *) ((u8 *) self->actor))->t[self->hand];
    if (((u32) (*(u16 *) (heldObject + 0x1F8) << 31)) >> 31 == 1) {
        self->finished = 1;
    }
}
