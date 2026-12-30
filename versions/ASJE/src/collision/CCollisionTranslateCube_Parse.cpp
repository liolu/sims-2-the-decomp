/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Reads a cube from stream stream: common fields then three half sizes starting at +0x18. */
extern "C" s32 CCollisionTranslateCube_Parse(CCollisionTranslateCube *self, void *stream) {
    u8 **cursor = (u8 **) stream;
    volatile s32 tmp[6];
    s32 v;
    u16 h;
    v               = *(s32 *) *cursor;
    *cursor         = *cursor + 4;
    v               = v >> 1;
    tmp[0]          = v;
    tmp[3]          = v;
    self->halfSizeY = v;
    v               = *(s32 *) *cursor;
    *cursor         = *cursor + 4;
    v               = v >> 1;
    tmp[1]          = v;
    tmp[4]          = v;
    self->halfSizeZ = v;
    v               = *(s32 *) *cursor;
    *cursor         = *cursor + 4;
    v               = v >> 1;
    tmp[2]          = v;
    tmp[5]          = v;
    self->halfSizeX = v;
    h               = *(u16 *) *cursor;
    *cursor         = *cursor + 2;
    self->unk_10    = (u8) h;
    h               = *(u16 *) *cursor;
    *cursor         = *cursor + 2;
    self->unk_11    = (u8) h;
    v               = *(s32 *) *cursor;
    *cursor         = *cursor + 4;
    self->unk_12    = (u8) v;
    v               = *(s32 *) *cursor;
    *cursor         = *cursor + 4;
    v               = v >> 0xC;
    self->unk_14    = v;
    return 1;
}
