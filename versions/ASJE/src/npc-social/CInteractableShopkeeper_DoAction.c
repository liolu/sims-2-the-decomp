/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct Edit {
    s32 unk_00;
    u8 *unk_04;
    s32 len;
    s32 pos;
    u8 buf[1];
} Edit;

typedef struct Msg {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    void *unk_10;
    s32 unk_14;
    s32 unk_18;
    s16 unk_1C;
    s16 unk_1E;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
    s32 unk_40;
    s32 unk_44;
    s32 unk_48;
} Msg;

void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
void *CWaitForControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, Msg *, void *);
void ControllerParams_Dtor(void *);
extern s32 gGame;
extern u8 *gState;
extern GameWorld *gWorld;

static inline void addMoney(s32 amt) {
    u8 *g = gState;
    u8 *e = g + 0x2f60;
    s32 t;
    *(s32 *) (g + 0x2000 + 0xf60) = *(s32 *) (g + 0x2000 + 0xf60) + amt;
    t                             = *(s32 *) (g + 0x2000 + 0xf60);
    if (t > 0xf423f) {
        *(s32 *) e = 0xf423f;
    } else if (t < 0) {
        *(s32 *) e = 0;
    }
    e[0xc]           = 1;
    *(s32 *) (e + 4) = *(s32 *) (e + 4) + amt;
    t                = *(s32 *) (e + 4);
    if (t > 0xf423f || t < 0) {
        *(s32 *) (e + 4) = 0xf423f;
    }
}

static inline void insertChar(Edit *ed, u8 c) {
    s32 i;
    for (i = ed->len; i > ed->pos; i--) {
        ed->buf[i] = ed->buf[(u32) (i - 1)];
    }
    ed->buf[ed->pos] = c;
    ed->pos++;
    ed->len++;
}

/* Shopkeeper: opens CBuyMenu (0x2B) or CBuildMenu (0x2C), or buys from the player: ship part $150, gourd $20, bar
 * $40; by ten $1500, $200 and $400. */
s32 CInteractableShopkeeper_DoAction(Edit *menu, s32 actionIndex) {
    Msg waitParams;
    u8 *hero;

    switch (menu->buf[actionIndex]) {
        case 0x2b:
            Game_OpenMenu(gGame, 0x25, 1, *(u16 *) (menu->unk_04 + 0xa), 0, 0);
            break;
        case 0x2c:
            CWaitForControllerParams_Ctor(&waitParams);
            hero              = *(u8 **) (((u8 *) gWorld) + 0xf8);
            waitParams.unk_1C = 0;
            waitParams.unk_2C = 0;
            waitParams.unk_10 = hero;
            Actor_PushController(menu->unk_04, 8, &waitParams, 0);
            waitParams.unk_1C = 0;
            waitParams.unk_2C = 0;
            waitParams.unk_10 = menu->unk_04;
            Actor_PushController(hero, 8, &waitParams, 0);
            Game_OpenMenu(gGame, 0x20, 1, (s32) hero, (s32) menu->unk_04, 0);
            ControllerParams_Dtor(&waitParams);
            break;
        case 0x42:
            addMoney(0x5dc);
            ((GameState *) gState)->player[15] -= 10;
            menu->len = 0;
            menu->pos = 0;
            if (*(u16 *) (menu->unk_04 + 0xa) == 0x2c) {
                insertChar(menu, 0x2c);
            } else {
                insertChar(menu, 0x2b);
            }
            if (((GameState *) gState)->player[15] >= 10) {
                insertChar(menu, 0x42);
            }
            if (((GameState *) gState)->player[15] >= 1) {
                insertChar(menu, 0x41);
            }
            return 4;
        case 0x41:
            addMoney(0x96);
            ((GameState *) gState)->player[15] -= 1;
            menu->len = 0;
            menu->pos = 0;
            if (*(u16 *) (menu->unk_04 + 0xa) == 0x2c) {
                insertChar(menu, 0x2c);
            } else {
                insertChar(menu, 0x2b);
            }
            if (((GameState *) gState)->player[15] >= 10) {
                insertChar(menu, 0x42);
            }
            if (((GameState *) gState)->player[15] >= 1) {
                insertChar(menu, 0x41);
            }
            return 4;
        case 0x44:
            addMoney(0xc8);
            ((GameState *) gState)->player[14] -= 10;
            menu->len = 0;
            menu->pos = 0;
            if (*(u16 *) (menu->unk_04 + 0xa) == 0x2c) {
                insertChar(menu, 0x2c);
            } else {
                insertChar(menu, 0x2b);
            }
            if (((GameState *) gState)->player[14] >= 10) {
                insertChar(menu, 0x44);
            }
            if (((GameState *) gState)->player[14] >= 1) {
                insertChar(menu, 0x43);
            }
            return 4;
        case 0x43:
            addMoney(0x14);
            ((GameState *) gState)->player[14] -= 1;
            menu->len = 0;
            menu->pos = 0;
            if (*(u16 *) (menu->unk_04 + 0xa) == 0x2c) {
                insertChar(menu, 0x2c);
            } else {
                insertChar(menu, 0x2b);
            }
            if (((GameState *) gState)->player[14] >= 10) {
                insertChar(menu, 0x44);
            }
            if (((GameState *) gState)->player[14] >= 1) {
                insertChar(menu, 0x43);
            }
            return 4;
        case 0x46:
            addMoney(0x190);
            ((GameState *) gState)->player[12] -= 10;
            menu->len = 0;
            menu->pos = 0;
            if (*(u16 *) (menu->unk_04 + 0xa) == 0x2c) {
                insertChar(menu, 0x2c);
            } else {
                insertChar(menu, 0x2b);
            }
            if (((GameState *) gState)->player[12] >= 10) {
                insertChar(menu, 0x46);
            }
            if (((GameState *) gState)->player[12] >= 1) {
                insertChar(menu, 0x45);
            }
            return 4;
        case 0x45:
            addMoney(0x28);
            ((GameState *) gState)->player[12] -= 1;
            menu->len = 0;
            menu->pos = 0;
            if (*(u16 *) (menu->unk_04 + 0xa) == 0x2c) {
                insertChar(menu, 0x2c);
            } else {
                insertChar(menu, 0x2b);
            }
            if (((GameState *) gState)->player[12] >= 10) {
                insertChar(menu, 0x46);
            }
            if (((GameState *) gState)->player[12] >= 1) {
                insertChar(menu, 0x45);
            }
            return 4;
    }
    return 2;
}
