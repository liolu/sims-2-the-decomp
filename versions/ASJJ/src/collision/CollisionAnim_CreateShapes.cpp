/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
};

extern "C" void CObjBgCollision_AllocShapes(void *a, u8 b);

/* Creates in the actor's CObjBgCollision the shapes needed by the loaded collision track. */
extern "C" void CollisionAnim_CreateShapes(u8 *data, VA *actor) {
    CObjBgCollision_AllocShapes((u8 *) actor + 0x24, data[0xa]);
    actor->f5();
}
