/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
#include "m2c.h"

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
    virtual void f9(s32 a);
};

extern "C" {

typedef struct {
    u16 v;
} W16;
typedef struct {
    u16 lo : 8;
    u16 b : 5;
    u16 hi : 3;
} B16;
typedef struct {
    s32 v;
} W32;
typedef struct {
    u16 a, b;
} S16;
typedef struct {
    u8 a, b, c, d;
} S8;

typedef struct {
    void *vt;
    s32 id;
    u8 *sub;
    u8 pad[4];
} Wid;

typedef struct {
    u8 pad[0x28];
    u8 *cur;
    u8 *wid[4];
    u8 *ent[4];
    u8 *e4c;
    B16 f50;
} Obj;

extern W16 data_0211e810;
extern W16 data_02131b10;
extern u16 data_0211e81c[];
extern s32 data_0211e844[];
extern W16 data_0211e814;
extern u8 IOptionPage_vtable[];
extern u8 COptionPageMusic_vtable[];
extern u8 COptionPageSFX_vtable[];
extern u8 COptionPageConcept_vtable[];
extern u8 COptionPageCredits_vtable[];
extern u8 CPageButton_vtable[];
extern u8 CActorStylusPushbutton_vtable[];
extern u8 data_0211e824[];

void Screen_SetVideoModeAndReset(s32);
void Screen_SetDisplayBits(s32);
void Bg_SetControl(s32, W16);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, S16, S8, s32);
void Text_SetLayer(W16);
void Bg_ClearLayerWithTile(s32, s32);
void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
void Text_SetFont(s32, s32, s32);
u8 *Text_GetString(s32);
void Text_DrawLine(s32, s32, s32, u8 *, s32);
u8 *Mem_New(s32, s32, s32);
u8 *CActorSprite_CreateText(void *);
void CActorSprite_CenterTextAt(u8 *, s32, s32);
void IActorStylus_Ctor(u8 *, s32);
void IActorStylus_SetRegionBox(void *, W32, W32, W32, W32);
void Sound_Play(s32);

/* Opens the options: loads the backgrounds and creates the 4 pages (music volume, effects volume, concept art,
 * credits; texts 0x28 to 0x2B), their buttons and the back button. */
