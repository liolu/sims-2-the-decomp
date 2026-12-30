/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Item {
    u8 pad0[4];
    s32 flags;
    u8 pad8[2];
    u16 h;
    u16 w;
} Item;

typedef struct Sub {
    u8 pad0[4];
    s32 f4;
    s32 f8;
    Item *item;
} Sub;

typedef struct Obj {
    u8 pad0[4];
    s32 id;
    u8 pad8[0x24];
    s32 saved;
    u8 pad30[4];
    Sub *sub;
} Obj;

typedef struct G {
    u8 pad0[0x264];
    s32 state;
    s32 prev;
} G;

Item *World_FindNearestActor(s32, s32, s32, s32, s32, s32, s32);
void Camera_OnStateChange(void);
s32 CBuildMenu_BuildRoomList(Item *);
extern G gCamera;
extern s32 gWorld;

static inline void SetState(s32 s) {
    gCamera.prev  = gCamera.state;
    gCamera.state = s;
    Camera_OnStateChange();
}

/* Locks onto the nearest visible actor (30 units) and switches the camera to state 5, or releases it and restores
 * state +0x2C; a nonzero release forces the release. */
s32 CWatergunController_ToggleLockOn(Obj *self, s32 release) {
    Item *nearest;
    volatile s32 range;

    range   = 0x384000;
    nearest = World_FindNearestActor(gWorld, self->id, -1, -1, 0x384000, -1, 1);
    if (release == 0 && self->sub != NULL) {
        if (gCamera.state != 5 && nearest != NULL && (nearest->flags & 1) == 1 && CBuildMenu_BuildRoomList(nearest) != 0) {
            self->sub->item = nearest;
            self->saved     = gCamera.state;
            SetState(5);
            self->sub->f8 = self->sub->item->w;
            self->sub->f4 = self->sub->item->h;
        } else if (gCamera.state == 5 && self->sub->item != NULL) {
            self->sub->item = NULL;
            SetState(self->saved);
            self->sub->f4 = -1;
        }
    } else if (self->sub != NULL) {
        self->sub->item = NULL;
        SetState(self->saved);
        self->sub->f4 = -1;
    }
    return 0;
}
