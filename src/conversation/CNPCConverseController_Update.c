/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Actor_PlayAnim(void *, s32, s32, s32, s32);
M2C_UNK Actor_FaceActor(void *, s32, s32);
M2C_UNK Actor_PushController(void *, s32, void *, void *);
M2C_UNK Bubble_Show(void *, void *, s32, s32, s32);
M2C_UNK Random_GetUpTo(s32);
M2C_UNK CAnimationControllerParams_Ctor(void *);
s32 Npc_GetVoiceSound(void *, s32);
M2C_UNK Sound_PlayAt(s32, void *);
M2C_UNK ControllerParams_Dtor(void *);
extern u8 data_021309ec;
extern u8 gState;

/* Turns the NPC toward its partner, shows a bubble, plays a voice every other time and one of the four series of
 * talking animations. */
void CNPCConverseController_Update(CNPCConverseController *self) {
    u8 animParams[0x3C];
    CActor *npc;
    u8 talkVariant;

    npc = self->actor;
    if (npc->anim != 0) {
        Actor_PlayAnim(npc, 0, 1, 1, 0);
    }
    if (self->partner != 0) {
        Actor_FaceActor(self->actor, self->partner, 0);
    }
    npc = self->actor;
    if (((u32) (npc->unk_218 << 31) >> 31) == 1) {
        return;
    }
    Bubble_Show((u8 *) npc + 0x214, npc, 2, 0x44, 0x3C);
    talkVariant = (u8) Random_GetUpTo(4);
    CAnimationControllerParams_Ctor(animParams);
    if (*(u8 *) &data_021309ec != 0) {
        npc = self->actor;
        Sound_PlayAt(Npc_GetVoiceSound((u8 *) *(u8 **) &gState + 0x21DC + npc->id * 0x2C, 2), (u8 *) &npc->pos.x);
        *(u8 *) &data_021309ec = (*(u8 *) &data_021309ec == 0);
    } else {
        *(u8 *) &data_021309ec = (*(u8 *) &data_021309ec == 0);
    }
    switch (talkVariant) {
        case 0:
            ((CAnimationControllerParams *) animParams)->animId         = 0xFF;
            ((CAnimationControllerParams *) animParams)->sendEndMessage = 1;
            Actor_PushController(self->actor, 3, animParams, self);
            ((CAnimationControllerParams *) animParams)->sendEndMessage = 0;
            ((CAnimationControllerParams *) animParams)->animId         = 0xFE;
            Actor_PushController(self->actor, 3, animParams, self);
            ((CAnimationControllerParams *) animParams)->animId = 0xFD;
            Actor_PushController(self->actor, 3, animParams, self);
            break;
        case 1:
            ((CAnimationControllerParams *) animParams)->animId         = 0x10F;
            ((CAnimationControllerParams *) animParams)->sendEndMessage = 1;
            Actor_PushController(self->actor, 3, animParams, self);
            ((CAnimationControllerParams *) animParams)->sendEndMessage = 0;
            ((CAnimationControllerParams *) animParams)->animId         = 0x10E;
            Actor_PushController(self->actor, 3, animParams, self);
            ((CAnimationControllerParams *) animParams)->animId = 0x10D;
            Actor_PushController(self->actor, 3, animParams, self);
            break;
        case 2:
            ((CAnimationControllerParams *) animParams)->animId         = 0x127;
            ((CAnimationControllerParams *) animParams)->sendEndMessage = 1;
            Actor_PushController(self->actor, 3, animParams, self);
            ((CAnimationControllerParams *) animParams)->sendEndMessage = 0;
            ((CAnimationControllerParams *) animParams)->animId         = 0x126;
            Actor_PushController(self->actor, 3, animParams, self);
            ((CAnimationControllerParams *) animParams)->animId = 0x125;
            Actor_PushController(self->actor, 3, animParams, self);
            break;
        case 3:
            ((CAnimationControllerParams *) animParams)->animId         = 0x103;
            ((CAnimationControllerParams *) animParams)->sendEndMessage = 1;
            Actor_PushController(self->actor, 3, animParams, self);
            ((CAnimationControllerParams *) animParams)->sendEndMessage = 0;
            ((CAnimationControllerParams *) animParams)->animId         = 0x102;
            Actor_PushController(self->actor, 3, animParams, self);
            ((CAnimationControllerParams *) animParams)->animId = 0x101;
            Actor_PushController(self->actor, 3, animParams, self);
            break;
    }
    ControllerParams_Dtor(animParams);
}
