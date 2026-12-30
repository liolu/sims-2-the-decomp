/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
#include "nds_regs.h"

typedef struct {
    u16 v;
} U16One;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;
typedef struct {
    u16 x, y;
    U16Pair p;
    U8Quad q;
} Fr;

extern u16 data_02131984;
extern u16 data_02131988;
extern s32 gScreen;

extern void Bg_ClearLayerWithTile(s32, s32);
extern void Bg_ClearLayer(s32);
extern void Screen_SetDisplayBits(s32);
extern void Screen_SetVideoModeAndReset(s32);
extern void Bg_SetControl(s32, U16One);
extern void Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
extern void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
extern s32 Text_DrawWrapped(s32, s32, s32, s32, s32, s32);
extern void Text_SetFont(s32, s32, s32);
extern void Text_SetLayer(U16One);
extern s32 Text_GetString(s32);

/* Shows the communication error: the text whose id is at +0x24, then "Touch the Touch Screen to continue" (0xA1C),
 * over image 0x21FA. */
void CCommunicationErrorMenu_Start(CCommunicationErrorMenu *self) {
    Fr frame;
    u8 *quadBytes;
    u16 *pairWords;
    s32 textTile;
    frame.x = data_02131988;
    frame.y = data_02131984;
    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(0, *(U16One *) &frame.y);
    Text_SetLayer(*(U16One *) &frame.y);
    Bg_ClearLayerWithTile(0, 0);
    Text_LoadInkPalettes(0x20, 0x2e, 0x2e, 0x2e, 0);
    Text_SetFont(3, 0, 0);
    *(u16 *) (HW_BG_PLTT + (gScreen << 10)) = 0;
    Bg_ClearLayer(2);
    textTile = Text_DrawWrapped(1, 0x80, 0x17, 0xe0, Text_GetString(self->errorTextId), 1);
    Text_DrawWrapped(textTile, 0x80, 0x2f, 0xe0, Text_GetString(0xa1c), 1);
    Bg_SetControl(1, *(U16One *) &frame.x);
    quadBytes    = (u8 *) &frame.q;
    quadBytes[0] = 0;
    quadBytes[1] = 0;
    quadBytes[2] = 0;
    quadBytes[3] = 0;
    pairWords    = (u16 *) &frame.p;
    pairWords[0] = 0;
    pairWords[1] = 0;
    Bg_LoadFile(1, 0x21fa, 0, 0, 0, 0x100, frame.p, frame.q, 0);
}
