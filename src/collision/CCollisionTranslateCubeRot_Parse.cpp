/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Obj {
    u8 pad0[0x10];
    u8 f10;
    u8 f11;
    u8 f12;
    u8 pad13;
    s32 f14;
    Fx32 f18;
    Fx32 f1c;
    Fx32 f20;
    Fx32 f24;
    Fx32 f28;
    Fx32 f2c;
};

extern "C" {

static inline s32 ReadS32(u8 **p) {
    s32 v = *(s32 *) *p;
    *p += 4;
    return v;
}

static inline u16 ReadU16(u8 **p) {
    u16 v = *(u16 *) *p;
    *p += 2;
    return v;
}

static inline Fx32 DegToRad(Fx32 a) {
    return Fx32((s32) (((s64) a.v * 0x47 + 0x800) >> 12));
}

/* Reads a rotated cube from stream cursor: three angles converted from degrees to radians (+0x24), then the half
 * sizes. */
s32 CCollisionTranslateCubeRot_Parse(Obj *self, u8 **cursor) {
    self->f24 = DegToRad(Fx32(ReadS32(cursor)));
    self->f28 = DegToRad(Fx32(ReadS32(cursor)));
    self->f2c = DegToRad(Fx32(ReadS32(cursor)));
    self->f1c = Fx32(ReadS32(cursor) >> 1);
    self->f20 = Fx32(ReadS32(cursor) >> 1);
    self->f18 = Fx32(ReadS32(cursor) >> 1);
    self->f10 = ReadU16(cursor);
    self->f11 = ReadU16(cursor);
    self->f12 = ReadS32(cursor);
    self->f14 = ReadS32(cursor) >> 12;
    return 1;
}
}
