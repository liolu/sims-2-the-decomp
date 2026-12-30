/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Actor_PushController(void *, M2C_UNK, M2C_UNK *, M2C_UNK);
M2C_UNK ControllerParams_Dtor(M2C_UNK *);
M2C_UNK CKillControllerParams_Ctor(M2C_UNK *);
M2C_UNK CAnimationControllerParams_Ctor(M2C_UNK *);
M2C_UNK CAttachObjectControllerParams_Ctor(M2C_UNK *);
M2C_UNK CAttachedObjAnimControllerParams_Ctor(M2C_UNK *);
M2C_UNK CFadeControllerParams_Ctor(M2C_UNK *);
s32 CGoonController_GetSound(void *, M2C_UNK);
s32 CGoonController_GetGoonType(void *);
s32 Goal_IsUnlocked(void *, M2C_UNK);
M2C_UNK Npc_CountGoonDefeated(void *, M2C_UNK);
M2C_UNK Npc_CountKidnapperDefeated(void *);
M2C_UNK Npc_CountAlienDefeated(void *);
extern u8 gState;

/* Enemy surrender: advances the mission of its gang, counts the capture (State +0x74 aliens, +0x78 others), plays
 * 0x7F, then fades out and removes it. */
void CGoonController_StartSurrender(CGoonController *self) {
    u8 params[184];
    s32 sound;

    CAnimationControllerParams_Ctor((M2C_UNK *) (params + 0x00));
    CAttachObjectControllerParams_Ctor((M2C_UNK *) (params + 0x3C));
    CKillControllerParams_Ctor((M2C_UNK *) (params + 0x60));
    if (CGoonController_GetGoonType(self) == 0 || CGoonController_GetGoonType(self) == 4) {
        Npc_CountAlienDefeated(*(u8 **) &gState + 0x21DC);
        Npc_CountGoonDefeated(*(u8 **) &gState + 0x21DC, 0x20);
    }
    if (CGoonController_GetGoonType(self) == 3) {
        Npc_CountKidnapperDefeated(*(u8 **) &gState + 0x21DC);
        Npc_CountGoonDefeated(*(u8 **) &gState + 0x21DC, 0x18);
    }
    if (CGoonController_GetGoonType(self) == 2) {
        Npc_CountGoonDefeated(*(u8 **) &gState + 0x21DC, 0x1C);
    }
    if (CGoonController_GetGoonType(self) == 1 || CGoonController_GetGoonType(self) == 5) {
        Npc_CountGoonDefeated(*(u8 **) &gState + 0x21DC, 0x24);
    }
    *(u16 *) (*(u8 **) &gState + 0x2E00 + 0xE2) = self->actor->id;
    Actor_PushController(self->actor, 0x1E, (M2C_UNK *) (params + 0x60), 0);
    Actor_PushController(self->actor, 0x22, (M2C_UNK *) (params + 0x3C), 0);
    CFadeControllerParams_Ctor((M2C_UNK *) (params + 0x78));
    ((CFadeControllerParams *) (params + 0x78))->includeHeld = 1;
    Actor_PushController(self->actor, 0x46, (M2C_UNK *) (params + 0x78), 0);
    sound                                            = CGoonController_GetSound(self, 8);
    ((CAnimationControllerParams *) params)->soundId = sound;
    ((CAnimationControllerParams *) params)->animId  = 0x7F;
    Actor_PushController(self->actor, 3, (M2C_UNK *) (params + 0x00), 0);
    CAttachedObjAnimControllerParams_Ctor((M2C_UNK *) (params + 0x9C));
    ((CAttachedObjAnimControllerParams *) (params + 0x9C))->animId = 0x7F;
    Actor_PushController(self->actor, 0x23, (M2C_UNK *) (params + 0x9C), 0);
    ((CAttachObjectControllerParams *) (params + 0x3C))->unk_10 = 0x112;
    ((CAttachObjectControllerParams *) (params + 0x3C))->animId = 0xC8;
    Actor_PushController(self->actor, 0x22, (M2C_UNK *) (params + 0x3C), 0);
    if (CGoonController_GetGoonType(self) == 0 || CGoonController_GetGoonType(self) == 4) {
        (*(GameState **) &gState)->unk_74 = (*(GameState **) &gState)->unk_74 + 1;
    } else {
        (*(GameState **) &gState)->unk_78 = (*(GameState **) &gState)->unk_78 + 1;
    }
    if (CGoonController_GetGoonType(self) == 1) {
        if (*(u8 *) (*(u8 **) &gState + 0x2000 + 0xF78) == 3) {
            if (Goal_IsUnlocked(*(u8 **) &gState + 0x2F78, 0x1E) != 0) {
                *(u8 *) (*(u8 **) &gState + 0x2000 + 0xF9B) = *(u8 *) (*(u8 **) &gState + 0x2000 + 0xF9B) + 1;
            }
        }
    }
    ControllerParams_Dtor((M2C_UNK *) (params + 0x9C));
    ControllerParams_Dtor((M2C_UNK *) (params + 0x78));
    ControllerParams_Dtor((M2C_UNK *) (params + 0x60));
    ControllerParams_Dtor((M2C_UNK *) (params + 0x3C));
    ControllerParams_Dtor((M2C_UNK *) (params + 0x00));
}
