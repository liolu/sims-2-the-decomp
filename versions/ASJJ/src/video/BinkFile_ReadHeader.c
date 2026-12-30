/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

void FS_SeekFile(void *, s32, s32);
s32 FS_ReadFile(void *, s32, s32);

typedef struct T {
    u8 pad[0x40];
    s32 f40;
} T;

/* Reads part of the video header: position = position or -1 to continue, dest = destination, size = size; flags an
 * error if the read is incomplete. */
s32 BinkFile_ReadHeader(u8 *self, s32 position, s32 dest, s32 size) {
    void *volatile sp[2];
    void *p;
    s32 bytesRead;
    u8 *q;
    u32 d;
    T *t;
    s32 nv;

    if (position != -1 && *(s32 *) (self + 0x94) != position) {
        if (*(void *volatile *) (self + 0xb0) != 0) {
            sp[0] = *(void *volatile *) (self + 0xb0);
        } else {
            sp[0] = self + 0x54;
        }
        p = sp[0];
        FS_SeekFile(p, position + *(volatile s32 *) (self + 0xb4), 0);
        *(s32 *) (self + 0x94) = position;
    }
    if (*(void *volatile *) (self + 0xb0) != 0) {
        sp[1] = *(void *volatile *) (self + 0xb0);
    } else {
        sp[1] = self + 0x54;
    }
    bytesRead = FS_ReadFile(sp[1], dest, size);
    if (bytesRead != size) {
        *(s32 *) (self + 0x20) = 1;
    }
    t  = (T *) (self + 0x54);
    nv = t->f40;
    nv += bytesRead;
    t->f40                 = nv;
    *(s32 *) (self + 0x98) = *(s32 *) (self + 0x94);
    d                      = *(s32 *) (self + 0xb8) - *(s32 *) (self + 0x98);
    if (d >= *(u32 *) (self + 0x40)) {
        d = *(u32 volatile *) (self + 0x40);
    }
    *(u32 *) (self + 0x48) = d;
    return bytesRead;
}
