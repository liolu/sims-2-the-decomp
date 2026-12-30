/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct Cam {
    s32 pos[3];
    s32 tgt[3];
    u8 pad[0x64 - 0x18];
    u8 dirty;
} Cam;
extern Cam gCamera;

static inline s32 Mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

/* Places the camera between the start and end of the current move, according to progress +0x68 (0 to 1). */
void CPlacementMenu_ApplyCamera(CPlacementMenu *self) {
    u8 frameBuf[0xb0];
    s32 progress, bx, by, bz, x, y, z, px, py, pz, cx, cy, cz, x2, y2, z2;
    s32 changed, a, b, c;
    s32 r4, r3;

    progress                   = self->moveProgress;
    *(s32 *) (frameBuf + 0x90) = progress;
    *(s32 *) (frameBuf + 0x20) = progress;
    z                          = Mul(self->posDeltaZ, progress);
    *(s32 *) (frameBuf + 0x1c) = progress;
    y                          = Mul(self->posDeltaY, progress);
    *(s32 *) (frameBuf + 0x18) = progress;
    x                          = Mul(self->posDeltaX, progress);
    bz                         = self->startPosZ;
    *(s32 *) (frameBuf + 0x24) = bz;
    by                         = self->startPosY;
    *(s32 *) (frameBuf + 0x28) = by;
    bx                         = self->startPosX;
    *(s32 *) (frameBuf + 0x2c) = bx;
    *(s32 *) (frameBuf + 0x94) = x + bx;
    *(s32 *) (frameBuf + 0x98) = y + by;
    *(s32 *) (frameBuf + 0x9c) = z + bz;

    *(s32 *) (frameBuf + 0x38) = progress;
    pz                         = Mul(self->rotDeltaZ, progress);
    *(s32 *) (frameBuf + 0x14) = pz;
    *(s32 *) (frameBuf + 0x34) = progress;
    py                         = Mul(self->rotDeltaY, progress);
    *(s32 *) (frameBuf + 0x10) = py;
    *(s32 *) (frameBuf + 0x30) = progress;
    px                         = Mul(self->rotDeltaX, progress);
    *(s32 *) (frameBuf + 0x0c) = px;
    *(s32 *) (frameBuf + 0x6c) = px;
    *(s32 *) (frameBuf + 0x70) = py;
    *(s32 *) (frameBuf + 0x74) = pz;
    cz                         = self->startRotZ;
    z2                         = pz + cz;
    *(s32 *) (frameBuf + 0x3c) = cz;
    *(s32 *) (frameBuf + 0x08) = z2;
    cy                         = self->startRotY;
    y2                         = py + cy;
    *(s32 *) (frameBuf + 0x40) = cy;
    *(s32 *) (frameBuf + 0x04) = y2;
    cx                         = self->startRotX;
    x2                         = px + cx;
    *(s32 *) (frameBuf + 0x44) = cx;
    *(s32 *) (frameBuf + 0x00) = x2;
    *(s32 *) (frameBuf + 0x48) = x2;
    *(s32 *) (frameBuf + 0xa0) = x2;
    *(s32 *) (frameBuf + 0x4c) = y2;
    *(s32 *) (frameBuf + 0xa4) = y2;
    *(s32 *) (frameBuf + 0x50) = z2;
    *(s32 *) (frameBuf + 0xa8) = z2;

    changed = 0;
    if (*(s32 *) (frameBuf + 0x94) != (*(s32 *) (frameBuf + 0x54) = gCamera.pos[0]) ||
        *(s32 *) (frameBuf + 0x98) != (*(s32 *) (frameBuf + 0x58) = gCamera.pos[1]) ||
        *(s32 *) (frameBuf + 0x9c) != (*(s32 *) (frameBuf + 0x5c) = gCamera.pos[2])) {
        changed = 1;
    }
    if (changed) {
        a                          = *(s32 *) (frameBuf + 0x94);
        b                          = *(s32 *) (frameBuf + 0x98);
        c                          = *(s32 *) (frameBuf + 0x9c);
        *(s32 *) (frameBuf + 0x60) = a;
        gCamera.pos[0]             = a;
        *(s32 *) (frameBuf + 0x64) = b;
        gCamera.pos[1]             = b;
        *(s32 *) (frameBuf + 0x68) = c;
        gCamera.pos[2]             = c;
        gCamera.dirty              = 1;
    }

    r4 = 0;
    r3 = r4;
    if (*(s32 *) (frameBuf + 0xa0) == (*(s32 *) (frameBuf + 0x78) = gCamera.tgt[0])) {
        if (*(s32 *) (frameBuf + 0xa4) == (*(s32 *) (frameBuf + 0x7c) = gCamera.tgt[1])) {
            r3 = 1;
        }
    }
    if (r3) {
        if (*(s32 *) (frameBuf + 0xa8) == (*(s32 *) (frameBuf + 0x80) = gCamera.tgt[2])) {
            r4 = 1;
        }
    }
    if (r4) {
        return;
    }
    a                          = *(s32 *) (frameBuf + 0xa0);
    b                          = *(s32 *) (frameBuf + 0xa4);
    c                          = *(s32 *) (frameBuf + 0xa8);
    *(s32 *) (frameBuf + 0x84) = a;
    gCamera.tgt[0]             = a;
    *(s32 *) (frameBuf + 0x88) = b;
    gCamera.tgt[1]             = b;
    *(s32 *) (frameBuf + 0x8c) = c;
    gCamera.tgt[2]             = c;
    gCamera.dirty              = 1;
}
