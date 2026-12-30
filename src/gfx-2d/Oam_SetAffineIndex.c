#include "m2c.h"

typedef struct Func0204946cObj {
    u16 unk_00;
    u16 unk_02;
} Func0204946cObj;

/* Writes the affine matrix index affineIndex (0 to 31) into the attributes of an OAM entry. */
void Oam_SetAffineIndex(void *attributes, s32 affineIndex) {
    Func0204946cObj *obj = (Func0204946cObj *) attributes;

    obj->unk_02 &= ~0x3E00;
    obj->unk_02 |= affineIndex << 9;
}
