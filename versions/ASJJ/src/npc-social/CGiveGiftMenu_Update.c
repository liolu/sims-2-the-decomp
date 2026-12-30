/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 a;
    u8 b;
    u8 c;
    u16 d;
    u8 e;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 rest : 5;
} S8x;
typedef struct {
    s32 a;
    s32 b;
} SW;

extern s32 gGame;
extern u8 *volatile gState;
extern GameWorld *gWorld;

void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
s32 Sound_Play(s32);
u8 *ObjectDef_GetObject(s32);
s32 Npc_GetGiftRequest(u8 *, s32, u8 *, u8 *);
s32 Npc_DeliverQuestItem(u8 *, s32, s32);
void Npc_AddFriendship(u8 *, s32);
void Screen_PushCurrent(s32);
s32 Random_GetRange(s32, s32);
void Bubble_Show(u8 *, u8 *, s32, s32, s32);
void CControllerManager_SendMessage(u8 *, s32, s32, s32);
void Npc_SetMood(u8 *, s32, s32);
void Screen_PopCurrent(void);
void Pocket_RemoveItemAt(u8 *, s32);
void Npc_SetGiftRequest(u8 *, s32, s32, s32);
void CScene_RunScript(u8 *, s32);

/* Gives the chosen item to the character: reaction, removal from the pocket and quest script if it is the
 * requested item; feeding NPC 5 starts a conversation. */
void CGiveGiftMenu_Update(CGiveGiftMenu *self) {
    u8 fr[4];
    S8x convParams;
    // DECL-BEGIN
    u8 *obj;
    s32 pocketIndex;
    u32 item;
    u8 *itemDef;
    s32 tmp;
    s32 npcId;
    // DECL-END

    obj       = self->exitButton;
    tmp       = obj[0x8C];
    obj[0x8C] = 0;
    if (tmp != 0) {
        Game_OpenMenu(gGame, 0xC, 1, 0, 0, 0);
        Sound_Play(0x160);
        return;
    }
    obj       = self->giveButton;
    tmp       = obj[0x8C];
    obj[0x8C] = 0;
    if (tmp == 0) {
        return;
    }
    pocketIndex = self->selectedPocket;
    if ((*(u8 **) ((u8 *) self + pocketIndex * 4 + 0x34))[0x94] == 1) {
        Sound_Play(0x171);
        return;
    }
    item              = *(u16 *) (gState + pocketIndex * 2 + 0x28);
    itemDef           = ObjectDef_GetObject(item);
    *(u16 *) (fr + 2) = 0x14B;
    fr[0]             = 0;
    npcId             = self->recipient->id;
    obj               = gState;
    Npc_GetGiftRequest(obj + 0x2fac, npcId, fr + 2, fr);
    if (self->selectedPocket < 0) {
        goto fail;
    }
    if (*(s16 *) (itemDef + 0xE) == -1) {
        if (*(u16 *) (fr + 2) != item) {
            goto fail;
        }
    }
    self->closeAfterGift = (Npc_DeliverQuestItem(gState + 0x21e4, self->recipient->id, item) == 0);
    Npc_AddFriendship(gState + 0x21e4 + self->recipient->id * 0x2C, 5);
    Screen_PushCurrent(0);
    tmp = Random_GetRange(0, 4);
    obj = *(u8 **) (((u8 *) self) + 0x24);
    Bubble_Show(obj + 0x214, obj, 2, (u16) tmp, 0x3C);
    obj   = *(u8 **) (((u8 *) self) + 0x24);
    npcId = *(u16 *) (obj + 0xA);
    if ((u16) (npcId + 0xFFCB) <= 1) {
        CControllerManager_SendMessage(obj + 0x128, 0x5A, *(u16 *) (gState + self->selectedPocket * 2 + 0x28), 2);
    } else if (npcId == 5) {
        if (item >= 0x132 && item <= 0x148) {
            u8 *q = gState + 0x21e4;
            Npc_SetMood(q + 0xDC, 5, 1);
            q = gState;
            q += 0x4000;
            *(s32 *) (q + 0x4dc) = *(s32 *) (q + 0x814);
            self->closeAfterGift = 0;
            convParams.a         = 0xBF;
            convParams.f0        = 0;
            convParams.b         = 0;
            convParams.c         = 0;
            convParams.f1        = 0;
            convParams.e         = 0x3F;
            convParams.d         = 0x58;
            convParams.f2        = 0;
            Game_OpenMenu(gGame, 0xE, 1, (s32) gWorld->player, ((SW *) &convParams)->a, ((SW *) &convParams)->b);
        }
    }
    Screen_PopCurrent();
    Pocket_RemoveItemAt(gState + 0x18, self->selectedPocket);
    if (self->closeAfterGift != 0) {
        Game_OpenMenu(gGame, 0xC, 1, 0, 0, 0);
    }
    Sound_Play(0x159);
    if (*(u16 *) (fr + 2) != item) {
        return;
    }
    Npc_SetGiftRequest(gState + 0x2fac, self->recipient->id, 0x14B, 0);
    Screen_PushCurrent(0);
    if (fr[0] != 0) {
        CScene_RunScript((u8 *) gWorld->scene, fr[0]);
    }
    Screen_PopCurrent();
    return;
fail:
    Sound_Play(0x171);
}
