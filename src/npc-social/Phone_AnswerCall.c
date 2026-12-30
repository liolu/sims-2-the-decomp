/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    s16 a;
    u8 b;
    u8 c;
    s16 d;
    u8 e;
    u8 f;
} Loc;

void Text_SetStringParam(s32 p, s32 n);
void Text_SetNumberParam(s32 p, s32 n);
s32 Text_GetString(void);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
extern s32 gGame;
extern GameState *gState;
extern GameWorld *gWorld;

/* Picks up the pending call (+0x170): prepares its text parameters, marks the NPC as met and opens conversation
 * menu 14 with the text of the call. */
void Phone_AnswerCall(u8 *phone) {
    Loc popupArgs;
    u8 i;
    NpcRecord *record;
    u8 oldBits;
    u16 callerId;

    if (phone[0x18e] == 0) {
        return;
    }
    i = 0;
    do {
        if (i == 0 && *(s32 *) (phone + i * 4 + 0x174) == 0) {
            Text_SetStringParam(((s32) gState) + 0x53, 0);
        } else if (*(u8 *) ((phone + i) + 0x184) != 0 || *(s32 *) (phone + 0x174 + i * 4) == 0) {
            Text_SetNumberParam(*(s32 *) (phone + 0x174 + i * 4), i);
        } else {
            Text_SetStringParam(Text_GetString(), i);
        }
        i += 1;
    } while (i < 4);
    ((u8 *) record) = (u8 *) ((s32) * (u16 *) (phone + 0x18c) * 0x2c + (((s32) gState) + 0x21dc));
    if (record->npcState != 9 && record->npcState != 7 && record->npcState != 8) {
        record->npcFlags |= 1;
    }
    oldBits     = popupArgs.f;
    callerId    = *(u16 *) (phone + 0x18c);
    popupArgs.f = (oldBits & ~1) | 1;
    popupArgs.e = (u8) callerId;
    popupArgs.f = popupArgs.f & ~2;
    popupArgs.d = 0x58;
    popupArgs.f = popupArgs.f | 4;
    popupArgs.a = (s16) * (s32 *) (phone + 0x188);
    popupArgs.b = 0;
    popupArgs.c = 0;
    Game_OpenMenu(gGame, 0xE, 1, (s32) gWorld->player, *(s32 *) &popupArgs.a, *(s32 *) &popupArgs.d);
    phone[0x18e] = 0;
}
