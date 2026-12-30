/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Sound_Stop(s32 arg0);

/* Stops the metal detector: cuts the looping sound whose id is at +0xE0 and sets that field back to -1. */
void MD_Controller_Stop(u8 *self) {
    if (*(s32 *) (self + 0xE0) != -1) {
        Sound_Stop(*(s32 *) (self + 0xE0));
        *(s32 *) (self + 0xE0) = -1;
    }
}
