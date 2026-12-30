/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
typedef struct {
    s32 v;
} W;
extern u8 data_0211f848;
extern s32 gState;
void CActorSprite_SetResource(void *, void *);
s32 FX_Div(s32, s32, s32, s32);
void IActorStylusSlider_SetRatio(void *, W);
void State_SetMusicVolume(void *, W, s32);
void State_SetSfxVolume(void *, W, s32);

/* Volume slider released: rounds the value to a whole step and applies it to the music (slider 0) or the sound
 * effects (slider 1). */
void GPMenu_CSoundSlider_OnTouchEnd(u8 *self) {
    s32 scratch[8];
    s32 handle;
    s32 rounded;
    s32 tab;
    enum {
        KK = 0xa000
    } k;
    s32 state;
    s32 v;
    u16 sliderIndex;
    s32 scaled;

    if (((GPMenu_CSoundSlider *) self)->isPressed != 0) {
        ((GPMenu_CSoundSlider *) self)->isPressed = 0;
        handle                                    = (s32) ((GPMenu_CSoundSlider *) self)->handleSprite;
        *(s32 *) (handle + 0x14)                  = (*(s32 *) (handle + 0x14) & ~0xF000) | 0x1000;
        CActorSprite_SetResource(((GPMenu_CSoundSlider *) self)->handleSprite, &data_0211f848);
    }
    k          = KK;
    scratch[0] = k;
    scratch[3] = k;
    scaled     = (s32) (((long long) ((GPMenu_CSoundSlider *) self)->scale.x * k + 0x800) >> 12);
    rounded    = scaled + 0x800;
    scratch[2] = k;
    scratch[4] = k;
    scratch[1] = FX_Div(rounded & -0x1000, k, 0x1000, rounded);
    IActorStylusSlider_SetRatio(self, *(W *) &scratch[1]);
    sliderIndex = ((GPMenu_CSoundSlider *) self)->id;
    tab         = ((GPMenu_CSoundSlider *) self)->optionsTab;
    state       = gState;
    if (sliderIndex == 0) {
        v          = *(s32 *) (*(s32 *) (tab + 0x24) + 0x90);
        scratch[5] = v;
        State_SetMusicVolume((void *) &((GameState *) state)->musicVolume, *(W *) &scratch[5], v);
    } else {
        v          = *(s32 *) (*(s32 *) (tab + 0x28) + 0x90);
        scratch[6] = v;
        State_SetSfxVolume((void *) &((GameState *) state)->musicVolume, *(W *) &scratch[6], 1);
    }
}
