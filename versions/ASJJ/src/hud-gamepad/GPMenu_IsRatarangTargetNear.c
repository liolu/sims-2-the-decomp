/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern s32 gScreen;
extern GameWorld *gWorld;
s32 World_FindNearestActor(void *, void *, s32, s32, s32, s32, s32);

/* Returns 1 if a character targeted by the Ratarang is near the player (actor type 2, filter 9); used to animate
 * the button. */
s32 GPMenu_IsRatarangTargetNear(void) {
    s32 result = 0;
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    if (gWorld->player != NULL) {
        volatile s32 scale;
        scale = 0x2710000;
        if (World_FindNearestActor(gWorld, gWorld->player, 2, -1, 0x2710000, 9, 1) != 0) {
            result = 1;
        }
    }
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    return result;
}
