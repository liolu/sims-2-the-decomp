/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK gTextLayers;
extern s32 gScreen;

/* Redirects text to memory buffers: map mapBuffer, tileBuffer tileBuffer, is256 = 256 colours. */
void Text_SetDrawBuffers(s32 mapBuffer, s32 tileBuffer, s32 is256) {
    s32 offset;
    offset                                         = gScreen * 0x44;
    *(s32 *) ((u8 *) &gTextLayers + offset)        = mapBuffer;
    *(s32 *) ((u8 *) &gTextLayers + 4 + offset)    = mapBuffer;
    *(s32 *) ((u8 *) &gTextLayers + 8 + offset)    = tileBuffer;
    *(s32 *) ((u8 *) &gTextLayers + 0xC + offset)  = (is256 + 1) << 5;
    *(s32 *) ((u8 *) &gTextLayers + 0x10 + offset) = is256;
}
