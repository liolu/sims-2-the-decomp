/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(int);
};
extern "C" {
void CController_Ctor(...);
void ControllerParams_SetType(...);
void ControllerParams_Ctor(...);
extern int CGoonController_vtable;

/* Constructor of the controller of enemy bandits, aliens and robots (type 0x2F): zeroes the alert (+0x28), hit,
 * stunned and defeated states (+0x3E to +0x40), victim (+0x44) and shot delay (+0x48). */
void *CGoonController_Ctor(void *self, void *owner) {
    u8 *bytes = (u8 *) self;
    CController_Ctor(self, owner, bytes + 0x18);
    u8 *q           = bytes + 0x18;
    *(int **) bytes = &CGoonController_vtable;
    ControllerParams_Ctor(q);
    ControllerParams_SetType(q, 0x2F);
    *(s32 *) (bytes + 0x30) = 0;
    *(s32 *) (bytes + 0x34) = 0;
    *(s32 *) (bytes + 0x38) = 0;
    *(s16 *) (bytes + 0x10) = 0x2F;
    ((VA *) self)->f3(*(s32 *) ((u8 *) owner + 4));
    bytes[0x28]             = 0;
    *(s8 *) (bytes + 0x29)  = -1;
    bytes[0x2B]             = 0;
    bytes[0x3C]             = 0;
    bytes[0x2C]             = 0;
    bytes[0x3D]             = 0;
    bytes[0x41]             = 0;
    bytes[0x3E]             = 0;
    bytes[0x3F]             = 0;
    bytes[0x40]             = 0;
    *(s32 *) (bytes + 0x44) = 0;
    *(s16 *) (bytes + 0x48) = 0;
    return self;
}
}
