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
typedef struct {
    u16 x, y;
    U16Pair p1;
    U8Quad q1;
    U16Pair p2;
    U8Quad q2;
    u16 arr[6];
} Fr;

extern u16 data_02131c60;
extern u16 data_02131c64;
extern u16 gUnderConstructionImages[6];

extern void Screen_SetVideoModeAndReset(s32);
extern void Bg_SetControl(s32, U16One);
extern s32 Text_GetLanguage(void);
extern void Bg_LoadFile(s32, u16, s32, s32, s32, s32, U16Pair, U8Quad, s32);

/* Shows the "under construction" screen: language-specific picture (gUnderConstructionImages, 6 languages) on
 * layer 0 and background 0x1EC7 on layer 1. */
void CUnderConstructionMenu_Start(void) {
    Fr f;
    U8Quad *q;
    U16Pair *p;

    f.x      = data_02131c60;
    f.y      = data_02131c64;
    f.arr[0] = gUnderConstructionImages[0];
    f.arr[1] = gUnderConstructionImages[1];
    f.arr[2] = gUnderConstructionImages[2];
    f.arr[3] = gUnderConstructionImages[3];
    f.arr[4] = gUnderConstructionImages[4];
    f.arr[5] = gUnderConstructionImages[5];
    Screen_SetVideoModeAndReset(0);
    Bg_SetControl(0, *(U16One *) &f.y);
    q    = &f.q1;
    q->a = 0;
    q->b = 0;
    q->c = 0;
    p    = &f.p1;
    q->d = 0;
    p->a = 0;
    p->b = 0;
    Bg_LoadFile(0, f.arr[Text_GetLanguage()], 1, 0, 0, 0x100, f.p1, f.q1, 1);
    Bg_SetControl(1, *(U16One *) &f.x);
    q    = &f.q2;
    q->a = 0;
    q->b = 0;
    q->c = 0;
    p    = &f.p2;
    q->d = 0;
    p->a = 0;
    p->b = 0;
    Bg_LoadFile(1, 0x1EC7, 0x28, 0, 0, 0x100, f.p2, f.q2, 0);
}
