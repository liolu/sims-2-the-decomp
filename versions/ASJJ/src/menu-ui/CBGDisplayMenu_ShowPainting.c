/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 pri : 2;
    u16 chr : 4;
    u16 mos : 1;
    u16 col : 1;
    u16 scr : 5;
    u16 ext : 1;
    u16 size : 2;
} BgCnt;

typedef struct {
    u8 buf[32][48];
    s32 n;
    u8 a;
    u8 b;
} Grid;

typedef struct {
    u8 pad[0x301];
    u8 pal;
} Src;

typedef struct {
    u8 pad[0xc];
    Src *src;
    u8 pad2[0x2c - 0x10];
    s32 f2c;
} Obj;

extern BgCnt data_02131538;
extern void Painting_Unpack(Grid *g, Src *s);
extern void Screen_SetVideoModeAndReset(s32);
extern void Bg_SetControl(s32, BgCnt);
extern void Bg_ClearLayerWithTile(s32, s32);
extern void Palette_LoadBgFileAt(s32, s32, s32, s32);
extern void Bg_FillTile(s32, u16, u16);
extern s32 Bg_GetMapBlockAddress(s32);

/* Mode 5: shows a player painting full size (pointer at +0xC): 48x32 pixel 4-bit image, palette number at byte
 * 0x301, palette read from file 0x178C. */
void CBGDisplayMenu_ShowPainting(Obj *self) {
    BgCnt bgControl;
    Src *painting;
    Grid grid;
    u32 i, j;
    s32 k, y, x;
    u16 *mapRow;

    bgControl = data_02131538;
    painting  = self->src;
    grid.b    = 0;
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 48; j++) {
            grid.buf[i][j] = 1;
        }
    }
    grid.n = 4;
    Painting_Unpack(&grid, painting);
    Screen_SetVideoModeAndReset(1);
    Bg_SetControl(3, bgControl);
    Bg_ClearLayerWithTile(3, 0);
    Palette_LoadBgFileAt(0x178c, painting->pal << 5, 0, 0x10);
    for (k = 0; k < 16; k++) {
        Bg_FillTile(3, k, k);
    }
    for (y = 0; y < 32; y++) {
        mapRow = (u16 *) Bg_GetMapBlockAddress(bgControl.scr) + y * 64 / 2;
        for (x = 0; x < 48; x += 2) {
            *mapRow++ = grid.buf[y][x] | (grid.buf[y][(u32) (x + 1)] << 8);
        }
    }
    self->f2c = 0;
}
