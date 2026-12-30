/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 WH_GetLinkLevel(void);
void CActorSprite_SetFrame(s32, s32);
void CWirelessLobby_UpdateModeSelect(u8 *);
void CWirelessLobby_UpdateHost(u8 *);
void CWirelessLobby_UpdateHostList(u8 *);
void CWirelessLobby_UpdateClient(u8 *);
s32 Game_GetPendingMenuId(s32, s32);
extern u8 gState;
extern u8 data_02142384;
extern u8 gGame;

/* Updates the link signal icon every 20 frames, then step +0x24: 0 choice, 1 to 3 host, 4 game list, 5 client. */
void CWirelessLobby_Update(CWirelessLobby *self) {
    s32 step;
    s32 level;

    if (*(s32 *) (*(u8 **) &gState + 0x4000 + 0x79C) != 0) {
        self->linkCheckTimer += 1;
        if (self->linkCheckTimer >= 0x14) {
            self->linkCheckTimer = 0;
            level                = WH_GetLinkLevel();
            if (level != self->linkLevel) {
                self->linkLevel = level;
                CActorSprite_SetFrame((s32) self->linkIconSprite, (self->linkLevel + 1) & 0xFF);
            }
        }
    }
    self->previousStep     = self->step;
    *(u8 *) &data_02142384 = 0;
    step                   = self->step;
    switch (step) {
        case 0:
            CWirelessLobby_UpdateModeSelect(((u8 *) self));
            break;
        case 1:
        case 2:
        case 3:
            CWirelessLobby_UpdateHost(((u8 *) self));
            break;
        case 4:
            CWirelessLobby_UpdateHostList(((u8 *) self));
            break;
        case 5:
            CWirelessLobby_UpdateClient(((u8 *) self));
            break;
    }
    step = self->previousStep;
    if (self->step == step) {
        return;
    }
    switch (step) {
        case 0:
            Game_GetPendingMenuId(*(s32 *) &gGame, 1);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            break;
    }
}
