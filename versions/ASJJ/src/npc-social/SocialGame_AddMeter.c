/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    s32 v;
} W;
extern void CMoodMeter_SetRatio(void *, W, s32);
extern s32 FX_Div(s32, s32);

/* Adds amount (Fx32) to a meter and redraws it: non-zero forNpc = the NPC meter (+0xDC), else the player one
 * (+0xD4); used by the ghost. */
void SocialGame_AddMeter(void *game, volatile s32 amount, s32 forNpc, ...) {
    volatile s32 frame[4];
    s32 maxValue;
    u8 *bytes = (u8 *) game;

    if (forNpc != 0) {
        *(s32 *) (bytes + 0xDC) = *(s32 *) (bytes + 0xDC) + amount;
        maxValue                = *(s32 *) (bytes + 0xE0);
        frame[2]                = maxValue;
        frame[0]                = FX_Div(*(s32 *) (bytes + 0xDC), maxValue);
        CMoodMeter_SetRatio(bytes + 0x9C, *(W *) &frame[0], 1);
        return;
    }
    *(s32 *) (bytes + 0xD4) = *(s32 *) (bytes + 0xD4) + amount;
    maxValue                = *(s32 *) (bytes + 0xD8);
    frame[3]                = maxValue;
    frame[1]                = FX_Div(*(s32 *) (bytes + 0xD4), maxValue);
    CMoodMeter_SetRatio(*(void **) (bytes + 0x98), *(W *) &frame[1], 1);
}
