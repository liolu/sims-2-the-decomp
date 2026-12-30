/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Bubble_Hide(void *);

/* Message 4 ends the chat and removes the bubble shown above the NPC (+0x214). */
s32 CNPCConverseController_OnMessage(CNPCConverseController *self, s32 message) {
    CActor *actor;

    if (message == 4) {
        self->finished = 1;
        actor          = self->actor;
        if (((u32) (actor->unk_218 << 0x1F) >> 0x1F) == 1) {
            Bubble_Hide((u8 *) actor + 0x214);
        }
        return 0;
    }
    return 0;
}
