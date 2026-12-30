/* compiler: 1.2/sp2p3 */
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
    u8 a, b;
    u16 c;
} Ent;
typedef struct {
    u8 a, b;
} P2;
typedef struct {
    s16 x, y, w, h;
} Rc;
typedef struct {
    u8 raw[8];
} Def;

typedef struct {
    u8 raw[0x24];
    u8 **objs;
    s32 off;
    u8 list[0x40];
    u32 count;
    u32 sel;
    u32 shown;
} Menu;

extern u8 gLoadSave[];
extern s32 gCardPages;
extern u8 *gState;
extern GameWorld *gWorld;
extern H data_ov005_0214a5d8;
extern H data_ov005_0214a5dc;
extern H data_ov005_0214a5e0;
extern P2 data_ov005_0214a5e8[];
extern P2 data_ov005_0214a5f4[];
extern Def data_ov005_0214a604[];
extern Rc data_ov005_0214a644[];
extern Ent gHotelMusics[];
extern u8 CSongButton_vtable[];
extern u8 CPushButton_vtable[];

void Screen_SetVideoModeAndReset(s32);
void Screen_SetDisplayBits(s32);
void Bg_SetControl(s32, H);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, HH, B4, s32);
void Bg_ClearLayerWithTile(s32, s32);
void Text_SetLayer(H);
void Text_SetFont(s32, s32, s32);
u8 *Text_GetString(s32);
void Text_DrawLine(s32, s32, s32, u8 *, s32);
s32 Card_HasPage(s32, s32, s32, s32);
s32 State_GetFlag(u8 *, s32);
u8 **Mem_NewArray(s32, s32, s32);
u8 *Mem_New(s32, s32, s32);
void IActorStylus_Ctor(u8 *, s32);
void CActorSprite_SetPaletteSlot(u8 *, s32);
void CActorSprite_SetResource(u8 *, void *);
void IActorStylus_SetRegionBox(u8 *, W, W, W, s32);
s32 Time_GetDayPeriod(u8 *);
s32 Room_GetMusic(u32, s32);
void CActorSprite_SetFrame(u8 *, s32);
void Bg_ClearLayer(s32);

/* Opens the music choice: lists the three player songs present on the card then the unlocked ones, five visible,
 * and selects the room's one. */
