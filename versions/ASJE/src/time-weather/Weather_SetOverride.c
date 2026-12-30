/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    s32 v;
} Fx;

/* Stores the forced ambience preset (+9) and its transition speed speed (+0xC), for example from a script or a
 * social duel. */
void Weather_SetOverride(u8 *weather, u8 preset, Fx speed) {
    *(u8 *) (weather + 0x9)  = preset;
    *(s32 *) (weather + 0xC) = speed.v;
}
