/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CGoonController_AddAlert(void *, s32, s32);
M2C_UNK CNPCControllerParams_Ctor(void *);
M2C_UNK Actor_AddController(void *, s32, void *, s32);
M2C_UNK Npc_SetMood(void *, s32, s32);
M2C_UNK ControllerParams_Dtor(void *);
s32 CGoonController_ScareVictim(void *, void *);
s32 CGoonController_OnHit(void *, void *);
s32 CGoonController_OnStunned(void *, void *);
s32 CGoonController_OnDefeated(void *, void *);
M2C_UNK CControllerManager_KillChildren(void *, void *);
M2C_UNK CWaitForControllerParams_Ctor(void *);
M2C_UNK Actor_PushController(void *, s32, void *, void *);
M2C_UNK CFadeControllerParams_Ctor(void *);
M2C_UNK CKillControllerParams_Ctor(void *);
s32 CGoonController_OnTurnedToPuddle(void *);
extern u8 gState;

/* Enemy reactions: 0x22 alert, 0x43 immobilized, 0x44 hit, 0x45 stunned, 0x46 defeated, 0x47 to 0x49 read its
 * states, 0x5D puddle. */
s32 CGoonController_OnMessage(CGoonController *self, s32 message, u8 *data) {
    u8 params[0xA4];

    if (self->caughtPlayer == 0) {
        switch (message) {
            case 0x22:
                CGoonController_AddAlert(self, 0xF, 0);
                return 0;
            case 0x23:
                CNPCControllerParams_Ctor(params);
                Actor_AddController(data, 5, params, 0);
                Npc_SetMood((u8 *) *(u8 **) &gState + 0x21E4 + *(u16 *) (data + 0xA) * 0x2C, 3, 0);
                ControllerParams_Dtor(params);
                return 0;
            case 0x24:
                return CGoonController_ScareVictim(self, data);
            case 0x44:
                return CGoonController_OnHit(self, data);
            case 0x45:
                return CGoonController_OnStunned(self, data);
            case 0x46:
                return CGoonController_OnDefeated(self, data);
            case 0x47:
                *data = self->isHit;
                return 0;
            case 0x48:
                *data = self->isStunned;
                return 0;
            case 0x49:
                *data = self->isEscaping;
                return 0;
            case 0x43:
                if (self->isEscaping != 0) {
                    self->isEscaping = 0;
                }
                self->isImmobilized = 1;
                CControllerManager_KillChildren(((u8 *) self->actor) + 0xE0, self);
                CWaitForControllerParams_Ctor(params + 0x58);
                ((CWaitForControllerParams *) (params + 0x58))->waitAnim = 0x77;
                ((CWaitForControllerParams *) (params + 0x58))->duration = 0;
                Actor_PushController(self->actor, 8, params + 0x58, self);
                ControllerParams_Dtor(params + 0x58);
                return 0;
            case 0x27:
                CFadeControllerParams_Ctor(params + 0x1C);
                CKillControllerParams_Ctor(params + 0x40);
                Actor_PushController(data, 0x1E, params + 0x40, 0);
                Actor_PushController(data, 0x46, params + 0x1C, 0);
                Actor_PushController(self->actor, 0x1E, params + 0x40, 0);
                Actor_PushController(self->actor, 0x46, params + 0x1C, 0);
                ControllerParams_Dtor(params + 0x40);
                ControllerParams_Dtor(params + 0x1C);
                return 2;
            case 0x5D:
                return CGoonController_OnTurnedToPuddle(self);
            default:
                return 0;
        }
    }
    return 0;
}
