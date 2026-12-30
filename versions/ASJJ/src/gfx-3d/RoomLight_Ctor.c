/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Constructor of the room lighting (World+0x100): white colors, null directions, no track. */
void RoomLight_Ctor(RoomLighting *lighting) {
    s32 i;
    s32 zero;
    u8 *setCursor;
    u8 *lightCursor;
    u8 *setBase;
    setCursor = (u8 *) lighting + 8;
    zero      = 0;
    do {
        *(u16 *) (setCursor + 2) = 0xffff;
        *(u16 *) (setCursor + 4) = 0xffff;
        lightCursor              = setCursor + 8;
        setCursor                = setCursor + 0x38;
        do {
            *(u16 *) lightCursor        = 0xffff;
            *(s32 *) (lightCursor + 4)  = zero;
            *(s32 *) (lightCursor + 8)  = zero;
            *(s32 *) (lightCursor + 12) = zero;
            lightCursor                 = lightCursor + 0x10;
        } while (lightCursor != setCursor);
    } while (setCursor != (u8 *) &lighting->timeOfDay);
    setBase = ((u8 *) lighting);
    i       = 0;
    do {
        s32 *trackPtrs = (s32 *) lighting;
        trackPtrs[i]   = 0;
        i++;
        *(u8 *) (setBase + 8) = 0;
        setBase               = setBase + 0x38;
    } while (i < 2);
}
