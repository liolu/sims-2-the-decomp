/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    s32 x;
    u32 flags;
} Obj;
typedef struct {
    s32 x;
    Obj *a;
    Obj *b;
} It;
typedef struct {
    u16 x, y, w, h;
} Rect;

extern u8 *gState;
extern CPopupManager *gGame;
extern u8 *gStylus;
extern Rect data_02127b30[];
extern u8 *gCardPages;
extern u8 gLoadSave[];

void Game_OpenMenu(void *, s32, s32, s32, s32, s32);
void WirelessSession_Close(void);
void Sound_Play(s32);
s32 Card_HasPage(void *, s32, s32, s32);
void Mem_Set(s32, s32, s32);
void Card_ReadPage(void *, s32, s32, s32, s32, s32);
void Game_ShowPopup(void *, s32, s32, s32, s32, s32);

/* Step 6: the player picks one of 6 slots for the received painting, with a preview (menu 0x2B); the overwrite
 * button saves the type 1 page, with message 0x97B. */
void CTradingGame_UpdateSavePainting(CTradingGame *self) {
    s32 hitSlot;
    u16 touchX;
    u16 touchY;
    StylusState *stylus;
    s32 i;
    s32 loaded;
    s32 prevSlot;
    u16 y;
    u16 w;
    u16 h;
    u16 x;
    s32 hit;
    It *row;

    if (*(s32 *) (*(u8 **) (gState + 0x4000 + 0x79c) + 0x228) == 5) {
        Game_OpenMenu(gGame, 0x18, 0, 0, 0, 0);
        Game_OpenMenu(gGame, 0, 1, 0, 0, 0);
        WirelessSession_Close();
        return;
    }
    hitSlot         = -1;
    ((u8 *) stylus) = gStylus;
    if ((((u32) stylus->touching << 27) >> 31) == 0) {
        return;
    }
    touchX = stylus->x;
    touchY = stylus->y;
    for (i = 0; i < 7; i++) {
        h = data_02127b30[i].h;
        w = data_02127b30[i].w;
        y = data_02127b30[i].y;
        x = data_02127b30[i].x;
        if (touchX >= x && touchX < x + w && touchY >= y && touchY < y + h) {
            hit = 1;
        } else {
            hit = 0;
        }
        if (hit != 0) {
            hitSlot = (s8) (u8) i;
            Sound_Play(0x159);
            break;
        }
    }
    if (hitSlot == 6) {
        prevSlot = self->chosenSlot;
        if (prevSlot >= 0) {
            row = (It *) &self->unk_40 + prevSlot;
            if (row->b != 0 && row->a != 0) {
                row->b->flags &= ~1;
                row->a->flags |= 1;
            }
        }
        self->chosenSlot = hitSlot;
        row              = (It *) &self->unk_40 + self->chosenSlot;
        if (row->b != 0 && row->a != 0) {
            row->a->flags &= ~1;
            row->b->flags |= 1;
        }
        Game_OpenMenu(gGame, 0x2b, 0, 5, self->tradeData, self->chosenSlot);
        return;
    }
    if (hitSlot != -1) {
        if (Card_HasPage(gCardPages, 1, *(s32 *) (gLoadSave + 0xa4), hitSlot) != 0) {
            prevSlot = self->chosenSlot;
            if (prevSlot >= 0) {
                row = (It *) &self->unk_40 + prevSlot;
                if (row->b != 0 && row->a != 0) {
                    row->b->flags &= ~1;
                    row->a->flags |= 1;
                }
            }
            self->chosenSlot = hitSlot;
            row              = (It *) &self->unk_40 + self->chosenSlot;
            if (row->b != 0 && row->a != 0) {
                row->a->flags &= ~1;
                row->b->flags |= 1;
            }
            Mem_Set(self->previewData, 0, 0x4400);
            prevSlot = self->chosenSlot;
            loaded   = Card_HasPage(gCardPages, 1, *(s32 *) (gLoadSave + 0xa4), prevSlot)
                           ? (Card_ReadPage(gCardPages, 1, *(s32 *) (gLoadSave + 0xa4), prevSlot, self->previewData, 0), 1)
                           : 0;
            if (loaded == 0) {
                return;
            }
            Game_OpenMenu(gGame, 0x2b, 0, 5, self->previewData, self->chosenSlot);
            return;
        }
    }
    if (hitSlot != -1) {
        prevSlot = self->chosenSlot;
        if (prevSlot >= 0) {
            row = (It *) &self->unk_40 + prevSlot;
            if (row->b != 0 && row->a != 0) {
                row->b->flags &= ~1;
                row->a->flags |= 1;
            }
        }
        self->chosenSlot = hitSlot;
        row              = (It *) &self->unk_40 + self->chosenSlot;
        if (row->b != 0 && row->a != 0) {
            row->a->flags &= ~1;
            row->b->flags |= 1;
        }
        Game_OpenMenu(gGame, 0x2b, 0, 6, 0, 0);
        return;
    }
    if (self->chosenSlot == -1) {
        return;
    }
    h = data_02127b30[7].h;
    w = data_02127b30[7].w;
    y = data_02127b30[7].y;
    x = data_02127b30[7].x;
    if (touchX >= x && touchX < x + w && touchY >= y && touchY < y + h) {
        hit = 1;
    } else {
        hit = 0;
    }
    if (hit == 0) {
        return;
    }
    Sound_Play(0x159);
    ((Obj *) self->unk_98)->flags &= ~1;
    ((Obj *) self->unk_9C)->flags |= 1;
    if (self->chosenSlot < 6) {
        self->isSong                             = 0;
        self->cardError                          = 0;
        ((CPopupManager *) gGame)->popupCallback = ((u8 *) self) != 0 ? ((u8 *) self) + 0x24 : ((u8 *) self);
        Game_ShowPopup(gGame, 0x97b, 0x97a, 3, 1, 1);
    } else {
        *(s32 *) (*(u8 **) (gState + 0x4000 + 0x79c) + 0x428) = 5;
    }
}
