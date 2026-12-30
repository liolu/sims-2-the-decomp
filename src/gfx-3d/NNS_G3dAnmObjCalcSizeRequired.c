#include "m2c.h"

typedef struct Func020ee924Obj {
    /* 0x00 */ u8 unk_00[0x17];
    /* 0x17 */ u8 unk_17;
    /* 0x18 */ u8 unk_18;
} Func020ee924Obj;

/* Returns the size in bytes of the animation object needed for animation anim and model model. */
s32 NNS_G3dAnmObjCalcSizeRequired(u8 *anim, Func020ee924Obj *model) {
    u8 category;

    category = *anim;
    switch (category) {
        case 0x4D:
            return ((model->unk_18 * 2) + 0x1C) & ~3;
        case 0x4A:
        case 0x56:
            return ((model->unk_17 * 2) + 0x1C) & ~3;
        default:
            return 0;
    }
}
