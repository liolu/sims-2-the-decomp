/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void MI_Copy64B(u8 *a, u8 *b);
void MTX_Transpose44_(u8 *a, u8 *b);

/* Recomputes the view matrix (+0x70), the inverse of the camera orientation and position, if bit 8 of +0x180 is
 * set. */
void View3D_UpdateViewMtx(u8 *view) {
    s32 negX;
    s32 negY;
    s32 negZ;
    s64 t;

    if (((u32) (((View3D *) view)->dirtyFlags) << 28) >> 31 == 0) {
        return;
    }
    MI_Copy64B(view + 0x30, (u8 *) &((View3D *) view)->viewMtx);
    MTX_Transpose44_((u8 *) &((View3D *) view)->viewMtx, (u8 *) &((View3D *) view)->viewMtx);

    negY = -((View3D *) view)->unk_4;
    negX = -*(s32 *) view;
    negZ = -((View3D *) view)->unk_8;
    ((View3D *) view)->unk_A0 =
        ((View3D *) view)->unk_A0 + (s32) (((s64) negX * ((View3D *) view)->viewMtx + (s64) negY * ((View3D *) view)->unk_80 +
                                            (s64) negZ * ((View3D *) view)->unk_90) >>
                                           12);
    ((View3D *) view)->unk_A4 =
        ((View3D *) view)->unk_A4 + (s32) (((s64) negX * ((View3D *) view)->unk_74 + (s64) negY * ((View3D *) view)->unk_84 +
                                            (s64) negZ * ((View3D *) view)->unk_94) >>
                                           12);
    ((View3D *) view)->unk_A8 =
        ((View3D *) view)->unk_A8 + (s32) (((s64) negX * ((View3D *) view)->unk_78 + (s64) negY * ((View3D *) view)->unk_88 +
                                            (s64) negZ * ((View3D *) view)->unk_98) >>
                                           12);
    ((View3D *) view)->unk_AC =
        ((View3D *) view)->unk_AC + (s32) (((s64) negX * ((View3D *) view)->unk_7C + (s64) negY * ((View3D *) view)->unk_8C +
                                            (s64) negZ * ((View3D *) view)->unk_9C) >>
                                           12);
    ((View3D *) view)->dirtyFlags = ((View3D *) view)->dirtyFlags & ~8;
}