void COptionsMenu_Start(Obj *self) {
    u8 fr[0x60];
    u8 *pb;
    u16 *ph;
    u8 *object;
    u8 *firstPage;
    s32 *q;
    s32 acc;
    s32 i;
    s32 j;
    u8 *e;
    u8 *p;
    s32 y;

    Screen_SetVideoModeAndReset(3);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(1, data_0211e810);
    pb    = fr + 0x54;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) (fr + 0x50);
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFile(1, 0x16b4, 1, 0, 0, 0x100, *(S16 *) (fr + 0x50), *(S8 *) (fr + 0x54), 0);
    *(W16 *) fr         = data_02131b10;
    *(W16 *) &self->f50 = *(W16 *) fr;
    acc                 = 1;
    for (i = 0; i < 4; i++) {
        Bg_SetControl(2, *(W16 *) &self->f50);
        pb    = fr + 0x5c;
        pb[0] = 0;
        pb[1] = 0;
        pb[2] = 0;
        pb[3] = 0;
        ph    = (u16 *) (fr + 0x58);
        ph[0] = 0;
        ph[1] = 0;
        Bg_LoadFile(2, data_0211e81c[i], acc, 0, 0, 0x100, *(S16 *) (fr + 0x58), *(S8 *) (fr + 0x5c), 0);
        acc += data_0211e844[i];
        self->f50.b++;
    }
    *(W16 *) (fr + 2) = data_0211e814;
    Bg_SetControl(0, *(W16 *) (fr + 2));
    Text_SetLayer(*(W16 *) (fr + 2));
    Bg_ClearLayerWithTile(0, 0);
    Text_LoadInkPalettes(0x20, 0x21, 6, 0x22, 0);
    Text_LoadInkPalettes(0x20, 0x21, 6, 0x2e, 1);
    Text_SetFont(3, 0, 0);
    Text_DrawLine(1, 0x94, 0xf, Text_GetString(0x27), 1);

    object = Mem_New(0x10, 0, 4);
    if (object != 0) {
        *(u8 **) (fr + 0x3c)  = Text_GetString(0x28);
        ((Wid *) object)->vt  = IOptionPage_vtable;
        ((Wid *) object)->sub = CActorSprite_CreateText(fr + 0x3c);
        CActorSprite_CenterTextAt(((Wid *) object)->sub, 0x94, 0x36);
        *(u32 *) (((Wid *) object)->sub + 4) &= ~1;
        ((Wid *) object)->id = 0x19;
        ((Wid *) object)->vt = COptionPageMusic_vtable;
    }
    self->wid[0] = object;
    object       = Mem_New(0x10, 0, 4);
    if (object != 0) {
        *(u8 **) (fr + 0x40)  = Text_GetString(0x29);
        ((Wid *) object)->vt  = IOptionPage_vtable;
        ((Wid *) object)->sub = CActorSprite_CreateText(fr + 0x40);
        CActorSprite_CenterTextAt(((Wid *) object)->sub, 0x94, 0x48);
        *(u32 *) (((Wid *) object)->sub + 4) &= ~1;
        ((Wid *) object)->id = 0x1a;
        ((Wid *) object)->vt = COptionPageSFX_vtable;
    }
    self->wid[1] = object;
    object       = Mem_New(0x3c, 0, 4);
    if (object != 0) {
        *(u8 **) (fr + 0x44)  = Text_GetString(0x2a);
        ((Wid *) object)->vt  = IOptionPage_vtable;
        ((Wid *) object)->sub = CActorSprite_CreateText(fr + 0x44);
        CActorSprite_CenterTextAt(((Wid *) object)->sub, 0x94, 0x2f);
        *(u32 *) (((Wid *) object)->sub + 4) &= ~1;
        ((Wid *) object)->id = 0x1b;
        ((Wid *) object)->vt = COptionPageConcept_vtable;
    }
    self->wid[2] = object;
    object       = Mem_New(0x18, 0, 4);
    if (object != 0) {
        *(u8 **) (fr + 0x48)  = Text_GetString(0x2b);
        ((Wid *) object)->vt  = IOptionPage_vtable;
        ((Wid *) object)->sub = CActorSprite_CreateText(fr + 0x48);
        CActorSprite_CenterTextAt(((Wid *) object)->sub, 0x94, 0x10);
        *(u32 *) (((Wid *) object)->sub + 4) &= ~1;
        ((Wid *) object)->id = 0x1c;
        ((Wid *) object)->vt = COptionPageCredits_vtable;
    }
    self->wid[3] = object;

    self->cur            = 0;
    *(s32 *) (fr + 0x04) = 0x15000;
    *(s32 *) (fr + 0x18) = 0xc000;
    *(s32 *) (fr + 0x14) = 0xc000;
    *(s32 *) (fr + 0x10) = -0xc000;
    *(s32 *) (fr + 0x0c) = -0xc000;
    for (j = 0, y = 0x36; j < 4; j++, y += 0x28) {
        e = Mem_New(0x98, 0, 4);
        if (e != 0) {
            p = self->wid[j];
            IActorStylus_Ctor(e, 0);
            *(u8 **) e           = CPageButton_vtable;
            *(Obj **) (e + 0x90) = self;
            *(u8 **) (e + 0x94)  = p;
        }
        self->ent[j] = e;
        *(u32 *) (self->ent[j] + 4) &= ~1;
        *(s32 *) (fr + 0x34)           = *(s32 *) (fr + 0x04);
        *(s32 *) (self->ent[j] + 0x50) = *(s32 *) (fr + 0x34);
        *(s32 *) (fr + 0x08)           = y << 12;
        *(s32 *) (fr + 0x38)           = *(s32 *) (fr + 0x08);
        *(s32 *) (self->ent[j] + 0x54) = *(s32 *) (fr + 0x38);
        IActorStylus_SetRegionBox(self->ent[j], *(W32 *) (fr + 0x0c), *(W32 *) (fr + 0x10), *(W32 *) (fr + 0x14),
                                  *(W32 *) (fr + 0x18));
    }

    object = Mem_New(0xa0, 0, 4);
    if (object != 0) {
        IActorStylus_Ctor(object, 0);
        *(u8 **) object          = CActorStylusPushbutton_vtable;
        *(u8 **) (object + 0x90) = data_0211e824;
        *(s32 *) (object + 0x94) = 1;
        *(s32 *) (object + 0x98) = 0;
        object[0x9c]             = 1;
        object[0x9d]             = 0;
        ((VA *) object)->f9(object[0x9d]);
    }
    self->e4c            = object;
    *(s32 *) (fr + 0x1c) = 0x13000;
    *(s32 *) (fr + 0x20) = 0x11000;
    q                    = (s32 *) (self->e4c + 0x50);
    q[0]                 = *(s32 *) (fr + 0x1c);
    *(s32 *) (fr + 0x4c) = *(s32 *) (fr + 0x20);
    q[1]                 = *(s32 *) (fr + 0x4c);
    *(s32 *) (fr + 0x30) = 0x10000;
    *(s32 *) (fr + 0x2c) = 0x10000;
    *(s32 *) (fr + 0x28) = -0x10000;
    *(s32 *) (fr + 0x24) = -0x10000;
    IActorStylus_SetRegionBox(self->e4c, *(W32 *) (fr + 0x24), *(W32 *) (fr + 0x28), *(W32 *) (fr + 0x2c),
                              *(W32 *) (fr + 0x30));

    firstPage = self->wid[0];
    if (self->cur != 0) {
        Sound_Play(0x16a);
        ((VA *) self->cur)->f3();
    }
    ((VA *) firstPage)->f2();
    self->f50.b = ((Wid *) firstPage)->id;
    Bg_SetControl(2, *(W16 *) &self->f50);
    self->cur = firstPage;
}
}
