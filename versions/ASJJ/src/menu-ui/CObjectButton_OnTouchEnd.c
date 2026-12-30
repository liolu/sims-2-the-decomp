/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern GameState *gState;
typedef struct {
    s32 x, y;
} V2;
typedef struct {
    s32 v;
} W;
extern V2 data_0213fc54[];
extern const u16 data_02127274[];

void CObjectButton_EndTransition(u8 *, s32);
void CObjectButton_UpdatePosition(u8 *, V2 *);
void CPlacementMenu_MoveObject(void *, s32, s32);
u8 CObjectButton_CanPlaceAt(u8 *, s32, s32, s32, s32);
void CGridObject_SetSize(u8 *, s32, s32);
void IActorStylus_SetRegionBox(u8 *, W, W, W, s32);
void CActorSprite_SetResource(u8 *, s32);
void Palette_LoadObjFile(s32, s32, s32);
void Palette_LoadBgData(void *, s32, s32);

typedef struct {
    s32 a;
    u8 b4;
    u8 pad[3];
} Ent;

typedef struct {
    s32 base;
    u8 pad[0x10];
    u8 n;
    u8 pad2[7];
    s32 offs[1];
} Hdr;

static inline u8 *Data(Hdr *t) {
    return (u8 *) t->base + (s32) ((u8 *) (t->n * 4) + (s32) &t->offs[0]);
}
static inline Ent *Entry(u8 *p) {
    return &((Ent *) Data(*(Hdr **) (*(u8 **) (p + 0x128) + 0x140)))[*(s32 *) (p + 0x15c)];
}

/* Drops the furniture: records it in the room, puts it in the pocket, or returns it to its original place if the
 * spot is forbidden. */
