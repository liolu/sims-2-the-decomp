/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

struct Spr {
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 id;
    u8 padc[0x130 - 0xc];
    s32 f130;
};

struct Obj : VA {
    Spr *spr;
    u8 pad8[8];
    u8 keys[16];
};

struct Group {
    u8 colors[0x38];
    s32 counts[7];
    s32 count;
};

struct List {
    Group groups[8];
    u8 unk2C0[0x20];
    s32 current;
    Spr *items[1];
};

struct Ent {
    u8 pad0[8];
    u16 id;
};

extern "C" {
void Game_ShowPopup(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 Hotel_HasTrashInRoom(void *);
s32 Hotel_IsPenthouseOccupied(void *);
void *Goal_GetPenthouseOccupantNpc(void *);
Ent *ObjectDef_GetNpc(void *);
void *Text_GetString(u16);
void Text_SetFirstString(void *);
void Hotel_RemoveObjectFromCurrentRoom(void *, s32);
void Pocket_AddItem(void *, s32);
void CAnimationControllerParams_Ctor(void *);
void CWaitForControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, void *, s32);
void ControllerParams_Dtor(void *);
s32 World_IsAnyObjectInUse(void *);
s32 Fire_GetCount(void *, s32);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
s32 IInteractable_DoAction(Obj *, s32);
extern s32 gGame;
extern u8 *gState;
extern u8 *gWorld;

static inline s32 FindItem(List *list, Spr *item) {
    s32 i;
    for (i = 0; i < list->groups[list->current].count; i++) {
        if (list->items[i] == item) {
            return i;
        }
    }
    return -1;
}

/* Handles furniture: action 1 picks it up into the pockets, action 8 moves it (opens CPlacementMenu). Refused if
 * pockets are full, objects are trashed, there is a fire, an object is in use or the penthouse is occupied. */
s32 IInteractablePlaceable_DoAction(Obj *self, s32 actionIndex) {
    u8 animParams[0x3c];
    u8 waitParams[0x48];
    s32 g = gGame;
    u8 c  = self->keys[actionIndex];

    if (c == 1) {
        if (((GameWorld *) gWorld)->roomId != 9 && ((GameWorld *) gWorld)->roomId != 5) {
            if (Hotel_HasTrashInRoom(((GameState *) gState)->hotel)) {
                Game_ShowPopup(gGame, 0x98c, -1, 0, 0, 1);
                return 0;
            }
            if (((GameState *) gState)->pocketCount >= 6) {
                Game_ShowPopup(gGame, 0x98b, 0x98a, 0, 0, 1);
                return 0;
            }
            if (Hotel_IsPenthouseOccupied(((GameState *) gState)->hotel)) {
                Text_SetFirstString(Text_GetString(
                    ObjectDef_GetNpc(Goal_GetPenthouseOccupantNpc((u8 *) &((GameState *) gState)->mission))->id));
                Game_ShowPopup(gGame, 0x98f, -1, 0, 0, 1);
                return 0;
            }
            {
                List *list = (List *) ((GameState *) gState)->hotel;
                if (list->current != -1) {
                    Hotel_RemoveObjectFromCurrentRoom(list, FindItem(list, self->spr));
                }
            }
        }
        Pocket_AddItem(((GameState *) gState)->player, self->spr->id);
        CAnimationControllerParams_Ctor(animParams);
        ((CAnimationControllerParams *) animParams)->animId = 0xb1;
        Actor_PushController((void *) ((GameWorld *) gWorld)->player, 3, animParams, 0);
        self->spr->flags |= 0x82;
        self->spr->f130 = 0;
        if (self != 0) {
            self->f1();
        }
        ControllerParams_Dtor(animParams);
        return 0;
    } else if (c == 8) {
        if (Hotel_HasTrashInRoom(((GameState *) gState)->hotel)) {
            Game_ShowPopup(gGame, 0x98c, -1, 0, 0, 1);
            return 0;
        }
        if (World_IsAnyObjectInUse(gWorld)) {
            Game_ShowPopup(gGame, 0x98d, -1, 0, 0, 1);
            return 0;
        }
        if (Fire_GetCount(gState + 0x4620, ((GameWorld *) gWorld)->roomId)) {
            Game_ShowPopup(gGame, 0x98e, -1, 0, 0, 1);
            return 0;
        }
        if (Hotel_IsPenthouseOccupied(((GameState *) gState)->hotel)) {
            Text_SetFirstString(
                Text_GetString(ObjectDef_GetNpc(Goal_GetPenthouseOccupantNpc((u8 *) &((GameState *) gState)->mission))->id));
            Game_ShowPopup(gGame, 0x98f, -1, 0, 0, 1);
            return 0;
        }
        CWaitForControllerParams_Ctor(waitParams);
        Actor_PushController((void *) ((GameWorld *) gWorld)->player, 8, waitParams, 0);
        Game_OpenMenu(g, 0x14, 1, 2, (s32) self->spr, 0);
        ControllerParams_Dtor(waitParams);
        return 2;
    }
    return IInteractable_DoAction(self, actionIndex);
}
}
