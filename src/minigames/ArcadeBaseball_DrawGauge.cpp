/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    s32 Int() const {
        return v >> 12;
    }
};

struct St {
    u8 pad0[0x24];
    Fx32 x24;
    u8 n;
};

struct Glyph {
    u16 rows[8];
};

extern "C" {
extern St *gArcadeBaseball;
extern Glyph data_02124f54[];
extern Glyph data_02125054;
void ArcadeBaseball_DrawSprite8(s32, s32, Glyph *, u8);

/* Baseball arcade: draws the oscillating gauge (0 to 32) during the first two presses; its color tells power or
 * angle. */
void ArcadeBaseball_DrawGauge(void) {
    if (gArcadeBaseball->n >= 2) {
        return;
    }
    if (!(gArcadeBaseball->x24 > Fx32(0x10000))) {
        ArcadeBaseball_DrawSprite8(0x28, 0x28, &data_02124f54[(u8) gArcadeBaseball->x24.Int()], gArcadeBaseball->n + 1);
        ArcadeBaseball_DrawSprite8(0x28, 0x30, &data_02124f54[(u8) gArcadeBaseball->x24.Int()], gArcadeBaseball->n + 1);
    } else {
        ArcadeBaseball_DrawSprite8(0x28, 0x28, &data_02125054, gArcadeBaseball->n + 1);
        ArcadeBaseball_DrawSprite8(0x38, 0x28, &data_02124f54[(u8) (gArcadeBaseball->x24 - Fx32(0x10000)).Int()],
                                   gArcadeBaseball->n + 1);
        ArcadeBaseball_DrawSprite8(0x28, 0x30, &data_02125054, gArcadeBaseball->n + 1);
        ArcadeBaseball_DrawSprite8(0x38, 0x30, &data_02124f54[(u8) (gArcadeBaseball->x24 - Fx32(0x10000)).Int()],
                                   gArcadeBaseball->n + 1);
    }
}
}
