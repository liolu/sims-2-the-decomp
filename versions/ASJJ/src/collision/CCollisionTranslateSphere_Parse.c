/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Reads a sphere from stream stream: common fields then the radius at +0x18. */
s32 CCollisionTranslateSphere_Parse(CCollisionTranslateSphere *self, void **stream) {
    volatile s32 tmp[2];
    s32 v;
    s32 *p;
    u16 *h;
    p            = (s32 *) *stream;
    v            = *p++;
    *stream      = p;
    tmp[0]       = v;
    tmp[1]       = v;
    self->radius = v;
    h            = (u16 *) *stream;
    v            = *h++;
    *stream      = h;
    self->unk_10 = v;
    h            = (u16 *) *stream;
    v            = *h++;
    *stream      = h;
    self->unk_11 = v;
    p            = (s32 *) *stream;
    v            = *p++;
    *stream      = p;
    self->unk_12 = v;
    p            = (s32 *) *stream;
    v            = *p++;
    *stream      = p;
    self->unk_14 = v >> 12;
    return 1;
}
