/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
struct VB {
    virtual void f0();
    virtual void f1();
};

extern "C" M2C_UNK CControllerManager_KillChildren(void *, void *);
extern "C" M2C_UNK Actor_AddController(void *, M2C_UNK, M2C_UNK *, M2C_UNK);
extern "C" M2C_UNK ControllerParams_Dtor(M2C_UNK *);
extern "C" M2C_UNK CNPCControllerParams_Ctor(M2C_UNK *);
extern "C" M2C_UNK CGoonController_EscapeWithCart(void *);
extern "C" M2C_UNK CGoonController_EscapeWithPropeller(void *);
extern "C" M2C_UNK CGoonController_EscapeWithLadder(void *);
extern "C" M2C_UNK CGoonController_EscapeByTeleport(void *);
extern "C" M2C_UNK CGoonController_EscapeXizzle(void *);
extern "C" u32 CGoonController_GetGoonType(void *);
extern "C" M2C_UNK Npc_SetMood(s32, M2C_UNK, M2C_UNK);
extern GameState *gState;

/* Releases the victim, removes the held object and starts the escape of the gang (cart, propeller, teleport,
 * etc.); sets +0x40. */
extern "C" void CGoonController_StartEscape(void *self) {
    s32 npcParams[7];
    u32 goonType;
    void **temp_r0;
    void *heldObject;
    void *victim;

    victim = (void *) ((CGoonController *) self)->victim;
    if (victim != NULL) {
        CNPCControllerParams_Ctor((M2C_UNK *) npcParams);
        Actor_AddController(victim, 5, (M2C_UNK *) npcParams, 0);
        Npc_SetMood((M2C_FIELD(victim, u16 *, 0xA) * 0x2C) + (((s32) gState) + 0x21DC), 3, 0);
        ControllerParams_Dtor((M2C_UNK *) npcParams);
        M2C_FIELD(self, void **, 0x44) = NULL;
    }
    heldObject = (void *) ((CGoonController *) self)->actor->unk_1C;
    if (heldObject != NULL) {
        ((CActor *) heldObject)->flags = (s32) (((CActor *) heldObject)->flags | 0x82);
        temp_r0                        = M2C_FIELD((void *) ((CGoonController *) self)->actor->unk_1C, void ***, 0x130);
        if (temp_r0 != NULL) {
            if (temp_r0 != NULL) {
                ((VB *) temp_r0)->f1();
            }
            M2C_FIELD((void *) ((CGoonController *) self)->actor->unk_1C, s32 *, 0x130) = 0;
        }
        M2C_FIELD(M2C_FIELD(self, void **, 4), void **, 0x1C) = NULL;
    }
    CControllerManager_KillChildren((u8 *) ((u8 *) ((CGoonController *) self)->actor) + 0xE0, self);
    goonType = CGoonController_GetGoonType(self);
    switch (goonType) {
        default:
            break;
        case 2:
            CGoonController_EscapeWithCart(self);
            break;
        case 1:
        case 5:
            CGoonController_EscapeWithPropeller(self);
            break;
        case 3:
            CGoonController_EscapeWithLadder(self);
            break;
        case 0:
            CGoonController_EscapeByTeleport(self);
            break;
        case 4:
            CGoonController_EscapeXizzle(self);
            break;
    }
    ((CGoonController *) self)->isEscaping = 1;
}
