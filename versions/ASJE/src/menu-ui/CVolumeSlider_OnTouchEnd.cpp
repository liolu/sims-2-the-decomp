/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern "C" {
void Sound_SetMasterVolume(u8);
void Sound_Stop(s32);
s32 Sound_PlayIfStopped(s32, s32);
extern s32 data_021319d8;
extern GameState *gState;
extern char data_0211e6f8[];
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    s32 toInt() const {
        return (v + 0x800) >> 12;
    }
};

struct Snd {
    s32 unk0;
    Fx32 vol;
};

struct Thing {
    u8 pad[0x14];
    u32 f14;
    u8 pad18[0x90 - 0x18];
    Fx32 x90;
    u8 pad94[0xb0 - 0x94];
    u8 b0;
};

extern "C" void CActorSprite_SetResource(Thing *o, const char *s);

static inline void SetVol(Snd *o, Fx32 a, s32 flag) {
    Sound_SetMasterVolume((u8) (a * Fx32(0x7f000)).toInt());
    o->vol = a;
    if (flag != 0) {
        Sound_Stop(data_021319d8);
        if (a < Fx32(0x1000)) {
            data_021319d8 = Sound_PlayIfStopped(0x47, data_021319d8);
        } else {
            data_021319d8 = Sound_PlayIfStopped(0x48, data_021319d8);
        }
    }
}

/* On release, restores the normal slider picture; for sound effects, saves the volume to gState +0x2F74 and plays
 * a test sound. */
extern "C" void CVolumeSlider_OnTouchEnd(Thing *slider) {
    slider->f14 = (slider->f14 & ~0xf000) | 0x3000;
    CActorSprite_SetResource(slider, data_0211e6f8);
    if (slider->b0 != 0) {
        return;
    }
    Fx32 a = slider->x90;
    SetVol((Snd *) &gState->musicVolume, a, 1);
}
