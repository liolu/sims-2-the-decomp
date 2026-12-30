#include "m2c.h"

typedef struct FuncOv009_0214AD64Obj {
    u8 unk_00[0x18];
    s32 unk_18;
} FuncOv009_0214AD64Obj;

/* Sets at +0x18 the gap between the chosen depth and the object's depth (0 to 0x80); the larger it is, the more
 * the picture is distorted. */
void MetalDetector_SetDepthGap(void *display, s32 gap) {
    FuncOv009_0214AD64Obj *self = (FuncOv009_0214AD64Obj *) display;

    self->unk_18 = gap;
}
