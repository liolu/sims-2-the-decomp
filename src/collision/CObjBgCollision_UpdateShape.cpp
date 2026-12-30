/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VD {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual s32 f3(s32 b, s32 c, s32 d);
    virtual s32 f4(s32 a);
};
extern "C" {
void CObjBgCollision_CreateShape(void *, s32, s32, s32, s32, s32);

/* Applies new parameters and the actor transform to the shape at index slotIndex; -1 means the main shape. Creates
 * the shape if it does not exist. */
void CObjBgCollision_UpdateShape(void *self, s32 slotIndex, s32 arg2, s32 arg3, s32 a4, s32 a5) {
    void *shape;
    if (slotIndex == -1) {
        shape = (void *) ((CObjBgCollision *) self)->mainShape;
    } else {
        shape = ((void **) ((CObjBgCollision *) self)->shapes)[slotIndex];
    }
    if (shape != NULL) {
        if (((VD *) shape)->f4(a4) == 0) {
            return;
        }
        ((VD *) shape)->f3(arg3, a4, a5);
        return;
    }
    CObjBgCollision_CreateShape(self, slotIndex, arg3, arg2, a4, a5);
}
}
