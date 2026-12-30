/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
typedef struct {
    u8 pad[0x10];
    s32 h;
    s32 m;
    s32 s;
} Clock;
typedef struct {
    s32 a;
    u8 f[8];
    s32 t[7];
} T;
s32 FX_ModS32(s32 a, s32 b);
extern GameState *gState;

/* Puts out the 7 possible fires and brings their times to the current time; no current room (0x21). */
void Fire_Reset(T *fires) {
    u8 i;
    for (i = 0; i < 7; i++) {
        Clock *c;
        s32 oldTime;
        s32 h, m, s;
        fires->f[i] = 0;
        oldTime     = fires->t[i];
        c           = (Clock *) gState->date;
        s           = c->s;
        m           = c->m;
        h           = c->h;
        if (oldTime < 0) {
            fires->t[i] -= FX_ModS32(oldTime + 0x80000000, 86400);
        } else {
            fires->t[i] -= FX_ModS32(oldTime, 86400);
        }
        fires->t[i] += s + (m * 60 + h * 3600);
    }
    fires->a = 0x21;
}
