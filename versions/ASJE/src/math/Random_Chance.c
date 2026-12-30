/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"
extern s8 gRandomLast;
extern s32 data_0213d658;
extern u32 *data_0213d65c;
s8 Random_Reload(void);

/* Returns 1 with an percent percent chance, from a draw between 0 and 100. */
s32 Random_Chance(u32 percent) {
    u32 draw;
    u32 *stateWord;
    u32 temper;
    u32 scaled;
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
    scaled = draw & 0x7FFF;
    scaled *= 101;
    if (percent < (scaled >> 15)) {
        return 0;
    }
    return 1;
}
