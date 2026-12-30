/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void Sound_Play(s32);
void MetalDetector_SetDisplayState(void *, s32);

/* Press on on/off: goes from state 3 (on) to 4 (switching off), otherwise to 2 (switching on), or 0 (closing) if
 * energy is zero; plays sound 0x26F. */
void CButtonPower_OnClick(CButtonPower *self) {
    u8 *detector;
    s32 newState;
    detector = (u8 *) self->scale.x;
    if (*(s32 *) (detector + 0x9C) == 3) {
        newState = 4;
    } else {
        newState = 2;
    }
    *(s32 *) (detector + 0x9C) = newState;
    if (*(s32 *) (detector + 0x9C) == 2) {
        if (*(s32 *) (detector + 0xD0) == 0) {
            *(s32 *) (detector + 0x9C) = 0;
        }
    }
    MetalDetector_SetDisplayState(detector + 0x3C, *(s32 *) (detector + 0x9C));
    Sound_Play(0x26F);
}
