/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
void Sound_SetMasterVolume(u8);
void Sound_Stop(s32);
s32 Sound_PlayIfStopped(s32, s32);
extern s32 data_02131618;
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

struct Obj {
    s32 unk0;
    Fx32 vol;
};

/* Sets the effects volume from ratio (0 to 0x1000, scaled by 0x7F) and stores it at state+4 (State+0x2F7C). If
 * playTest is non-zero, plays a test sound (0x47, or 0x48 at maximum). */
extern "C" void State_SetSfxVolume(Obj *state, Fx32 ratio, s32 playTest) {
    Sound_SetMasterVolume((u8) (ratio * Fx32(0x7f000)).toInt());
    state->vol = ratio;
    if (playTest != 0) {
        Sound_Stop(data_02131618);
        if (ratio < Fx32(0x1000)) {
            data_02131618 = Sound_PlayIfStopped(0x47, data_02131618);
        } else {
            data_02131618 = Sound_PlayIfStopped(0x48, data_02131618);
        }
    }
}
