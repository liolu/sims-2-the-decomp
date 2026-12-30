/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Reads a cylinder from stream stream: common fields, radius (+0x18) and half height (+0x1C). */
s32 CCollisionTranslateCylinder_Parse(CCollisionTranslateCylinder *self, s32 **stream) {
    volatile s32 fr[4];
    s32 *p;
    u16 *h;
    s32 v;
    u32 u;

    p                = *stream;
    v                = *p++;
    *stream          = p;
    v                = v >> 1;
    fr[0]            = v;
    fr[2]            = v;
    self->halfHeight = v;

    p            = *stream;
    v            = *p++;
    *stream      = p;
    fr[1]        = v;
    fr[3]        = v;
    self->radius = v;

    h            = (u16 *) *stream;
    u            = *h++;
    *stream      = (s32 *) h;
    self->unk_10 = u;

    h            = (u16 *) *stream;
    u            = *h++;
    *stream      = (s32 *) h;
    self->unk_11 = u;

    p            = *stream;
    v            = *p++;
    *stream      = p;
    self->unk_12 = v;

    p            = *stream;
    v            = *p++;
    *stream      = p;
    self->unk_14 = v >> 12;
    return 1;
}
