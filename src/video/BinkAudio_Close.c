/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

M2C_UNK radfree(u8 *);

/* Frees the Bink audio decoder of a track (decoder), allocated as a single block. */
void BinkAudio_Close(u8 *decoder) {
    radfree(decoder);
}
