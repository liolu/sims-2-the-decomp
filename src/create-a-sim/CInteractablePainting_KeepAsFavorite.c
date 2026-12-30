/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u8 d[0x300];
} PalD;
typedef struct {
    PalD d;
    u8 f300;
    u8 f301;
} Pal;

typedef struct {
    u8 p0[4];
    u8 *f4;
    s32 f8;
    s32 fc;
    u8 keys[0x14];
    Pal *f24;
} Obj;

extern GameState *gState;
extern u8 *gGame;
extern GameWorld *gWorld;
extern s32 gScreen;
extern Pal gPaintings[];

s32 Pocket_FindItem(u8 *, u32);
void Pocket_RemoveItemAt(void *, s32);
void Pocket_AddItem(void *, s32);
s32 Game_ShowPopup(u8 *a, u32 b, u32 c, u32 d, u32 e, u32 f);
void Hotel_RemoveObject(u8 *, s32, s32);
void CControllerManager_SendMessage(void *, s32, void *, s32);

/* Keeps this painting as favorite: replaces the old object 0x16 (pocket or room), copies the picture to
 * gPaintings[5], empties the easel and pockets object 0x16. Returns 4, or 0 if the pockets are full. */
s32 CInteractablePainting_KeepAsFavorite(Obj *self) {
    u8 *playerData;
    u8 *hotelData;
    s32 pocketSlot;
    s32 j;
    s32 removed;
    s32 i;
    u8 *room;
    Pal *favorite;
    s32 k;
    s32 x;
    u8 *t;
    s32 v;
    u8 *q = (u8 *) self;

    playerData = gState->player;
    pocketSlot = Pocket_FindItem(playerData, 0x16);
    if (pocketSlot != 6) {
        Pocket_RemoveItemAt(playerData, pocketSlot);
    }
    if (*(s32 *) (playerData + 0x2144) >= 6) {
        Game_ShowPopup(gGame, 0x98b, 0x98a, 0, 0, 1);
        return 0;
    }
    removed   = 0;
    hotelData = gState->hotel;
    for (i = 0; i < 6; i++) {
        room = hotelData + i * 0x58;
        for (j = 0; j < *(s32 *) (room + 0x54); j++) {
            if (room[j * 4] == 0x16) {
                Hotel_RemoveObject(hotelData, i, j);
                removed = 1;
                break;
            }
        }
        if (removed) {
            break;
        }
    }
    {
        Pal *src       = self->f24;
        favorite       = &gPaintings[5];
        favorite->d    = src->d;
        favorite->f300 = src->f300;
        favorite->f301 = src->f301;
    }
    favorite->f300 |= 1;
    favorite->f300 |= 2;
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    CControllerManager_SendMessage(self->f4 + 0x128, 8, gWorld->player, 2);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    self->f8 = 0;
    self->fc = 0;
    k        = self->f8;
    x        = self->fc;
    while (k > x) {
        t = q + (k - 1);
        v = t[0x10];
        t = q + k;
        k -= 1;
        t[0x10] = v;
        x       = self->fc;
    }
    t       = q + x;
    t[0x10] = 0x25;
    self->fc++;
    self->f8++;
    Pocket_AddItem(playerData, 0x16);
    return 4;
}
