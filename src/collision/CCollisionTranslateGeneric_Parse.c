#include "m2c.h"

typedef struct Unk02045010 {
    u8 unk0[0x10];
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    s32 unk14;
} Unk02045010;

static inline u16 ReadU16(u8 **cursor) {
    u16 *p    = (u16 *) *cursor;
    u16 value = *p++;
    *cursor   = (u8 *) p;
    return value;
}

static inline s32 ReadS32(u8 **cursor) {
    s32 *p    = (s32 *) *cursor;
    s32 value = *p++;
    *cursor   = (u8 *) p;
    return value;
}

/* Reads from stream cursor the common fields of a collision shape, from +0x10 to +0x14. */
s32 CCollisionTranslateGeneric_Parse(Unk02045010 *self, u8 **cursor) {
    self->unk10 = ReadU16(cursor);
    self->unk11 = ReadU16(cursor);
    self->unk12 = ReadS32(cursor);
    self->unk14 = ReadS32(cursor) >> 12;
    return 1;
}
