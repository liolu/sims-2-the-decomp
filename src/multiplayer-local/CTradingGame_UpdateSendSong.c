/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Copy(void *, u32, s32);
M2C_UNK Game_OpenMenu(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
extern s32 gGame;
extern GameState *gState;

/* Step 4: sends the song (0x4400 bytes) in 16-byte chunks, then command 11; goes to step 8 when the host confirms. */
void CTradingGame_UpdateSendSong(CTradingGame *self) {
    s32 chunkSize;
    u32 cursor;
    u32 endAddr;
    void *wirelessSession;
    void *session;

    session = gState->wirelessSession;
    if (M2C_FIELD(session, s32 *, 0x228) == 0xB) {
        Game_OpenMenu(gGame, 0x2E, 0, 0, 0, 0);
        Game_OpenMenu(gGame, 0x30, 1, 8, 0, 0);
        return;
    }
    endAddr = (u32) self->transferEnd;
    cursor  = (u32) self->transferCursor;
    if (cursor >= endAddr) {
        M2C_FIELD(session, s32 *, 0x428) = 0xB;
        return;
    }
    if ((u32) (cursor + 0x10) <= endAddr) {
        chunkSize = 0x10;
    } else {
        chunkSize = endAddr - cursor;
        if (chunkSize < 0) {
            chunkSize = 0;
        }
    }
    if (chunkSize > 0) {
        Mem_Copy(session + 0x453, cursor, chunkSize);
    }
    wirelessSession                                 = gState->wirelessSession;
    M2C_FIELD(wirelessSession, u8 *, 0x451)         = (u8) (M2C_FIELD(wirelessSession, u8 *, 0x451) + 1);
    M2C_FIELD(gState->wirelessSession, s8 *, 0x452) = (s8) chunkSize;
    self->transferCursor                            = (u32) ((u32) self->transferCursor + chunkSize);
}
