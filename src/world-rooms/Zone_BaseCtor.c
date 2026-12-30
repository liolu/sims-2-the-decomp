/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 gVec3One;

/* Base constructor shared by the special zones (wander, dust, exit, trigger): center at zero, type +0x18 set to
 * 21, fields +0x19 to +0x1B set to 0xFF. */
void Zone_BaseCtor(void *zone) {
    volatile s32 sp0;
    volatile s32 sp4;
    u8 *p;
    p                          = (u8 *) zone;
    *(s32 *) p                 = 0;
    ((Zone *) p)->centerY      = 0;
    ((Zone *) p)->centerZ      = 0;
    ((Zone *) p)->halfX        = *(s32 *) &gVec3One;
    sp0                        = *(s32 *) ((u8 *) &gVec3One + 4);
    ((Zone *) p)->halfY        = *(s32 *) ((u8 *) &gVec3One + 4);
    sp4                        = *(s32 *) ((u8 *) &gVec3One + 8);
    ((Zone *) p)->halfZ        = *(s32 *) ((u8 *) &gVec3One + 8);
    ((Zone *) p)->zoneType     = 21;
    ((Zone *) p)->destRoom     = 255;
    ((Zone *) p)->destEntrance = 255;
    ((Zone *) p)->unk_1B       = 255;
}
