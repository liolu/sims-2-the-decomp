/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 a;
    u16 b;
} U16Pair;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} U8Quad;
typedef struct {
    u16 v;
} U16One;

M2C_UNK Screen_SetVideoModeAndReset(s32);
M2C_UNK Screen_SetDisplayBits(s32);
M2C_UNK Bg_SetControl(s32, U16One);
M2C_UNK Bg_ClearLayerWithTile(s32, s32);
M2C_UNK Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
u32 Text_GetLanguage();
M2C_UNK Oam_LoadPaletteSlot(s32, void *);
M2C_UNK Palette_LoadObjFileAt(s32, s32, s32, s32);
void *Mem_New(s32, s32, s32);
void *SpriteGroup_Ctor(void *, s32);
M2C_UNK SpriteGroup_AddFromTable(void *, void *, s32);
M2C_UNK CActorSprite_SetPriority(void *, s32);

extern u8 data_0212555c;
extern u8 data_02125564;
extern u8 data_02125784;

/* Prepares the mixer screen: background 0x13C8 with words translated to the language, palettes and 42 sprites
 * created from table data_02125784. */
void CMusicGame_LoadGraphics(CMusicGame *self) {
    U16Pair p14;
    U8Quad q18;
    U16Pair p1c;
    U8Quad q20;
    U16Pair p24;
    U8Quad q28;
    U16Pair p2c;
    U8Quad q30;
    u8 *zb;
    u16 *zh;
    s32 wordRow;
    s32 value;
    s32 i;
    u8 *paletteIds;
    void *group;

    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(0, *(U16One *) &data_0212555c);
    Bg_ClearLayerWithTile(0, 0);
    Bg_SetControl(1, *(U16One *) (&data_0212555c + 2));
    zb    = (u8 *) &q28;
    zb[0] = 0;
    zb[1] = 0;
    zb[2] = 0;
    zb[3] = 0;
    zh    = (u16 *) &p24;
    zh[0] = 0;
    zh[1] = 0;
    Bg_LoadFile(1, 0x142A, 1, 0, 0, 0, p24, q28, 3);
    Bg_ClearLayerWithTile(1, 0);
    Bg_SetControl(2, *(U16One *) (&data_0212555c + 4));
    zb    = (u8 *) &q30;
    zb[0] = 0;
    zb[1] = 0;
    zb[2] = 0;
    zb[3] = 0;
    zh    = (u16 *) &p2c;
    zh[0] = 0;
    zh[1] = 0;
    Bg_LoadFile(2, 0x13C8, 0xA, 0, 0, 0, p2c, q30, 0);
    switch (Text_GetLanguage()) {
        case 0:
            break;
        case 1:
            wordRow = 0;
            break;
        case 2:
            wordRow = 1;
            break;
        case 3:
            wordRow = 2;
            break;
        case 4:
            wordRow = 3;
            break;
        case 5:
            wordRow = 5;
            break;
    }
    value = wordRow * 2 + 0x1B;
    q18.a = 0;
    q18.b = value;
    q18.c = 0xE;
    q18.d = 2;
    p14.a = 0x12;
    p14.b = 0;
    Bg_LoadFile(2, 0x13C8, 0xA, 0, 0, 0, p14, q18, 5);
    q20.a = 0xE;
    q20.b = value;
    q20.c = 4;
    q20.d = 2;
    p1c.a = 0;
    p1c.b = 0xF;
    Bg_LoadFile(2, 0x13C8, 0xA, 0, 0, 0, p1c, q20, 5);
    paletteIds = &data_02125564;
    i          = 0;
    do {
        Oam_LoadPaletteSlot(i, paletteIds);
        i++;
        paletteIds += 2;
    } while (i < 8);
    Palette_LoadObjFileAt(0x13CE, 2, 0x61, 2);
    group = Mem_New(8, 3, 4);
    if (group != 0) {
        group = SpriteGroup_Ctor(group, 0x2A);
    }
    self->sprites = group;
    SpriteGroup_AddFromTable(self->sprites, &data_02125784, 0x2A);
    i = 0;
    do {
        switch (i - 0x1B) {
            case 0:
                value = 2;
                break;
            case 2:
                value = 2;
                break;
            case 5:
                value = 2;
                break;
            case 7:
                value = 2;
                break;
            case 9:
                value = 2;
                break;
            default:
                value = 3;
                break;
        }
        CActorSprite_SetPriority((*(void ***) self->sprites)[i], value);
        i++;
    } while (i < 0x2A);
}
