/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern GameState *gState;

typedef struct {
    s32 v;
} W;
typedef struct {
    s32 x, y;
} V2;
typedef struct {
    W w1;
    W w2;
    W w3;
    s32 v;
    V2 e;
    V2 p;
    V2 q;
    V2 e2;
} FR;

void CGridObject_SetSize(u8 *a, s32 b, s32 c);
void IActorStylus_SetRegionBox(u8 *a, W b, W c, W d, s32 e);
void CObjectButton_UpdatePosition(u8 *a, V2 *b);
void RoomGrid_PlaceActor(s32 a, s32 b, s32 c, s32 d, s32 e);

/* Rotates the furniture a quarter turn around its center, records the new direction in the room and moves the 3D
 * actor. */
void CObjectButton_Rotate(CObjectButton *self) {
    FR f;
    s32 halfWidth;
    s32 halfHeight;
    s32 x;
    s32 y;
    u8 *saveEntry;
    s32 *scrollPos;

    halfWidth                        = self->halfWidth;
    halfHeight                       = self->halfHeight;
    x                                = ((s32) self->model + ((halfWidth << 1) >> 1) - ((halfHeight << 1) >> 1)) << 12;
    f.p.x                            = x;
    f.q.x                            = x;
    y                                = (self->cellY + ((halfHeight << 1) >> 1) - ((halfWidth << 1) >> 1)) << 12;
    f.p.y                            = y;
    f.q.y                            = y;
    self->direction                  = (u8) ((self->direction + 1) & 3);
    *(s32 *) (((u8 *) self) + 0x14c) = f.q.x >> 12;
    self->cellY                      = f.q.y >> 12;
    saveEntry                        = gState->hotel;
    saveEntry                        = saveEntry + *(s32 *) (saveEntry + 0x2e0) * 0x58 + (self->id << 2);
    saveEntry[1]                     = (u8) * (s32 *) &self->model;
    saveEntry[2]                     = (u8) * (s32 *) &self->cellY;
    saveEntry[3]                     = self->direction;
    if ((self->direction & 1) != 0) {
        CGridObject_SetSize((u8 *) &self->scale.x, *(s32 *) ((s32) self->interactable + 0x24),
                            *(s32 *) ((s32) self->interactable + 0x20));
    } else {
        CGridObject_SetSize((u8 *) &self->scale.x, *(s32 *) ((s32) self->interactable + 0x20),
                            *(s32 *) ((s32) self->interactable + 0x24));
    }
    if (self->halfWidth != self->halfHeight) {
        s32 r2 = self->halfHeight;
        s32 r1 = self->halfWidth;
        f.v    = r2 << 15;
        f.w3.v = r1 << 15;
        r2     = f.v;
        f.w2.v = 0;
        f.w1.v = 0;
        IActorStylus_SetRegionBox(((u8 *) self), f.w1, f.w2, f.w3, r2);
    }
    if (*(u8 *) ((s32) self->menu + 0x58) != 0) {
        scrollPos = (s32 *) ((s32) self->menu + 0x50);
    } else {
        scrollPos = (s32 *) ((s32) self->menu + 0x48);
    }
    x      = scrollPos[0];
    f.e2.x = x;
    f.e.x  = x;
    y      = scrollPos[1];
    f.e2.y = y;
    f.e.y  = y;
    CObjectButton_UpdatePosition(((u8 *) self), &f.e);
    RoomGrid_PlaceActor((s32) self->roomActor, (s32) self->model, self->cellY, self->direction,
                        *(s32 *) ((s32) self->menu + 0x140));
}
