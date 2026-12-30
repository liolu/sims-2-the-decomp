/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VD {
    virtual ~VD();
    virtual void f1();
};
struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" u8 MD_Controller_vtable[];
extern "C" u8 CMenu_vtable[];
extern "C" void MetalDetector_StopDisplay(void *arg0);

/* Complete destructor of the detector: stops the ground perspective, destroys the target (+0x64) and the icons
 * (+0x68 and +0x78), without freeing the object. */
extern "C" u8 *MD_Controller_Dtor(u8 *self) {
    VD *target;
    VA *sprite;
    s32 i;

    *(u8 **) self = MD_Controller_vtable;
    MetalDetector_StopDisplay(self + 0x3C);
    target = *(VD **) (self + 0x64);
    if (target != 0) {
        delete target;
    }
    i = 0;
    do {
        sprite = ((VA **) (self + 0x68))[i];
        if (sprite != 0) {
            sprite->f1();
        }
        sprite = ((VA **) (self + 0x78))[i];
        if (sprite != 0) {
            sprite->f1();
        }
        i++;
    } while (i < 4);
    *(u8 **) self = CMenu_vtable;
    return self;
}
