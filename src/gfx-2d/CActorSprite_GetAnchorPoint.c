/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
void *RomBin_Get(u16);

/* Reads anchor point pointIndex of the current frame of the sprite and stores its two signed coordinates in
 * outPoint; returns 0 if the index is out of bounds. */
s32 CActorSprite_GetAnchorPoint(CActorSprite *self, u32 pointIndex, void *outPoint) {
    u8 *cellBank;
    u8 *points;
    u8 *temp_r3;

    cellBank = (u8 *) RomBin_Get(*(u16 *) (self->resource + 2));
    if (pointIndex >= (u32) * (u8 *) (cellBank + 0xA)) {
        return 0;
    }
    temp_r3                = cellBank + 0xC;
    points                 = temp_r3 + *(u16 *) (cellBank + (*(u8 *) ((u8 *) self + 0x1B) * 2) + 0xC);
    points                 = points + 0xA;
    *(s8 *) outPoint       = *(s8 *) (points + (pointIndex * 2));
    *((s8 *) outPoint + 1) = *(s8 *) (points + (pointIndex * 2) + 1);
    return 1;
}
