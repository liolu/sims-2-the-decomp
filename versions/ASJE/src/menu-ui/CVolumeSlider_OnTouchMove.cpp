/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern "C" {
void Music_SetVolume(u8);
extern GameState *gState;
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    s32 toInt() const {
        return (v + 0x800) >> 12;
    }
};

static inline Fx32 id(Fx32 x) {
    return x;
}

static inline Fx32 f(Fx32 a) {
    Music_SetVolume((u8) (a * Fx32(0x7f000)).toInt());
    return id(a);
}

struct Obj {
    u8 pad[0x90];
    Fx32 x90;
    u8 pad2[0x1C];
    u8 b0;
};

/* While dragging, applies ratio +0x90 at once to the music volume (gState +0x2F70); no effect for the effects
 * slider (+0xB0 zero). */
extern "C" void CVolumeSlider_OnTouchMove(Obj *self) {
    if (self->b0 != 0) {
        Fx32 a          = self->x90;
        Fx32 *volumePtr = (Fx32 *) &gState->musicVolume;
        *volumePtr      = f(a);
    }
}
