/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020F7C48Obj {
    s16 unk_00;
    u8 unk_02[2];
    s16 unk_04;
} Func020F7C48Obj;

/* Library function (2D planes): writes the blend control and brightness registers; a negative brightness darkens,
 * otherwise it brightens. */
void G2x_SetBlendBrightness_(void *registers, s32 planes, s32 brightness) {
    Func020F7C48Obj *obj = registers;

    if (brightness < 0) {
        obj->unk_00 = (s16) (planes | 0xC0);
        obj->unk_04 = (s16) (0 - brightness);
        return;
    }
    obj->unk_00 = (s16) (planes | 0x80);
    obj->unk_04 = (s16) brightness;
}
