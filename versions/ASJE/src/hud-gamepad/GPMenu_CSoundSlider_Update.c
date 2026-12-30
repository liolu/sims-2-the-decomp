/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
void IActorStylusSlider_Update();

/* Updates the volume slider and gives its position as target point (+0x58) to the handle sprite. */
void GPMenu_CSoundSlider_Update(GPMenu_CSoundSlider *self) {
    volatile s32 scratch[2];
    u8 *handle;
    u8 *targetPos;
    s32 coord;
    IActorStylusSlider_Update();
    handle                   = (u8 *) self->handleSprite;
    targetPos                = handle + 0x58;
    coord                    = self->spriteX;
    scratch[0]               = coord;
    *(s32 *) targetPos       = coord;
    coord                    = self->spriteY;
    scratch[1]               = coord;
    *(s32 *) (targetPos + 4) = coord;
}
