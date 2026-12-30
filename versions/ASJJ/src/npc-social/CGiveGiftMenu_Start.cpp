/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
#include "nds_regs.h"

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
    s32 x, y;
} Pos;
typedef struct {
    u8 raw[0x10];
    s32 f10;
    u8 raw2[0x8];
    s16 f1c;
    u8 raw3[0xe];
    s32 f2c;
    s16 f30;
    u8 raw4[0x16];
} Blk;
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9(u8 v);
};

extern "C" {
extern H data_ov006_0214a5c0;
extern H data_ov006_0214a5bc;
extern H data_ov006_0214a5c4;
extern s32 gScreen;
extern u8 *gState;
extern u8 data_ov006_0214a5c8[];
extern u8 CActorStylusPushbutton_vtable[];
extern u8 data_ov006_0214a5d0[];
extern u8 data_ov006_0214a5e0[];
extern u8 CActorGiftPocket_vtable[];
extern Pos data_ov006_0214a720[];
extern GameWorld *gWorld;

void Screen_SetVideoModeAndReset(s32);
void Screen_SetDisplayBits(s32);
void Bg_SetControl(s32, H);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, HH, B4, s32);
void Bg_ClearLayerWithTile(s32, s32);
void Text_SetLayer(H);
void Text_SetFont(s32, s32, s32);
u8 *ObjectDef_GetNpc(s32);
void Bg_CopyFilePalette(s32, s32, s32, s32);
s32 Npc_GetName(u8 *);
void Text_ExpandParams(s32, u8 *);
void Text_SetFirstString(u8 *);
u8 *Text_GetString(s32);
void Text_DrawLine(s32, s32, s32, u8 *, s32);
void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
u8 *Mem_New(s32, s32, s32);
u8 *CActorSprite_CtorAlloc(u8 *, s32);
void CActorSprite_SetResource(u8 *, void *);
void IActorStylus_Ctor(u8 *, u16);
void IActorStylus_SetRegionCircle(u8 *, W);
void IActorStylus_SetRegionBox(u8 *, W, W, W, s32);
void *ObjectDef_GetObject(s32);
void CGiveGiftMenu_SelectPocket(u8 *, s32);
void Screen_PushCurrent(s32);
void CWaitForControllerParams_Ctor(Blk *);
s16 CActor_GetBasicAnim(u8 *, s32);
void Actor_PushController(u8 *, s32, Blk *, s32);
void State_SetInputLock(s32, s32, s32);
void Actor_FaceActor(s32, u8 *, s32);
void Screen_PopCurrent(void);
void ControllerParams_Dtor(Blk *);

/* Opens the gift menu: character portrait and name (text 0x976), one slot per pocket item, give and exit buttons;
 * the two actors face each other. */
