/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
extern M2C_UNK gHeroVoiceSounds;

/* Returns the voice sound number soundIndex for the hero's gender, in gHeroVoiceSounds (22 16-bit entries per
 * gender). */
u16 CActorHero_GetVoiceSound(CActorHero *self, s32 soundIndex) {
    s32 genderId = 0x39;
    u16 v        = self->id;
    if (v == 0x3A || v == 0x3C) {
        genderId = 0x3A;
    }
    return *(u16 *) ((u8 *) &gHeroVoiceSounds + (genderId - 0x39) * 0x2C + soundIndex * 2);
}
