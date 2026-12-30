/* compiler: 1.2/sp3 */
#include "m2c.h"

extern s32 data_02142d94;
extern s32 (*data_02142d98)(M2C_UNK);
extern s32 data_02142da4;

/* Selects the sound output of Bink videos: arg0 = system function, sound = its parameter. Refuses to change it
 * while tracks are open. Returns 1 on success. */
s32 BinkSetSoundSystem(s32 (*arg0)(M2C_UNK), M2C_UNK sound) {
    s32 sndOpen;

    if (arg0 == NULL) {
        return 0;
    }
    if (data_02142d98 == NULL) {
        data_02142d98 = arg0;
    }
    if (data_02142d98 != arg0) {
        if (data_02142da4 == 0) {
            data_02142d98 = arg0;
            goto block_8;
        }
        return 0;
    }
block_8:
    sndOpen = data_02142d98(sound);
    if (sndOpen != 0) {
        data_02142d94 = sndOpen;
    }
    if (data_02142d94 != 0) {
        return 1;
    }
    return 0;
}
