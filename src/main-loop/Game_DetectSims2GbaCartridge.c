/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 Text_DrawLine(s32, s32, s32, s32, s32);
s32 Text_GetString(s32);
s32 CTRDG_IsExisting(void);
s32 CTRDG_GetAgbGameCode(void);
s32 CTRDG_IsAgbCartridge(void);
s32 strcmp(void *, void *);
void strncpy(void *, void *, s32);
void strcpy(void *, s32);

/* Returns 1 if the inserted GBA cartridge has code B46E (The Sims 2 GBA); if showText is non-zero, also shows text
 * 0x998. *textTile = next text tile. */
s32 Game_DetectSims2GbaCartridge(s32 *textTile, s32 showText) {
    s32 gameCode;
    struct {
        s32 v;
        s8 b;
        s32 pad[2];
    } sp8;
    s32 expected[33];

    gameCode = 0;
    if ((CTRDG_IsExisting() != 0) && (CTRDG_IsAgbCartridge() != 0)) {
        gameCode = CTRDG_GetAgbGameCode();
    }
    strncpy(&sp8, &gameCode, 4);
    sp8.b = 0;
    strcpy(expected, Text_GetString(0x999));
    if (strcmp(&sp8, expected) == 0) {
        if (showText != 0) {
            *textTile = Text_DrawLine(*textTile, 0x76, 0xAD, Text_GetString(0x998), 1);
        }
        return 1;
    }
    return 0;
}
