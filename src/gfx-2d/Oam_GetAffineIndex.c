/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02049488Obj {
    u16 unk_00;
    u16 unk_02; /* bits 9-13 hold the value returned here */
} Func02049488Obj;

/* Reads the affine matrix index (0 to 31) from the attributes of an OAM entry. */
u16 Oam_GetAffineIndex(void *attributes) {
    Func02049488Obj *obj = attributes;

    return (u16) (((s32) obj->unk_02 >> 9) & 0x1F);
}
