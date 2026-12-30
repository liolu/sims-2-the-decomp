/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct W1 {
    s32 v;
};
struct VA {
    virtual void f0();
    virtual void f1();
    virtual s32 f2(void *a, W1 b, W1 c);
};

extern "C" void CActorScratch_EraseStroke(void *);

/* Stylus move: scratches the stroke if the point is inside the panel and it has been started (state 1), then
 * remembers the position. */
extern "C" void CActorScratch_OnTouchMove(void *self) {
    u8 *p          = (u8 *) self;
    VA *touchShape = *(VA **) (p + 0x74);
    s32 inside;
    s32 posX;
    s32 posY;
    volatile s32 tmp[3];

    inside = touchShape->f2(self, *(W1 *) (p + 0x80), *(W1 *) (p + 0x84));
    if (inside != 0 && *(s32 *) (p + 0x4A0) == 1) {
        CActorScratch_EraseStroke(self);
    }
    posX                = *(s32 *) (p + 0x80);
    tmp[0]              = posX;
    tmp[1]              = *(s32 *) (p + 0x84);
    *(s32 *) (p + 0x90) = posX;
    posY                = tmp[1];
    tmp[2]              = posY;
    *(s32 *) (p + 0x94) = posY;
}
