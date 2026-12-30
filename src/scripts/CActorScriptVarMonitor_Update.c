/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK State_SetInputLock(s32, M2C_UNK, M2C_UNK);
M2C_UNK Game_OpenMenu(s32, M2C_UNK, M2C_UNK, s32, s32, s32);
s32 State_CanStartConversation(s32);
s32 State_GetFlag(s32, u16);
M2C_UNK CScene_SpawnGroup(s32, u8);
M2C_UNK CScene_RunScript(s32, u8);
extern s32 gGame;
extern s32 gState;
extern GameWorld *gWorld;

/* Watches a condition according to the mode at +0x18 (1 flag, 2 delay, 3 conversation), then stops script +0x19
 * and runs the one at +0x1A. */
void CActorScriptVarMonitor_Update(CActorScriptVarMonitor *self) {
    u8 temp_r0;

    temp_r0 = M2C_FIELD(self, u8 *, 0x18);
    switch (temp_r0) {                              /* irregular */
        case 1:
            if (State_GetFlag(gState, M2C_FIELD(self, u16 *, 0x1C)) == 0) {
                return;
            }
            CScene_RunScript((s32) gWorld->scene, M2C_FIELD(self, u8 *, 0x1A));
            if (M2C_FIELD(self, u8 *, 0x1B) != 0) {
                self->flags = self->flags | 0x82;
            }
            return;
        case 2:
            M2C_FIELD(self, u16 *, 0x1C) = (u16) (M2C_FIELD(self, u16 *, 0x1C) - 1);
            if (M2C_FIELD(self, u16 *, 0x1C) != 0) {
                return;
            }
            CScene_SpawnGroup((s32) gWorld->scene, M2C_FIELD(self, u8 *, 0x19));
            CScene_RunScript((s32) gWorld->scene, M2C_FIELD(self, u8 *, 0x1A));
            self->flags = self->flags | 0x82;
            return;
        case 3:
            if (State_CanStartConversation(gState) == 0) {
                return;
            }
            State_SetInputLock((s32) gWorld->player, 1, 0);
            Game_OpenMenu(gGame, 0xE, 1, (s32) gWorld->player, self->velocity.x, self->velocity.y);
            self->flags = self->flags | 0x82;
            return;
    }
}
