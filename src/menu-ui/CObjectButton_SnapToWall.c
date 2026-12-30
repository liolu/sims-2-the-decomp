/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Aligns the cell of a wall object (+0x14C or +0x150) on the position of wall +0x15C, according to direction
 * +0x168. */
void CObjectButton_SnapToWall(CObjectButton *self) {
    volatile s32 tmp[4];
    u8 sel;
    u8 *roomMap;
    s32 *wallPos;
    s32 origin;
    sel     = self->direction;
    roomMap = *(u8 **) (self->menu + 0x140);
    {
        u8 *t3  = roomMap + 0x1C;
        s32 lr  = *(s32 *) roomMap;
        u8 *t4  = (u8 *) (*(u8 *) (roomMap + 0x14) * 4) + (u32) t3;
        wallPos = (s32 *) ((u8 *) lr + (u32) t4 + ((self->wallIndex) * 8));
    }
    switch (sel) {
        case 0:
            origin      = *(s32 *) (roomMap + 8);
            tmp[0]      = origin;
            self->cellY = ((*wallPos - origin) >> 13) - (self->halfHeight * 2);
            return;
        case 1:
            origin = *(s32 *) (roomMap + 4);
            tmp[1] = origin;
            *(s32 *) ((u8 *) ((void *) self) + 0x14C) =
                ((*wallPos - origin) >> 13) - (*(s32 *) ((u8 *) ((void *) self) + 0x108) * 2);
            return;
        case 2:
            origin      = *(s32 *) (roomMap + 8);
            tmp[2]      = origin;
            self->cellY = (*wallPos - origin) >> 13;
            return;
        case 3:
            origin                                    = *(s32 *) (roomMap + 4);
            tmp[3]                                    = origin;
            *(s32 *) ((u8 *) ((void *) self) + 0x14C) = (*wallPos - origin) >> 13;
            return;
        default:
            return;
    }
}