void CObjectButton_OnTouchEnd(CObjectButton *self) {
    volatile s32 fr[20];
    s32 isCancelled;
    s32 a;
    s32 x;
    s32 y;
    s32 halfWidth;
    s32 halfHeight;
    u8 isPlaceOk;
    u8 v;
    u8 *o;
    s32 *src;
    u8 *saveEntry;
    s32 i;
    V2 *homePos;
    V2 *cursorPos;

    if (self->isUsed == 0) {
        return;
    }
    if (self->isPlaceable == 0) {
        return;
    }
    if (self->isDragging == 0) {
        return;
    }
    isCancelled = 0;
    if (self->isInTransition != 0 || (self->isFromPocket != 0 && self->hasSwitchedArea != 0 && self->canPlace == 0)) {
        CObjectButton_EndTransition(((u8 *) self), 1);
        isCancelled = 1;
        if (self->isFromPocket != 0) {
            self->hasSwitchedArea = 0;
            *(u32 *) ((u8 *) self->roomActor + 4) &= ~1;
        }
    }
    if (isCancelled == 0 &&
        ((self->isFromPocket != 0 && self->hasSwitchedArea != 0) || (self->isFromPocket == 0 && self->hasSwitchedArea == 0))) {
        *(s32 *) (((u8 *) self) + 0x14c) = *(s32 *) (((u8 *) self) + 0x154);
        self->cellY                      = self->oldCellY;
        self->wallIndex                  = self->oldWallIndex;
        o                                = self->menu;
        if (o[0x58] != 0) {
            src = (s32 *) (o + 0x50);
        } else {
            src = (s32 *) (o + 0x48);
        }
        x      = src[0];
        fr[18] = x;
        fr[0]  = x;
        y      = src[1];
        fr[19] = y;
        fr[1]  = y;
        CObjectButton_UpdatePosition(((u8 *) self), (V2 *) &fr[0]);
        self->footprintAttr          = (self->footprintAttr & ~0xf000) | 0xa000;
        fr[6]                        = 0;
        fr[9]                        = 0;
        *(s32 *) (self->menu + 0xa0) = 0;
        if (self->isFromPocket != 0) {
            CPlacementMenu_MoveObject(self->menu, self->id, 1);
        }
        x             = self->footprintX;
        isPlaceOk     = 0;
        fr[10]        = x;
        self->screenX = x;
        y             = self->footprintY;
        fr[11]        = y;
        self->screenY = y;
        self->flags &= ~1;
        if (*(s32 *) ((u8 *) self->interactable + 0x30) == 0) {
            halfHeight = self->halfHeight;
            halfWidth  = self->halfWidth;
            if (halfWidth == halfHeight) {
                isPlaceOk = 1;
            } else {
                x         = ((s32) self->model + ((halfWidth << 1) >> 1) - ((halfHeight << 1) >> 1)) << 12;
                fr[7]     = x;
                fr[12]    = x;
                y         = (self->cellY + ((halfHeight << 1) >> 1) - ((halfWidth << 1) >> 1)) << 12;
                fr[8]     = y;
                fr[13]    = y;
                isPlaceOk = CObjectButton_CanPlaceAt(((u8 *) self), fr[12] >> 12, fr[13] >> 12, halfHeight, halfWidth);
            }
        }
        saveEntry = gState->hotel;
        saveEntry = saveEntry + *(s32 *) (saveEntry + 0x2e0) * 0x58 + (self->id << 2);
        if (*(s32 *) ((u8 *) self->interactable + 0x30) == 0) {
            saveEntry[1] = (s32) self->model;
            saveEntry[2] = self->cellY;
            saveEntry[3] = self->direction;
        } else {
            ((u8 *) self)[0x168] = Entry(((u8 *) self))->b4;
            saveEntry[1]         = self->wallIndex;
            if (self->direction & 1) {
                v = self->cellY;
            } else {
                v = (s32) self->model;
            }
            saveEntry[2] = v;
            saveEntry[3] = Entry(((u8 *) self))->b4;
            if (self->direction & 1) {
                CGridObject_SetSize((u8 *) &self->scale.x, *(s32 *) ((u8 *) self->interactable + 0x24),
                                    *(s32 *) ((u8 *) self->interactable + 0x20));
            } else {
                CGridObject_SetSize((u8 *) &self->scale.x, *(s32 *) ((u8 *) self->interactable + 0x20),
                                    *(s32 *) ((u8 *) self->interactable + 0x24));
            }
            {
                s32 r2 = self->halfHeight << 15;
                fr[5]  = r2;
                fr[4]  = self->halfWidth << 15;
                fr[3]  = 0;
                fr[2]  = 0;
                IActorStylus_SetRegionBox(((u8 *) self), *(W *) &fr[2], *(W *) &fr[3], *(W *) &fr[4], r2);
            }
        }
        o                            = self->menu;
        *(u8 **) (o + 0x11c)         = ((u8 *) self);
        (*(u8 **) (o + 0x128))[0x94] = isPlaceOk;
    } else {
        if (self->isFromPocket == 0) {
            CPlacementMenu_MoveObject(self->menu, self->id, 0);
        }
        if (isCancelled) {
            CActorSprite_SetResource(((u8 *) self), *(s32 *) (((u8 *) self) + 0x134));
        }
        homePos            = &data_0213fc54[self->id];
        x                  = homePos->x;
        fr[14]             = x;
        self->screenX      = x;
        y                  = homePos->y;
        fr[15]             = y;
        self->screenY      = y;
        self->velocity.y   = ((u32) self->velocity.y & ~0xc00) | 0x400;
        cursorPos          = (V2 *) (*(u8 **) (self->menu + 0x124) + 0x50);
        x                  = self->screenX;
        fr[16]             = x;
        cursorPos->x       = x;
        y                  = self->screenY;
        fr[17]             = y;
        cursorPos->y       = y;
        (self->menu)[0x5a] = 1;
        Palette_LoadObjFile(0x8a5, 0x80, 0x10);
    }
    {
        u8 *q;
        s32 j;
        self->hasSwitchedArea = 0;
        (self->menu)[0x59]    = 0;
        q                     = self->menu;
        for (j = 0; j < (*(u8 **) (q + 0x140))[0x14]; j++) {
            *(u16 *) (q + (j + 3) * 2 + 0x28) = data_02127274[3];
        }
        Palette_LoadBgData(q + 0x28, 0xf0, 0x10);
    }
    o = self->menu;
    if (*(s32 *) (o + 0x5c) == 2) {
        *(s32 *) (o + 0x5c) = 1;
    }
}
