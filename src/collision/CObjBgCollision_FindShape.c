/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Looks for a shape by kind (+0x14) and id (+0x10), 0x7FFFFFFF being a wildcard; returns the shape or 0. */
s32 CObjBgCollision_FindShape(CObjBgCollision *self, s32 kind, s32 shapeId) {
    s32 buf[1];
    u8 shapeCount;
    s32 i;
    volatile s32 *shapeList;
    s32 wildcard;

    shapeCount = self->shapeCount;
    i          = 0;
    if ((s32) shapeCount > 0) {
        shapeList = *(volatile s32 **) ((u8 *) &self->shapes);
        wildcard  = 0x7FFFFFFF;
        do {
            if (kind == *(u8 *) (shapeList[i] + 0x14)) {
                if (shapeId == wildcard || shapeId == *(s16 *) (shapeList[i] + 0x10)) {
                    return shapeList[i];
                }
            }
            i++;
        } while (i < (s32) shapeCount);
    }
    return 0;
}
