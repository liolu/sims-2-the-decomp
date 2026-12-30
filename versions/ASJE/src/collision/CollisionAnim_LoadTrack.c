/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Collision_ParseTranslateShapes(s32, u16 **, s32);

/* Reads from stream cursor the header of shape group groupIndex (two values stored at +5 and +6), then parses its
 * shapeCount shapes. */
s32 CollisionAnim_LoadTrack(s32 *data, u16 **cursor, s32 groupIndex, s32 shapeCount) {
    u16 *p;
    u16 shapeType;
    u16 b;
    u8 *group;
    p         = *cursor;
    shapeType = *p;
    *cursor   = p + 1;
    p         = *cursor;
    b         = *p;
    *cursor   = p + 1;
    group     = (u8 *) (*data + groupIndex * 8);
    group[5]  = (u8) shapeType;
    group[6]  = (u8) b;
    Collision_ParseTranslateShapes(*data + groupIndex * 8, cursor, shapeCount);
    return 1;
}
