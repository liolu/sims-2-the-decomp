/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef union {
    s32 w;
    struct {
        u16 a;
        u8 b;
        u8 c;
    } s;
} U;

typedef struct {
    U A;
    U B;
} Fr;

extern s32 gGame;
extern GameWorld *gWorld;
extern GameState *gState;
extern s32 Game_OpenMenu(...);
extern s32 Random_GetRange(s32, s32);
extern s32 Npc_IsConversationRepeatable(u8 *, s32);
extern s32 IInteractable_RemoveAction(u8 *, s32);
extern s32 Npc_StartConversation(u8 *, s32);

/* Concierge: 0x47 opens the register (menu 41 CCheckInMenu), 4 chats with a random tip (texts 0x9A6 to 0x9B8), 6
 * starts the mission conversation. */
s32 CInteractableConcierge_DoAction(u8 *self, s32 action) {
    Fr popupArgs;
    u8 actionId;

    actionId = self[action + 0x10];
    switch (actionId) {
        case 0x47:
            Game_OpenMenu(gGame, 0x29, 1, 1, 0, 0);
            break;
        case 4:
            popupArgs.B.s.c = popupArgs.B.s.c & ~1;
            popupArgs.B.s.c = popupArgs.B.s.c & ~2;
            popupArgs.B.s.b = 0x2D;
            popupArgs.B.s.a = 0x58;
            popupArgs.B.s.c = popupArgs.B.s.c | 4;
            popupArgs.A.s.a = Random_GetRange(0x9A6, 0x9B8);
            popupArgs.A.s.b = 0;
            popupArgs.A.s.c = 0;
            Game_OpenMenu(gGame, 0xE, 1, (s32) gWorld->player, popupArgs.A, popupArgs.B);
            break;
        case 6:
            if (Npc_IsConversationRepeatable(gState->conversations, ((CInteractableConcierge *) self)->actor->id) == 0) {
                IInteractable_RemoveAction(self, 6);
            }
            Npc_StartConversation(gState->conversations, ((CInteractableConcierge *) self)->actor->id);
            return 5;
    }
    return 2;
}
