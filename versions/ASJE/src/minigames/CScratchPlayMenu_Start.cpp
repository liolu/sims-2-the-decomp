/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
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
    s32 v;
} W32;
typedef struct {
    u16 a, b;
} S16;
typedef struct {
    u8 a, b, c, d;
} S8;
typedef struct {
    s32 w[4];
} Row;

extern GameWorld *gWorld;
extern u8 data_ov013_0214ac70;
extern u8 data_ov013_0214ac74;
extern u16 data_ov013_0214ac7c[];
extern Row data_ov013_0214aec4[];
extern u8 CActorStylusPushbutton_vtable;
extern u8 data_ov013_0214accc;
extern u8 *gGame;

s32 State_SetInputLock(u8 *, s32, s32);
void Actor_PlayAnim(u8 *, s32, s32, s32, s32);
void Mem_Set(u8 *, s32, s32);
u8 *Mem_AllocRaw(s32, s32, s32);
void Screen_SetVideoModeAndReset(s32);
void Screen_SetDisplayBits(s32);
void Bg_SetControl(s32, W16);
void Bg_ClearLayerWithTile(s32, s32);
void Text_SetLayer(W16);
void Text_SetFont(s32, s32, s32);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, S16, S8, s32);
void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
u8 *Text_GetString(s32);
void Text_DrawLine(s32, s32, s32, u8 *, s32);
void CScratchPlayMenu_ShuffleSymbols(u8 *);
void CScratchPlayMenu_CreateBoxes(u8 *);
u8 *Mem_New(s32, s32, s32);
void IActorStylus_Ctor(u8 *, s32);
void IActorStylus_SetRegionBox(u8 *, W32, W32, W32, s32);
void CPopupManager_LoadGraphics(u8 *);

/* Opens a scratch ticket of type +8 (names at texts 0x13A to 0x13C): loads its background, shuffles the symbols,
 * creates the boxes and the exit button. */
void CScratchPlayMenu_Start(u8 *self) {
    u8 fr[0x24];
    u8 *pb;
    u16 *ph;
    u8 *o;
    u8 *g;
    u16 i;
    Row *row;
    s32 tx;
    s32 ty;
    u8 *o2;
    s32 *sp4;
    s32 *dp;

    State_SetInputLock((u8 *) gWorld->player, 1, 0);
    Actor_PlayAnim((u8 *) gWorld->player, 0, 1, 1, 0);
    ((CScratchPlayMenu *) self)->ticketType = ((CScratchPlayMenu *) self)->unk_8;
    Mem_Set(self + 0x24, 0, 0x60);
    Mem_Set(self + 0x84, 0, 0x20);
    ((CScratchPlayMenu *) self)->symbolA       = -1;
    ((CScratchPlayMenu *) self)->symbolB       = -1;
    ((CScratchPlayMenu *) self)->ticketState   = 0;
    ((CScratchPlayMenu *) self)->revealedCount = 0;
    ((CScratchPlayMenu *) self)->scratchBuffer = Mem_AllocRaw(0x20, 3, 4);
    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    *(u16 *) fr = *(u16 *) &data_ov013_0214ac70;
    Bg_SetControl(1, *(W16 *) fr);
    Bg_ClearLayerWithTile(1, 0);
    Text_SetLayer(*(W16 *) fr);
    Text_SetFont(3, 0, -1);
    Bg_SetControl(2, *(W16 *) &data_ov013_0214ac74);
    pb    = fr + 0x20;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) (fr + 0x1C);
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFile(2, data_ov013_0214ac7c[((CScratchPlayMenu *) self)->ticketType], 2, 0, 0, 0x100, *(S16 *) (fr + 0x1C),
                *(S8 *) (fr + 0x20), 0);
    Text_LoadInkPalettes(0x20, 0x2E, 0x2E, 0x2E, 0);
    Text_DrawLine(1, data_ov013_0214aec4[((CScratchPlayMenu *) self)->ticketType].w[0], 0xE,
                  Text_GetString(((CScratchPlayMenu *) self)->ticketType + 0x13A), 1);
    ((CScratchPlayMenu *) self)->revealedCount = 0;
    CScratchPlayMenu_ShuffleSymbols(self);
    i = 0;
    do {
        if (*(s32 *) (self + i * 4 + 0x84) != 0) {
            *(s32 *) (self + i * 4 + 0x84) = 0;
        }
        i = i + 1;
    } while (i < 8);
    CScratchPlayMenu_CreateBoxes(self);
    ((CScratchPlayMenu *) self)->unk_DA      = 0;
    ((CScratchPlayMenu *) self)->unk_DB      = 1;
    ((CScratchPlayMenu *) self)->ticketState = 1;
    ((CScratchPlayMenu *) self)->unk_DC      = 0;
    ((CScratchPlayMenu *) self)->unk_DD      = 1;
    ((CScratchPlayMenu *) self)->unk_DE      = 0xFFFF;
    o                                        = Mem_New(0xA0, 0, 4);
    if (o != 0) {
        IActorStylus_Ctor(o, 0);
        *(u8 **) o          = &CActorStylusPushbutton_vtable;
        *(u8 **) (o + 0x90) = &data_ov013_0214accc;
        *(s32 *) (o + 0x94) = 9;
        *(s32 *) (o + 0x98) = 0;
        o[0x9C]             = 1;
        o[0x9D]             = 0;
        ((VA *) o)->f9(o[0x9D]);
    }
    ((CScratchPlayMenu *) self)->exitButton = o;
    o2                                      = ((CScratchPlayMenu *) self)->exitButton;
    row                                     = &data_ov013_0214aec4[((CScratchPlayMenu *) self)->ticketType];
    sp4                                     = row->w + 1;
    dp                                      = (s32 *) (o2 + 0x50);
    tx                                      = sp4[0];
    *(s32 *) (fr + 0x14)                    = tx;
    dp[0]                                   = tx;
    ty                                      = sp4[1];
    *(s32 *) (fr + 0x18)                    = ty;
    dp[1]                                   = ty;
    *(s32 *) (fr + 0x10)                    = 0x10000;
    *(s32 *) (fr + 0xC)                     = 0x10000;
    *(s32 *) (fr + 8)                       = -0x10000;
    *(s32 *) (fr + 4)                       = -0x10000;
    IActorStylus_SetRegionBox(((CScratchPlayMenu *) self)->exitButton, *(W32 *) (fr + 4), *(W32 *) (fr + 8),
                              *(W32 *) (fr + 0xC), 0x10000);
    o                                 = ((CScratchPlayMenu *) self)->exitButton;
    *(s32 *) (o + 0x14)               = (*(s32 *) (o + 0x14) & ~0xC00) | 0x400;
    g                                 = gGame;
    ((CPopupManager *) g)->unk_D90    = 0;
    ((CPopupManager *) g)->unk_D94    = 2;
    ((CPopupManager *) g)->unk_D98    = 0x1D;
    ((CPopupManager *) g)->unk_DA0    = 0;
    ((CPopupManager *) g)->unk_D9C    = 0;
    ((CPopupManager *) g)->unk_DA4    = 1;
    ((CPopupManager *) g)->unk_DA5    = 0;
    ((CPopupManager *) g)->popupState = 0;
    CPopupManager_LoadGraphics(g);
    ((CScratchPlayMenu *) self)->rulesShown = 0;
}
}
