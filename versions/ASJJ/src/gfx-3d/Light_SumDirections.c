/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 Light_FindInRange(u8 *, s32, u8 *, s32 *);
void Light_AddDirection(s32, u32, u8 *, u8 *);

/* Looks up the room lights of list lightList near position position and adds their directions to vector vector. */
void Light_SumDirections(u8 *lightList, u8 *position, u8 *vector) {
    s32 cursor;
    s32 light;
    u32 slot;

    cursor = 0;
    light  = Light_FindInRange(lightList, 0, position, &cursor);
    slot   = 3;
    while (light != 0 && slot <= 3) {
        Light_AddDirection(light, slot, position, vector);
        light = Light_FindInRange(lightList, cursor, position, &cursor);
        slot += 1;
    }
}
