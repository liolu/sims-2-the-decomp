/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Converts the choices queued by the PREP button into commands: tracks to toggle (0), track 4 variation and change
 * 5, then end of list (10). */
void MusicGame_EmitPreparedTracks(u8 **cursor, s32 *commandCount, u8 *prepared) {

    s32 i;

    i = 0;
    do {
        if (prepared[2] & (1 << i)) {
            (*cursor)[0] = 0;
            (*cursor)[1] = (u8) i;
            *cursor += 2;
            *commandCount += 1;
        }
        i++;
    } while (i < 8);
    if (prepared[3] != 4) {
        (*cursor)[0] = 4;
        (*cursor)[1] = prepared[3];
        *cursor += 2;
        *commandCount += 1;
    }
    if (prepared[4] != 2) {
        (*cursor)[0] = 5;
        (*cursor)[1] = prepared[4];
        *cursor += 2;
        *commandCount += 1;
    }
    (*cursor)[0] = 0xA;
    (*cursor)[1] = 0;
}
