/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern s8 gRandomLast;
extern s32 data_0213d658;
extern u32 *data_0213d65c;
s8 Random_Reload(void);

/* Returns a random number between minValue and maxValue inclusive (Mersenne Twister). */
s32 Random_GetRange(s32 minValue, s32 maxValue) {
    u32 draw;
    u32 *stateWord;
    u32 temper;
    if (minValue == maxValue) {
        return minValue;
    }
    data_0213d658 = data_0213d658 - 1;
    if (data_0213d658 < 0) {
        draw = Random_Reload();
    } else {
        stateWord     = data_0213d65c;
        data_0213d65c = stateWord + 1;
        temper        = *stateWord;
        temper        = temper ^ (temper >> 11);
        temper        = temper ^ (0x9D2C5680 & (temper << 7));
        temper        = temper ^ (0xEFC60000 & (temper << 15));
        draw          = temper ^ (temper >> 18);
        gRandomLast   = draw;
    }
    return minValue + (((s32) ((draw & 0x7FFF) * ((maxValue - minValue) + 1))) >> 15);
}
