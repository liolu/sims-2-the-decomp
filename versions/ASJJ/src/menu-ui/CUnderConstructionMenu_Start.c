/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u16 data_021318a0;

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
    U16One y;
    U16Pair p1;
    U8Quad q1;
} Fr;

extern void Screen_SetVideoModeAndReset(s32);
extern void Bg_SetControl(s32, U16One);
extern void Bg_LoadFile(s32, u16, s32, s32, s32, s32, U16Pair, U8Quad, s32);

/* Shows the "under construction" screen: language-specific picture (gUnderConstructionImages, 6 languages) on
 * layer 0 and background 0x1EC7 on layer 1. */
void CUnderConstructionMenu_Start(void) {
    Fr f;
    U8Quad *q;
    U16Pair *p;

    f.y.v = data_021318a0;
    Screen_SetVideoModeAndReset(0);
    Bg_SetControl(1, f.y);
    q    = &f.q1;
    q->a = 0;
    q->b = 0;
    q->c = 0;
    p    = &f.p1;
    q->d = 0;
    p->a = 0;
    p->b = 0;
    Bg_LoadFile(1, 0x1EC8, 0, 0, 0, 0x100, f.p1, f.q1, 0);
}
