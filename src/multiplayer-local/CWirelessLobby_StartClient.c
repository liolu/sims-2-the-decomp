/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Bg_ClearLayerWithTile(M2C_UNK, M2C_UNK);
M2C_UNK Text_DrawLine(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
s32 Text_GetString(s32);
M2C_UNK CWirelessLobby_CreateClientSprites(void *);
extern GameState *gState;
extern s8 data_021424c8;

/* Opens the client waiting room: title depending on the host's game (texts 0x807 to 0x809) and icons. */
void CWirelessLobby_StartClient(CWirelessLobby *self) {
    s32 command;
    s32 textId;

    Bg_ClearLayerWithTile(0, 0);
    textId  = 0x807;
    command = M2C_FIELD(gState->wirelessSession, s32 *, 0x228);
    switch (command) {                              /* irregular */
        case 1:
            textId = 0x809;
            break;
        case 0:
            textId = 0x808;
            break;
    }
    Text_DrawLine(1, 0x7F, 0xC, Text_GetString(textId), 1);
    data_021424c8         = 0;
    self->shownPlayerMask = 0;
    CWirelessLobby_CreateClientSprites(self);
}
