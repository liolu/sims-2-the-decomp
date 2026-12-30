/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 data_ov010_02152a34[];
extern void Text_SetFont(s32, s32, s32);
extern void *Text_GetString(s32);
extern void *CActorSprite_CreateText(void *);
extern void CActorSprite_CenterTextAt(void *, s32, s32);
extern s32 Text_FormatNumber(s32, void *);
extern s32 CMooGooMonkey_CreateHandCard(void *, s32);
extern void CMooGooMonkey_ClearTable(void *);
extern void CMooGooMonkey_BuildDeck(void *);
extern s32 Random_GetRange(s32, s32);
extern s32 CMooGooMonkey_CreateTurnMarker(void *, s32);

/* Prepares the game: score texts, 5 cards per player, draw pile, first player picked at random (+0x1E6) and turn
 * marker. */
void CMooGooMonkey_SetupBoard(CMooGooMonkey *self) {
    u32 i;
    u32 j;
    u8 *playerRec;
    s32 textPtr;
    u8 *obj;
    s32 numberBuf[5];
    u8 *handRec;

    Text_SetFont(3, 0xC, 0);
    textPtr         = (s32) Text_GetString(0x6D5);
    self->titleText = CActorSprite_CreateText(&textPtr);
    CActorSprite_CenterTextAt(self->titleText, 0x1E, 0x76);
    obj                   = (u8 *) self->titleText;
    *(s32 *) (obj + 0x14) = (*(s32 *) (obj + 0x14) & ~0xC00) | 0x800;
    obj                   = (u8 *) self->titleText;
    *(s32 *) (obj + 0x14) = (*(s32 *) (obj + 0x14) & ~0xF000) | 0xF000;

    playerRec = ((u8 *) self);
    i         = 0;
    do {
        textPtr                        = Text_FormatNumber(0, numberBuf);
        *(void **) (playerRec + 0x138) = CActorSprite_CreateText(&textPtr);
        obj                            = *(u8 **) (playerRec + 0x138);
        CActorSprite_CenterTextAt(obj, (s16) (data_ov010_02152a34[i * 2] + 8), (s16) (data_ov010_02152a34[i * 2 + 1] + 0x10));
        i++;
        obj                   = *(u8 **) (playerRec + 0x138);
        *(s32 *) (obj + 0x14) = (*(s32 *) (obj + 0x14) & ~0xC00) | 0x800;
        obj                   = *(u8 **) (playerRec + 0x138);
        *(s32 *) (obj + 0x14) = (*(s32 *) (obj + 0x14) & ~0xF000) | 0xF000;
        playerRec += 0x28;
    } while (i < 3);

    handRec = ((u8 *) self);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 5; j++) {
            ((s32 *) handRec)[0x4f + j] = CMooGooMonkey_CreateHandCard(self, j);
        }
        handRec += 0x28;
    }
    CMooGooMonkey_ClearTable(self);
    CMooGooMonkey_BuildDeck(self);
    self->currentPlayer = (u8) Random_GetRange(0, 2);
    self->turnStep      = 0;
    self->turnMarker    = CMooGooMonkey_CreateTurnMarker(self, self->currentPlayer);
}
