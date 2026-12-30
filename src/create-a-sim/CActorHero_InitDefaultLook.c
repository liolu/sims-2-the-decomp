/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    u8 a, b, c, d;
} B4;
extern B4 gHeroPartBaseNodes;

typedef struct {
    u16 h[12];
    u8 pad18[4];
    u8 c[4];
    u8 f20;
} Obj;

static inline u8 GetB(s32 arg0) {
    B4 t = gHeroPartBaseNodes;
    return ((u8 *) &t)[arg0];
}

/* Fills appearance structure look (0x24 bytes) with the default textures, colors and nodes of hero heroId, female
 * (0x39) or male (0x3A). */
void CActorHero_InitDefaultLook(s32 heroId, Obj *look) {
    look->c[0]  = GetB(0);
    look->c[1]  = GetB(1);
    look->c[2]  = GetB(2) + 1;
    look->c[3]  = GetB(3);
    look->h[0]  = 0xffff;
    look->h[1]  = 0xffff;
    look->h[2]  = 0xffff;
    look->h[3]  = 0xffff;
    look->h[4]  = 0xffff;
    look->h[5]  = 0xffff;
    look->h[6]  = 0xffff;
    look->h[7]  = 0xffff;
    look->h[8]  = 0xffff;
    look->h[9]  = 0;
    look->h[10] = 0xffff;
    look->h[11] = 0;
    look->f20   = 0;
    if (heroId == 0x39) {
        look->h[0] = 0xc0d;
        look->h[1] = 0xcfc;
        look->h[2] = 0xc20;
        look->h[3] = 8;
        look->h[4] = 10;
        look->h[5] = 0x19;
        look->h[7] = 9;
        return;
    }
    look->h[0] = 0x1295;
    look->h[1] = 0x137c;
    look->h[2] = 0x12aa;
    look->h[3] = 1;
    look->h[4] = 10;
    look->h[5] = 0x19;
    look->h[7] = 9;
}
