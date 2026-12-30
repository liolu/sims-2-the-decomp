/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 v;
} S16;
typedef struct {
    u16 a;
    u16 b;
} A16;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} B8;

M2C_UNK Screen_SetVideoModeAndReset(s32);
M2C_UNK Screen_SetDisplayBits(u32);
M2C_UNK Bg_SetControl(s32, S16);
M2C_UNK Bg_LoadFile(s32, s32, s32, s32, s32, s32, A16, B8, s32);
extern S16 data_ov007_02149e3c;
extern s32 gScreen;

/* Shows the legal image 0x1390 on both screens and sets the delay +0x18 to 100 frames. */
void CLegalMenu_Start(CLegalMenu *self) {
    S16 control;
    A16 origin;
    B8 color;
    A16 origin2;
    B8 color2;
    u8 *pb;
    u16 *pa;

    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    control.v = data_ov007_02149e3c.v;
    Bg_SetControl(0, *(S16 *) &data_ov007_02149e3c);
    pb    = (u8 *) &color;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    pa    = (u16 *) &origin;
    pa[0] = 0;
    pa[1] = 0;
    Bg_LoadFile(0, 0x1390, 0, 0, 0, 0x100, origin, color, 0);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(0, control);
    pb    = (u8 *) &color2;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    pa    = (u16 *) &origin2;
    pa[0] = 0;
    pa[1] = 0;
    Bg_LoadFile(0, 0x1390, 0, 0, 0, 0x100, origin2, color2, 0);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    self->delayFrames = 0x64;
    self->unk_1C      = 0;
}
