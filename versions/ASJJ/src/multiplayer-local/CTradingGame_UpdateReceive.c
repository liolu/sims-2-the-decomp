/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Set(s32, M2C_UNK, s32);
s32 Mem_NewArray(s32, M2C_UNK, M2C_UNK);
M2C_UNK Game_OpenMenu(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
M2C_UNK CTradingGame_TransferChunk(void *);
extern s32 gGame;
extern GameState *gState;

/* Step 5: reserves 0x302 bytes for a painting (command 9) or 0x4400 for a song (10), receives the chunks, then on
 * command 11 opens the saving step. */
void CTradingGame_UpdateReceive(CTradingGame *self) {
    s32 peerCommand;
    s32 paintingData;
    s32 songData;
    s32 lastSeq;
    s32 command;
    void *wirelessSession;

    command = M2C_FIELD(gState->wirelessSession, s32 *, 0x228);
    if (command == 0xB) {
        Game_OpenMenu(gGame, 0x2E, 0, 0, 0, 0);
        if (self->receivingPainting == 1) {
            Game_OpenMenu(gGame, 0x30, 1, 6, 0, self->tradeData);
            return;
        }
        Game_OpenMenu(gGame, 0x30, 1, 7, 0, self->tradeData);
        return;
    }
    if (self->transferCursor == self->transferStart) {
        if (command == 9) {
            self->receivingPainting = 1;
            if (self->tradeData == 0) {
                self->tradeData = Mem_NewArray(0x302, 3, 4);
                Mem_Set(self->tradeData, 0, 0x302);
                paintingData            = self->tradeData;
                self->transferDirection = 1;
                self->transferStart     = paintingData;
                self->transferCursor    = paintingData;
                self->transferEnd       = paintingData;
            }
        } else if (command == 0xA) {
            self->receivingPainting = 0;
            if (self->tradeData == 0) {
                self->tradeData = Mem_NewArray(0x4400, 3, 4);
                Mem_Set(self->tradeData, 0, 0x4400);
                songData                = self->tradeData;
                self->transferDirection = 1;
                self->transferStart     = songData;
                self->transferCursor    = songData;
                self->transferEnd       = songData;
            }
        }
    }
    wirelessSession = gState->wirelessSession;
    peerCommand     = M2C_FIELD(wirelessSession, s32 *, 0x228);
    if ((peerCommand != 0xA) && (peerCommand != 9)) {
        return;
    }
    lastSeq = self->lastPacketSeq;
    if ((lastSeq != 0) && (lastSeq == M2C_FIELD(wirelessSession, u8 *, 0x259))) {
        return;
    }
    CTradingGame_TransferChunk((u8 *) &self->lastPacketSeq);
}
