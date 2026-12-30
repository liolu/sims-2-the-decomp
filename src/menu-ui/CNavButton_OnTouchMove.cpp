/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 v;
} Wd;

struct VA2 {
    virtual void f0();
    virtual void f1();
    virtual s32 f2(void *a, Wd b, Wd c);
};

extern "C" void CActorSprite_SetFrame(void *a, s32 b);

/* While touched, shows the pressed or normal frame of the button depending on whether the stylus is in its zone. */
extern "C" void CNavButton_OnTouchMove(void *self) {
    VA2 *region = *(VA2 **) ((unsigned char *) self + 0x74);
    s32 r       = region->f2(self, *(Wd *) ((unsigned char *) self + 0x80), *(Wd *) ((unsigned char *) self + 0x84));
    CActorSprite_SetFrame(self, r);
}
