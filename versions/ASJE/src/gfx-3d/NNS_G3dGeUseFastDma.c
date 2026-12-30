#include "m2c.h"

extern s32 data_02145ddc;

/* Sets whether display lists are sent with the fast DMA, according to useFast. */
void NNS_G3dGeUseFastDma(s32 useFast) {
    data_02145ddc = useFast;
}
