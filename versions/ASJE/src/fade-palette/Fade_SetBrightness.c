#include "m2c.h"

M2C_UNK Fade_QueueBrightness(s32);
extern M2C_UNK data_0213d7e8;
extern s32 gScreen;

/* Immediately sets the fade brightness of the current screen to brightness (-16 black, 16 white). */
void Fade_SetBrightness(s32 unused, s32 brightness) {
    *((M2C_UNK *) ((s8 *) &data_0213d7e8 + (gScreen << 5))) = brightness;
    Fade_QueueBrightness(brightness);
}