void CHotelMusicMenu_Start(Menu *self) {
    struct {
        H h30;
        H h32;
        s32 v34[2];
        W a, b, c, d;
        s32 v4c[2];
        HH hh1;
        B4 bb1;
        HH hh2;
        B4 bb2;
    } fr;
    u8 *pp;
    u16 hv;
    s32 i;
    u8 *objB;
    u8 *objA;
    Def *def;
    s32 x, y;
    s16 rx, ry, rw, rh;
    s32 d;
    u8 *b;
    s32 w;
    u32 c;
    u32 n;
    u32 k;
    u32 s;
    u32 m;
    u8 e;
    u8 *p;

    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(3, data_ov005_0214a5dc);
    pp                = (u8 *) &fr.bb1;
    pp[0]             = 0;
    pp[1]             = 0;
    pp[2]             = 0;
    pp[3]             = 0;
    pp                = (u8 *) &fr.hh1;
    *(u16 *) pp       = 0;
    *(u16 *) (pp + 2) = 0;
    Bg_LoadFile(3, 0x1808, 1, 0, 0, 0, fr.hh1, fr.bb1, 0);
    Bg_SetControl(2, data_ov005_0214a5d8);
    pp                = (u8 *) &fr.bb2;
    pp[0]             = 0;
    pp[1]             = 0;
    pp[2]             = 0;
    pp[3]             = 0;
    pp                = (u8 *) &fr.hh2;
    *(u16 *) pp       = 0;
    *(u16 *) (pp + 2) = 0;
    Bg_LoadFile(2, 0x1806, 1, 0, 0, 0, fr.hh2, fr.bb2, 0);
    hv       = data_ov005_0214a5e0.v;
    fr.h30.v = hv;
    fr.h32.v = hv;
    Bg_SetControl(0, fr.h32);
    Bg_ClearLayerWithTile(0, 0);
    Text_SetLayer(fr.h32);
    Text_SetFont(3, 0, 0);
    Text_DrawLine(1, 0x30, 0xd, Text_GetString(0x987), 1);

    self->count = 0;
    if (*(s32 *) (gLoadSave + 0xa4) != -1) {
        for (i = 0; i < 3; i++) {
            if (Card_HasPage(gCardPages, 2, *(s32 *) (gLoadSave + 0xa4), i) != 0) {
                self->list[self->count++] = i;
            }
        }
    }
    for (i = 3; gHotelMusics[i].a != 0x2a; i++) {
        if (gHotelMusics[i].b == 0x58 || State_GetFlag(gState, gHotelMusics[i].b) != 0) {
            self->list[self->count++] = i;
        }
    }
    if (self->count >= 5) {
        self->shown = 5;
    } else {
        self->shown = self->count;
    }
    self->objs = Mem_NewArray(0x20, 0, 4);
    def        = data_ov005_0214a604;
    for (i = 0; i < 8; def++, i++) {
        if (i < 5) {
            if (i < self->shown) {
                objA = Mem_New(0x90, 0, 4);
                if (objA != NULL) {
                    IActorStylus_Ctor(objA, 0);
                    *(u8 **) objA = CSongButton_vtable;
                    objA[0x8d]    = 0;
                    objA[0x8e]    = 0;
                }
                self->objs[i] = objA;
            } else {
                self->objs[i] = NULL;
                continue;
            }
        } else {
            objB = Mem_New(0x90, 0, 4);
            if (objB != NULL) {
                IActorStylus_Ctor(objB, 0);
                *(u8 **) objB = CPushButton_vtable;
                objB[0x8d]    = 0;
            }
            self->objs[i] = objB;
        }
        CActorSprite_SetPaletteSlot(self->objs[i], 1);
        CActorSprite_SetResource(self->objs[i], def);
        x                               = data_ov005_0214a5f4[i].a << 12;
        fr.v34[0]                       = x;
        fr.v4c[0]                       = x;
        *(s32 *) (self->objs[i] + 0x50) = x;
        y                               = data_ov005_0214a5f4[i].b << 12;
        fr.v34[1]                       = y;
        fr.v4c[1]                       = y;
        *(s32 *) (self->objs[i] + 0x54) = y;
        rx                              = data_ov005_0214a644[i].x;
        ry                              = data_ov005_0214a644[i].y;
        rw                              = data_ov005_0214a644[i].w;
        rh                              = data_ov005_0214a644[i].h;
        d                               = (ry + rh) << 12;
        fr.d.v                          = d;
        fr.c.v                          = (rx + rw) << 12;
        fr.b.v                          = ry << 12;
        fr.a.v                          = rx << 12;
        IActorStylus_SetRegionBox(self->objs[i], fr.a, fr.b, fr.c, d);
    }

    w = gWorld->roomId;
    b = gState;
    c = b[w + 0x44a4];
    if (c == 0x2a) {
        c = Room_GetMusic(w, Time_GetDayPeriod(b + 0x47f8));
    }
    if (c != 0x2a) {
        n = self->count;
        for (k = 0; k < n; k++) {
            if (c == gHotelMusics[self->list[k]].a) {
                self->sel = k;
                s         = self->sel;
                if (s - self->off < self->shown) {
                    self->objs[s - self->off][0x8e] = 1;
                    self->objs[s - self->off][0x8d] = 1;
                    CActorSprite_SetFrame(self->objs[s - self->off], 4);
                }
                break;
            }
        }
    } else {
        self->sel = 0xff;
    }
    Bg_ClearLayer(0);
    Text_SetLayer(fr.h30);
    Text_SetFont(3, 0, 0);
    for (m = 0; m < self->shown; m++) {
        e = self->list[self->off + m];
        if (gHotelMusics[e].a > 0x2a) {
            p = gState + 0x46b4 + (gHotelMusics[e].a - 0x2b) * 16;
        } else {
            p = Text_GetString(gHotelMusics[e].c);
        }
        Text_DrawLine(0x40 + m * 0x30, data_ov005_0214a5e8[m].a, data_ov005_0214a5e8[m].b, p, 0);
    }
}
