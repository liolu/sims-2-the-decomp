#include "m2c.h"

/* Microphone recording-finished callback: sets bit 2 of +0xA6C of the mixer received in mixer. */
void CMusicGame_OnMicFinished(s32 arg0, void *mixer) {
    M2C_FIELD(mixer, u8 *, 0xA6C) = (u8) (M2C_FIELD(mixer, u8 *, 0xA6C) | 2);
}
