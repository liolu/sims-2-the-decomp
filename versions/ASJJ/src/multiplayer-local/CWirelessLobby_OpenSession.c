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
extern M2C_UNK data_0213fd20;
extern s8 data_02141fe0;
extern s8 data_02141fe4;
extern s16 gWirelessSharedSeed;
extern s32 gWirelessLobbyStatus;

/* Creates the wireless session if needed (game id 0x800025, timeout 10000), resets it and initializes the lobby
 * state. */
void CWirelessLobby_OpenSession(CWirelessLobby *self) {
    s32 var_r0;

    if ((s32) gState->wirelessSession == 0) {
        var_r0 = Mem_NewDefault(0x498);
        if (var_r0 != 0) {
            var_r0 = WirelessSession_Ctor();
        }
        M2C_FIELD(((void *) gState), s32 *, 0x47a4) = var_r0;
        gRandomLast                                 = 0;
        M2C_FIELD(&data_0213fd20, s32 *, 8)         = 0x107;
        Wireless_SetTimeout(0x2710);
        WH_Initialize();
        M2C_FIELD(&data_0213fd20, s32 *, 8) = 0x107;
        self->createdSession                = 1;
    }
    if ((s32) gState->wirelessSession != 0) {
        WirelessSession_Reset();
    }
    data_02141fe4        = 0;
    gWirelessLobbyStatus = 0;
    self->step           = 0;
    data_02141fe0        = 0;
    gWirelessSharedSeed  = 0;
}
