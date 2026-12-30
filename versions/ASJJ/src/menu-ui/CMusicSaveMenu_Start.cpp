/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 v;
} C16;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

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

struct Spr {
    u8 pad[0x50];
    Fx32 x;
    Fx32 y;
};

struct Ent16 {
    char name[15];
    u8 flag;
};
struct Ent64 {
    char name[15];
    u8 flag;
    u8 rest[0x30];
};
struct Big {
    u8 pad[0x46b4];
    Ent16 a[3];
    Ent64 b[3];
};

struct Sub104 {
    u8 pad[0x88];
    s32 f88;
};

struct Obj {
    u8 pad0[8];
    s32 f8;
    u8 pad0c[0x2c - 0xc];
    u8 f2c[0x10c - 0x2c];
    Spr **f10c;
    Spr **f110;
    Sub104 *f114;
    char names[3][16];
    void *f148;
};

struct PalTab {
    U16Pair p;
    u16 pal[3];
};

extern "C" {
extern Big *gState;
extern C16 data_02125554;
extern C16 data_02125558;
extern u8 *gGame;
extern U16Pair data_0212555c;
extern PalTab data_02125560;
extern u8 data_0212556c[][2];
extern u8 data_02125574[][2];
extern u8 data_0212558c[];
extern u8 data_021255a4[][2][8];
extern u8 data_021255d4[][16];
extern u8 CActorStylusPushbutton_vtable[];

u8 *Mem_Copy(void *, void *, u32);
void *Mem_NewArray(s32, s32, s32);
void CMusicSaveMenu_EncodeImaAdpcm(Obj *, void *, s32, s32);
void Screen_SetVideoModeAndReset(s32);
void Screen_SetDisplayBits(s32);
void Bg_SetControl(s32, C16);
void Bg_ClearLayerWithTile(s32, s32);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void Text_SetLayer(C16);
void Text_SetFont(s32, s32, s32);
u8 *Text_GetString(s32);
s32 Text_DrawLine(s32, s32, s32, void *, s32);
void CPopupManager_LoadGraphics(u8 *);
void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
void Oam_LoadPaletteSlot(s32, u16 *);
u8 *Mem_New(s32, s32, s32);
void IActorStylus_Ctor(u8 *, u16);
void CActorSprite_SetPriority(Spr *, s32);
void IActorStylus_SetRegionBox(Spr *, Fx32, Fx32, Fx32, Fx32);
u8 *CActorSprite_CtorAlloc(u8 *, s32);
void CActorSprite_SetResource(Spr *, void *);
void CActorSprite_SetPaletteSlot(Spr *, s32);
void Keyboard_Open(void *, void *, s32, U16Pair, U16Pair, C16, s32, s32, s32);

static inline void Show(s32 bg, s32 id, s32 fl) {
    U16Pair p;
    U8Quad q;
    u8 *pb;
    u16 *ph;
    pb    = (u8 *) &q;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &p;
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFile(bg, id, 1, 0, 0, 0x100, p, q, fl);
}

static inline void ShowZ(s32 bg, s32 id, s32 fl) {
    Show(bg, id, fl);
}

/* Opens the saving screen: reads the three existing names, compresses the player's sound for a song, draws titles
 * 0x70C and 0x70D, buttons and keyboard. */
void CMusicSaveMenu_Start(Obj *self) {
    s32 i;
    u8 *button;
    u8 *popup;
    C16 textLayer;
    C16 layerCopy;
    u16 *palette;
    u8 *buttonData;

    switch (self->f8) {
        case 0: {
            s32 songOffset;
            char *songName;
            songName   = self->names[0];
            i          = 0;
            songOffset = 0;
            for (; i < 3; i++) {
                if (gState->a[i].flag != 0) {
                    Mem_Copy(songName, (u8 *) gState->a + songOffset, 16);
                } else {
                    self->names[i][0] = 0;
                }
                songOffset += 16;
                songName += 16;
            }
        }
            self->f148 = Mem_NewArray(0x3fe4, 3, 4);
            CMusicSaveMenu_EncodeImaAdpcm(self, self->f148, self->f114->f88, 0x7fc0);
            break;
        case 1: {
            s32 toneOffset;
            char *toneName;
            toneName   = self->names[0];
            i          = 0;
            toneOffset = 0;
            for (; i < 3; i++) {
                if (gState->b[i].flag != 0) {
                    Mem_Copy(toneName, (u8 *) gState->b + toneOffset, 16);
                } else {
                    self->names[i][0] = 0;
                }
                toneOffset += 0x40;
                toneName += 16;
            }
        }
            self->f148 = 0;
            break;
    }
    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(3, data_02125554);
    ShowZ(3, 0x13ed, 0);
    textLayer = data_02125558;
    layerCopy = textLayer;
    Bg_SetControl(0, layerCopy);
    Bg_ClearLayerWithTile(0, 0);
    Text_SetLayer(layerCopy);
    Text_SetFont(0, 3, 0);
    Text_DrawLine(0x61, 0x2d, 0x1c, Text_GetString(0x70c), 1);
    Text_SetFont(3, 0, 0);
    Text_DrawLine(0x81, 0x6d, 7, Text_GetString(0x70d), 1);
    popup                                 = gGame;
    ((CPopupManager *) popup)->unk_D90    = 1;
    ((CPopupManager *) popup)->unk_D94    = 4;
    ((CPopupManager *) popup)->unk_D98    = 0x1d;
    ((CPopupManager *) popup)->unk_DA0    = 0xf;
    ((CPopupManager *) popup)->unk_D9C    = 0;
    ((CPopupManager *) popup)->unk_DA4    = 1;
    ((CPopupManager *) popup)->unk_DA5    = 0;
    ((CPopupManager *) popup)->popupState = 0;
    CPopupManager_LoadGraphics(popup);
    for (i = 0; i < 3; i++) {
        Text_SetLayer(textLayer);
        Text_SetFont(3, 0, 0);
        Text_DrawLine(i * 32 + 1, 0xbd, i * 0x33 + 0x4b, self->names[i], 0);
    }
    Text_LoadInkPalettes(0x20, 1, 0x2e, 0x2e, 0);
    Text_LoadInkPalettes(0x20, 0x2e, 0x2e, 0x2e, 1);
    palette = &data_02125560.pal[1];
    for (i = 1; i < 3; i++) {
        Oam_LoadPaletteSlot(i, palette);
        palette++;
    }
    self->f10c = (Spr **) Mem_NewArray(0x10, 3, 4);
    buttonData = data_021255d4[0];
    for (i = 0; i < 4; i++) {
        button = Mem_New(0xa0, 3, 4);
        if (button != NULL) {
            IActorStylus_Ctor(button, 0);
            *(u8 **) button          = CActorStylusPushbutton_vtable;
            *(u8 **) (button + 0x90) = buttonData;
            *(s32 *) (button + 0x94) = 1;
            *(s32 *) (button + 0x98) = 0;
            button[0x9c]             = 1;
            button[0x9d]             = 0;
            ((VA *) button)->f9(button[0x9d]);
        }
        self->f10c[i]    = (Spr *) button;
        self->f10c[i]->x = Fx32(data_02125574[i][0] << 12);
        self->f10c[i]->y = Fx32(data_02125574[i][1] << 12);
        CActorSprite_SetPriority(self->f10c[i], 1);
        IActorStylus_SetRegionBox(self->f10c[i], Fx32(-0x4000), Fx32(-0x4000), Fx32(0x20000), Fx32(0x20000));
        buttonData += 16;
    }
    {
        u8 *iconData;
        self->f110 = (Spr **) Mem_NewArray(0xc, 3, 4);
        iconData   = data_021255a4[0][0];
        for (i = 0; i < 3; i++) {
            button = Mem_New(0x74, 3, 4);
            if (button != NULL) {
                button = CActorSprite_CtorAlloc(button, 0);
            }
            self->f110[i]    = (Spr *) button;
            self->f110[i]->x = Fx32(data_0212556c[i][0] << 12);
            self->f110[i]->y = Fx32(data_0212556c[i][1] << 12);
            CActorSprite_SetPriority(self->f110[i], 1);
            CActorSprite_SetResource(self->f110[i], iconData + (i == 0 ? 1 : 0) * 8);
            CActorSprite_SetPaletteSlot(self->f110[i], i == 0 ? 2 : 1);
            iconData += 16;
        }
    }
    Keyboard_Open(self->f2c, data_0212558c, 5, data_02125560.p, data_0212555c, textLayer, 0xd1, 3, 1);
}
}
