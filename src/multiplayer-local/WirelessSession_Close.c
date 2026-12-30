/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Delete(s32);
s32 WH_End();
M2C_UNK WH_Finalize();
M2C_UNK WH_Reset();
extern GameState *gState;

/* Stops wireless communication, retrying until it succeeds, then frees the session (State +0x479C) if it exists. */
void WirelessSession_Close(void) {
    if ((s32) gState->wirelessSession == 0) {
        return;
    }
    WH_Finalize();
    if (WH_End() == 0) {
        WH_Reset();
        do {

        } while (WH_End() == 0);
    }
    Mem_Delete((s32) gState->wirelessSession);
    gState->wirelessSession = 0;
}
