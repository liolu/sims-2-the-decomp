/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a, s32 b, s32 c);
    virtual void f4(s32 a);
};

extern "C" VA *CObjBgCollision_AddShape(void *a, s32 b, s32 c);

/* Allocates a collision shape by type (0 sphere, 3 cylinder, 4 rotated cube, 5 cube) and attaches it to the actor. */
extern "C" void *CObjBgCollision_CreateShape(void *self, s32 slotIndex, s32 shapeType, s32 arg3, s32 arg4, s32 arg5) {
    VA *shape;

    switch (shapeType) {
        case 0:
            shape = CObjBgCollision_AddShape(self, shapeType, slotIndex);
            shape->f3(shapeType, arg4, arg5);
            break;
        case 4:
            shape = CObjBgCollision_AddShape(self, shapeType, slotIndex);
            shape->f3(shapeType, arg4, arg5);
            break;
        case 5:
            shape = CObjBgCollision_AddShape(self, shapeType, slotIndex);
            shape->f3(shapeType, arg4, arg5);
            break;
        case 3:
            shape = CObjBgCollision_AddShape(self, shapeType, slotIndex);
            shape->f3(shapeType, arg4, arg5);
            break;
    }
    shape->f4(arg4);
    *(u8 *) ((u8 *) shape + 0x16) = (u8) arg3;
    if (*(u8 *) ((u8 *) shape + 0x14) == 0) {
        if ((void *) ((CObjBgCollision *) self)->mainShape == 0) {
            *(VA **) ((u8 *) self + 0xC) = shape;
        }
    }
    return shape;
}
