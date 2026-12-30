/* compiler: 1.2/sp2p3 */
#include "m2c.h"
void CActorSprite_RenderText(s32 a, void *p);

/* Replaces the string of existing text sprite a0 with str and redraws its tiles. */
void CActorSprite_SetText(s32 a0, s32 str, s32 a2, s32 a3) {
    CActorSprite_RenderText(a0, &str);
}
