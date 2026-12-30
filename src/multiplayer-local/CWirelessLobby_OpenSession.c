/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

s32 Mem_NewDefault(M2C_UNK);
M2C_UNK WirelessSession_Reset();
s32 WirelessSession_Ctor();
M2C_UNK Wireless_SetTimeout(s32);
M2C_UNK WH_Initialize();
extern s8 gRandomLast;
extern GameState *gState;
extern M2C_UNK data_02140200;
extern s8 data_021424c0;
extern s8 data_021424c4;
extern s16 gWirelessSharedSeed;
extern s32 gWirelessLobbyStatus;

/* Creates the wireless session if needed (game id 0x800025, timeout 10000), resets it and initializes the lobby
 * state. */
void CWirelessLobby_OpenSession(CWirelessLobby *self) {
    s32 var_r0;

    if ((s32) gState->wirelessSession == 0) {
        var_r0 = Mem_NewDefault(0x490);
        if (var_r0 != 0) {
            var_r0 = WirelessSession_Ctor();
        }
        M2C_FIELD(((void *) gState), s32 *, 0x479C) = var_r0;
        gRandomLast                                 = 0;
        M2C_FIELD(&data_02140200, s32 *, 8)         = 0x800025;
        Wireless_SetTimeout(0x2710);
        WH_Initialize();
        M2C_FIELD(&data_02140200, s32 *, 8) = 0x800025;
        self->createdSession                = 1;
    }
    if ((s32) gState->wirelessSession != 0) {
        WirelessSession_Reset();
    }
    data_021424c4        = 0;
    gWirelessLobbyStatus = 0;
    self->step           = 0;
    data_021424c0        = 0;
    gWirelessSharedSeed  = 0;
}
