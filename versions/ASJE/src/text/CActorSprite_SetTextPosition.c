/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 Text_GetHeight(M2C_UNK);
s32 Text_MeasureWidth(M2C_UNK);

/* Places text sprite self at (posX, posY) with alignment align for string str: 1 centred in X, 2 right, 4 centred
 * in Y, 8 bottom. */
void CActorSprite_SetTextPosition(CActorSprite *self, M2C_UNK str, s16 posX, s16 posY, s32 align) {
    volatile s32 tmp[4];
    s16 top;
    s16 left;
    u32 textWidth;
    u32 textHeight;
    s32 fxLeft;
    s32 fxTop;

    left = posX;
    top  = posY;
    if (align & 1) {
        textWidth = Text_MeasureWidth(str) + 1;
        left -= (s32) (textWidth + (textWidth >> 0x1F)) >> 1;
    }
    if (align & 2) {
        left -= Text_MeasureWidth(str);
    }
    if (align & 4) {
        textHeight = Text_GetHeight(str) + 1;
        top -= (s32) (textHeight + (textHeight >> 0x1F)) >> 1;
    }
    if (align & 8) {
        top -= Text_GetHeight(str);
    }
    fxLeft     = (s32) (left << 0xC);
    tmp[0]     = fxLeft;
    tmp[2]     = fxLeft;
    self->posX = fxLeft;
    fxTop      = (s32) (top << 0xC);
    tmp[1]     = fxTop;
    tmp[3]     = fxTop;
    self->posY = fxTop;
}
