/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Sets or clears, according to enable, bit 1 of the flags of every sprite in group group. */
void SpriteGroup_SetFlag1(void *group, s32 enable) {
    u32 i;
    u8 *sprite;
    i = 0;
    if (i >= ((SpriteGroup *) group)->capacity) {
        return;
    }
    do {
        sprite = (*(u8 ***) group)[i];
        if (sprite != 0) {
            if (enable != 0) {
                *(u32 *) (sprite + 4) = *(u32 *) (sprite + 4) | 1;
            } else {
                *(u32 *) (sprite + 4) = *(u32 *) (sprite + 4) & ~1;
            }
        }
        i++;
    } while (i < ((SpriteGroup *) group)->capacity);
}
