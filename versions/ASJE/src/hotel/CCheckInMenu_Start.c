/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 v;
} H;
typedef struct {
    u16 a, b;
} HH;
typedef struct {
    u8 a, b, c, d;
} B4;
typedef struct {
    s32 v;
} W;
typedef struct {
    s32 a, b;
} V;
typedef struct {
    s32 x, y, z;
} V3;
typedef struct {
    W a;
    volatile s32 b;
} VW;
typedef struct {
    u8 raw[0x10];
    s32 x, y, z;
    u8 raw2[0x14];
} Blk60;
typedef struct {
    u8 raw[0x1c];
    s16 f1c;
    u8 raw2[0x2e];
} Blk90;

extern u16 data_ov004_0214a684;
extern u16 data_ov004_0214a680;
extern s32 gScreen;
extern GameWorld *gWorld;
extern GameState *gState;
extern u8 data_ov004_0214a688[];
extern u8 data_ov004_0214a690[];
extern u8 data_ov004_0214a698[];
extern u8 data_ov004_0214a660[];
extern u8 data_ov004_0214a658[];

void Screen_SetVideoModeAndReset(s32);
void Screen_SetDisplayBits(s32);
void Bg_SetControl(s32, H);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, HH, B4, s32);
void Text_SetLayer(H);
void Bg_ClearLayerWithTile(s32, s32);
void State_SetInputLock(u8 *, s32, s32);
void CWaitForControllerParams_Ctor(void *);
void Actor_PushController(u8 *, s32, void *, s32);
void CGradualLookAtControllerParams_Ctor(void *);
void ControllerParams_Dtor(void *);
void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
void CActorSprite_Create(u8 *, s32, void *, W, s32, s32);
s32 Npc_IsRoomVacant(u8 *, u32);
s32 State_GetFlag(u8 *, s32);
s32 Hotel_IsRoomBuilt(u8 *, u32);
void CActorSprite_SetFrame(u8 *, s32);
u16 Npc_GetRoomOccupant(u8 *, u32);
void *ObjectDef_GetEntry(s32);

static inline void Mk(u8 *o, s32 id, void *res, s32 x, s32 y) {
    VW v;
    v.b   = y;
    v.a.v = x;
    CActorSprite_Create(o, id, res, v.a, y, 0);
}

/* Opens the hotel register: background 0x86F, guest and player face each other, then a free icon, unavailable icon
 * or occupant portrait for five rooms. */
void CCheckInMenu_Start(CCheckInMenu *self) {
    u16 topBgControl;
    u16 textBgControl;
    struct {
        V v30, v38;
        V3 c40, c4c;
        HH hh58;
        B4 bb5c;
        Blk60 b60;
        Blk90 b90;
    } fr;
    u8 *pp;
    s32 *p;
    s32 x, y, z;
    u8 i;
    u8 roomId;

    topBgControl  = data_ov004_0214a684;
    textBgControl = data_ov004_0214a680;
    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(0, *(H *) &topBgControl);
    pp                = (u8 *) &fr.bb5c;
    pp[0]             = 0;
    pp[1]             = 0;
    pp[2]             = 0;
    pp[3]             = 0;
    pp                = (u8 *) &fr.hh58;
    *(u16 *) pp       = 0;
    *(u16 *) (pp + 2) = 0;
    Bg_LoadFile(0, 0x86f, 1, 0, 0, 0x100, fr.hh58, fr.bb5c, 0);
    Text_SetLayer(*(H *) &textBgControl);
    Bg_SetControl(1, *(H *) &textBgControl);
    Bg_ClearLayerWithTile(1, 0);
    self->needsRedraw = 1;
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    State_SetInputLock(*(u8 **) (((u8 *) gWorld) + 0xf8), 1, 0);
    if (self->viewOnly == 0) {
        *(u8 **) (((u8 *) self) + 0x28) = *(u8 **) (((u8 *) gState) + ((u8 *) self)[0x25] * 0x2c + 0x2200);
        CWaitForControllerParams_Ctor(&fr.b90);
        fr.b90.f1c = 0;
        Actor_PushController(*(u8 **) (((u8 *) self) + 0x28), 8, &fr.b90, 0);
        CGradualLookAtControllerParams_Ctor(&fr.b60);
        p        = (s32 *) &self->guestActor->pos.x;
        x        = p[0];
        fr.c40.x = x;
        fr.b60.x = x;
        y        = p[1];
        fr.c40.y = y;
        fr.b60.y = y;
        z        = p[2];
        fr.c40.z = z;
        fr.b60.z = z;
        Actor_PushController(*(u8 **) (((u8 *) gWorld) + 0xf8), 0x10, &fr.b60, 0);
        p        = (s32 *) &gWorld->player->pos.x;
        x        = p[0];
        fr.c4c.x = x;
        fr.b60.x = x;
        y        = p[1];
        fr.c4c.y = y;
        fr.b60.y = y;
        z        = p[2];
        fr.c4c.z = z;
        fr.b60.z = z;
        Actor_PushController(*(u8 **) (((u8 *) self) + 0x28), 0x10, &fr.b60, 0);
        ControllerParams_Dtor(&fr.b60);
        ControllerParams_Dtor(&fr.b90);
    }
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    Text_LoadInkPalettes(0x20, 0x22, 0x22, 0x20, 0);
    Mk((u8 *) &self->closePressedSprite, 1, data_ov004_0214a688, 0xe5000, 0xaa000);
    Mk((u8 *) self + 0x30, 2, data_ov004_0214a690, 0xe5000, 0xaa000);
    *(u32 *) (self->closePressedSprite + 4) &= ~1;
    for (i = 0; i < 5; i++) {
        roomId = data_ov004_0214a660[i];
        if (Npc_IsRoomVacant(((u8 *) gState) + 0x21dc, roomId) != 0 ||
            (State_GetFlag(((u8 *) gState), 0x15) == 0 && roomId == 0x14)) {
            fr.v30.a = 0x14000;
            fr.v30.b = data_ov004_0214a658[i] << 12;
            CActorSprite_Create((u8 *) self + 0x34 + i * 4, i + 3, data_ov004_0214a698, *(W *) &fr.v30, fr.v30.b, 0);
            if (Hotel_IsRoomBuilt(((u8 *) gState) + 0x41f8, roomId) == 0 ||
                (State_GetFlag(((u8 *) gState), 0x15) == 0 && roomId == 0x14)) {
                CActorSprite_SetFrame(((u8 **) ((u8 *) self + 0x34))[i], 1);
            }
        } else {
            fr.v38.a = 0x14000;
            fr.v38.b = data_ov004_0214a658[i] << 12;
            CActorSprite_Create((u8 *) self + 0x34 + i * 4, i + 3,
                                ObjectDef_GetEntry(Npc_GetRoomOccupant(gState->npcs, roomId) + 2), *(W *) &fr.v38, fr.v38.b,
                                0);
        }
    }
}
