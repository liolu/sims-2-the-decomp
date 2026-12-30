/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} U16One;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;

extern u16 data_021322ac;
extern u16 data_021322b0;

extern void Bg_ClearLayerWithTile(s32, s32);
extern void Screen_SetDisplayBits(s32);
extern void Screen_SetVideoModeAndReset(s32);
extern void Bg_SetControl(s32, U16One);
extern U16Pair Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
extern void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
extern void Text_SetLayer(U16One);
extern void CInteractObjectMenu_DrawOptions(void *);

/* Opens menu 15: loads background 0x9DC, prepares the text layer and writes the choices. */
void CInteractObjectMenu_Start(void *self) {
    U16Pair controls;
    U16Pair origin;
    U8Quad color;
    u8 *pb;
    u16 *ph;
    controls.a = data_021322ac;
    controls.b = data_021322b0;
    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(2, *(U16One *) &controls.a);
    pb    = (u8 *) &color;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &origin;
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFile(2, 0x9DC, 1, 0, 0, 16, origin, color, 0);
    Bg_SetControl(0, *(U16One *) &controls.b);
    Text_SetLayer(*(U16One *) &controls.b);
    Bg_ClearLayerWithTile(0, 0);
    Text_LoadInkPalettes(1, 4, 6, 46, 0);
    CInteractObjectMenu_DrawOptions(self);
}
