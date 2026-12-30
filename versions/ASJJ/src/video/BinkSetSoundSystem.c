/* compiler: 1.2/sp3 */
#include "m2c.h"

extern s32 data_021429f4;
extern s32 (*data_021429f8)(M2C_UNK);
extern s32 data_02142a04;

/* Selects the sound output of Bink videos: arg0 = system function, sound = its parameter. Refuses to change it
 * while tracks are open. Returns 1 on success. */
s32 BinkSetSoundSystem(s32 (*arg0)(M2C_UNK), M2C_UNK sound) {
    s32 sndOpen;

    if (arg0 == NULL) {
        return 0;
    }
    if (data_021429f8 == NULL) {
        data_021429f8 = arg0;
    }
    if (data_021429f8 != arg0) {
        if (data_02142a04 == 0) {
            data_021429f8 = arg0;
            goto block_8;
        }
        return 0;
    }
block_8:
    sndOpen = data_021429f8(sound);
    if (sndOpen != 0) {
        data_021429f4 = sndOpen;
    }
    if (data_021429f4 != 0) {
        return 1;
    }
    return 0;
}
