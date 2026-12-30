/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
void Music_SetVolume(u8);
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

/* Sets the music volume from a ratio ratio (0 to 0x1000) scaled by 0x7F and returns that ratio, kept in
 * State+0x2F78. */
extern "C" Fx32 State_SetMusicVolume(Fx32 ratio) {
    Music_SetVolume((u8) (ratio * Fx32(0x7f000)).toInt());
    return id(ratio);
}
