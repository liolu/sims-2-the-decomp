/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK Text_DrawLine(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
s32 Text_GetString(s32);
M2C_UNK WH_StartScan(M2C_UNK *, M2C_UNK);
M2C_UNK CWirelessLobby_CreateHostListSprites(void *);
extern M2C_UNK data_021273f8;

/* Opens the game list: shows title 0x7F8, starts scanning for hosts and creates the icons. */
void CWirelessLobby_StartHostList(CWirelessLobby *self) {
    self->shownHostCount = 0;
    Text_DrawLine(1, 0x7F, 0xC, Text_GetString(0x7F8), 1);
    WH_StartScan(&data_021273f8, 0);
    CWirelessLobby_CreateHostListSprites(self);
}