void CGiveGiftMenu_Start(u8 *self) {
    struct {
        H h;
        u16 pad;
        W w1;
        s32 v1a[2];
        W w2;
        s32 v1b[2];
        W a, b, c, d;
        HH hh2;
        s32 v2[4];
        s32 t[2];
        HH hh1;
        B4 bb1;
        B4 bb2;
        u8 buf[0x40];
        Blk blk;
    } fr;
    u8 *bytes;
    u8 *npcDef;
    u8 *newObj;
    u8 *obj;
    s32 x, y;
    s32 i;
    void *itemDef;
    s32 *posPtr;
    s32 hero;

    *(u8 **) (self + 0x24) = *(u8 **) (self + 8);
    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(3, data_ov006_0214a5c0);
    bytes                = (u8 *) &fr.bb1;
    bytes[0]             = 0;
    bytes[1]             = 0;
    bytes[2]             = 0;
    bytes[3]             = 0;
    bytes                = (u8 *) &fr.hh1;
    *(u16 *) bytes       = 0;
    *(u16 *) (bytes + 2) = 0;
    Bg_LoadFile(3, 0xe2d, 1, 0x10, 0, 0x10, fr.hh1, fr.bb1, 0x100);
    fr.h = data_ov006_0214a5bc;
    Bg_SetControl(0, fr.h);
    Bg_ClearLayerWithTile(0, 0);
    Text_SetLayer(fr.h);
    Text_SetFont(3, 0, 0);
    npcDef = ObjectDef_GetNpc(((CGiveGiftMenu *) self)->recipient->id);
    Bg_SetControl(1, data_ov006_0214a5c4);
    Bg_ClearLayerWithTile(1, 0);
    bytes    = (u8 *) &fr.bb2;
    bytes[0] = 0;
    bytes[1] = 0;
    bytes[2] = 0;
    bytes[3] = 0;
    fr.hh2.a = 0x14;
    fr.hh2.b = 5;
    Bg_LoadFile(1, *(u16 *) (npcDef + 0xa), 1, 0, 0, 0, fr.hh2, fr.bb2, 1);
    Bg_CopyFilePalette((s32) ((u16 *) ((gScreen << 10) + HW_BG_PLTT) + 0x50), *(u16 *) (npcDef + 0xc), 0x50, 0xb0);
    Text_ExpandParams(Npc_GetName(gState + 0x21e4 + ((CGiveGiftMenu *) self)->recipient->id * 0x2c), fr.buf);
    Text_SetFirstString(fr.buf);
    Text_DrawLine(1, 0x80, 0xc, Text_GetString(0x976), 1);
    Text_LoadInkPalettes(0x20, 1, 0x2e, 0x2e, 0);

    newObj = Mem_New(0x74, 0, 4);
    if (newObj != NULL) {
        newObj = CActorSprite_CtorAlloc(newObj, 0);
    }
    ((CGiveGiftMenu *) self)->frameSprite = newObj;
    obj                                   = ((CGiveGiftMenu *) self)->frameSprite;
    *(s32 *) (obj + 0x14)                 = (*(s32 *) (obj + 0x14) & ~0xf000) | 0x2000;
    obj                                   = ((CGiveGiftMenu *) self)->frameSprite;
    *(s32 *) (obj + 0x14)                 = *(s32 *) (obj + 0x14) & ~0xc00;
    CActorSprite_SetResource(((CGiveGiftMenu *) self)->frameSprite, data_ov006_0214a5c8);
    obj                = ((CGiveGiftMenu *) self)->frameSprite;
    *(s32 *) (obj + 4) = *(s32 *) (obj + 4) & ~1;

    newObj = Mem_New(0xa0, 0, 4);
    if (newObj != NULL) {
        IActorStylus_Ctor(newObj, 0);
        *(u8 **) newObj          = CActorStylusPushbutton_vtable;
        *(u8 **) (newObj + 0x90) = data_ov006_0214a5d0;
        *(s32 *) (newObj + 0x94) = 0;
        *(s32 *) (newObj + 0x98) = 0;
        newObj[0x9c]             = 1;
        newObj[0x9d]             = 0;
        ((VA *) newObj)->f9(newObj[0x9d]);
    }
    ((CGiveGiftMenu *) self)->exitButton = newObj;
    obj                                  = ((CGiveGiftMenu *) self)->exitButton;
    *(s32 *) (obj + 4)                   = *(s32 *) (obj + 4) | 1;
    fr.w1.v                              = 0x10000;
    IActorStylus_SetRegionCircle(((CGiveGiftMenu *) self)->exitButton, fr.w1);
    x                                                      = 0xea000;
    fr.v1a[0]                                              = x;
    fr.v2[0]                                               = x;
    *(s32 *) (((CGiveGiftMenu *) self)->exitButton + 0x50) = x;
    y                                                      = 0x13000;
    fr.v1a[1]                                              = y;
    fr.v2[1]                                               = y;
    *(s32 *) (((CGiveGiftMenu *) self)->exitButton + 0x54) = y;

    newObj = Mem_New(0xa0, 0, 4);
    if (newObj != NULL) {
        IActorStylus_Ctor(newObj, 0);
        *(u8 **) newObj          = CActorStylusPushbutton_vtable;
        *(u8 **) (newObj + 0x90) = data_ov006_0214a5e0;
        *(s32 *) (newObj + 0x94) = 0;
        *(s32 *) (newObj + 0x98) = 0;
        newObj[0x9c]             = 1;
        newObj[0x9d]             = 0;
        ((VA *) newObj)->f9(newObj[0x9d]);
    }
    ((CGiveGiftMenu *) self)->giveButton = newObj;
    obj                                  = ((CGiveGiftMenu *) self)->giveButton;
    *(s32 *) (obj + 4)                   = *(s32 *) (obj + 4) | 1;
    fr.w2.v                              = 0x10000;
    IActorStylus_SetRegionCircle(((CGiveGiftMenu *) self)->giveButton, fr.w2);
    x                                                      = 0x7e000;
    fr.v1b[0]                                              = x;
    fr.v2[2]                                               = x;
    *(s32 *) (((CGiveGiftMenu *) self)->giveButton + 0x50) = x;
    y                                                      = 0x57000;
    fr.v1b[1]                                              = y;
    fr.v2[3]                                               = y;
    *(s32 *) (((CGiveGiftMenu *) self)->giveButton + 0x54) = y;

    for (i = 0; i < ((GameState *) gState)->pocketCount; i++) {
        itemDef = ObjectDef_GetObject(((u16 *) ((GameState *) gState)->pockets)[i]);
        newObj  = Mem_New(0x98, 0, 4);
        if (newObj != NULL) {
            IActorStylus_Ctor(newObj, i);
            *(u8 **) newObj          = CActorGiftPocket_vtable;
            *(u8 **) (newObj + 0x90) = self;
            newObj[0x94]             = 0;
        }
        ((u8 **) (self + 0x34))[i] = newObj;
        obj                        = ((u8 **) (self + 0x34))[i];
        *(s32 *) (obj + 0x14)      = (*(s32 *) (obj + 0x14) & ~0xf000) | (((i + 3) & 0xf) << 12);
        obj                        = ((u8 **) (self + 0x34))[i];
        *(s32 *) (obj + 0x14)      = (*(s32 *) (obj + 0x14) & ~0xc00) | 0x400;
        CActorSprite_SetResource(((u8 **) (self + 0x34))[i], itemDef);
        obj                = ((u8 **) (self + 0x34))[i];
        *(s32 *) (obj + 4) = *(s32 *) (obj + 4) | 1;
        fr.d.v             = 0x20000;
        fr.c.v             = 0x20000;
        fr.b.v             = -0x10000;
        fr.a.v             = -0x10000;
        IActorStylus_SetRegionBox(((u8 **) (self + 0x34))[i], fr.a, fr.b, fr.c, 0x20000);
        newObj    = ((u8 **) (self + 0x34))[i];
        posPtr    = (s32 *) (newObj + 0x50);
        x         = data_ov006_0214a720[i].x;
        fr.t[0]   = x;
        posPtr[0] = x;
        y         = data_ov006_0214a720[i].y;
        fr.t[1]   = y;
        posPtr[1] = y;
    }
    if (((GameState *) gState)->pocketCount == 0) {
        CGiveGiftMenu_SelectPocket(self, -1);
    } else {
        CGiveGiftMenu_SelectPocket(self, 0);
    }
    Screen_PushCurrent(0);
    hero = (s32) gWorld->player;
    CWaitForControllerParams_Ctor(&fr.blk);
    fr.blk.f10 = hero;
    fr.blk.f1c = 0;
    fr.blk.f2c = 0;
    fr.blk.f30 = CActor_GetBasicAnim((u8 *) ((CGiveGiftMenu *) self)->recipient, 1);
    Actor_PushController((u8 *) ((CGiveGiftMenu *) self)->recipient, 8, &fr.blk, 0);
    State_SetInputLock(hero, 1, 0);
    Actor_FaceActor(hero, (u8 *) ((CGiveGiftMenu *) self)->recipient, 0);
    Screen_PopCurrent();
    ((CGiveGiftMenu *) self)->closeAfterGift = 1;
    ControllerParams_Dtor(&fr.blk);
}
}
