/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 gState;

/* Script command 0x20: adds p0 (signed s16) to the money at State+0x2F68, clamped to 0..999999, and accumulates
 * earnings +4 or spending +8. */
void Script_OpAddMoney(u32 context, s16 *params) {
    s32 base = *(s32 *) &gState;
    s32 *moneyPtr;
    s32 total;
    s16 delta;

    delta = *params;
    *(s32 *) (base + 0x2f68) += delta;
    total    = *(s32 *) (base + 0x2f68);
    moneyPtr = (s32 *) (base + 0x2f68);

    if (0xf423f < total) {
        *moneyPtr = 0xf423f;
    } else if (total < 0) {
        *moneyPtr = 0;
    }

    if (delta > 0) {
        *(u8 *) (moneyPtr + 3) = 1;
        moneyPtr[1] += delta;
        if (moneyPtr[1] <= 0xf423f && moneyPtr[1] >= 0) {
            return;
        }
        moneyPtr[1] = 0xf423f;
        return;
    }

    moneyPtr[2] -= delta;
    if (moneyPtr[2] <= 0xf423f && moneyPtr[2] >= 0) {
        return;
    }
    moneyPtr[2] = 0xf423f;
}
