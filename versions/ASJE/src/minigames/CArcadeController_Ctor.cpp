/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
void CController_Ctor(void *a, void *b, void *c);
void ControllerParams_Ctor(void *a);
void ControllerParams_SetType(void *a, s32 b);
void Vec3_Clear(void *a);
void Vec3_CtorZero(void *a);
void Fx_FromInt(void *a, s32 b);
void Vec3_Set(void *a, void *b, void *c, void *d);
void Mtx_CtorEmpty(void *a);
s32 Sound_PlayAt(s32 a, void *b);
extern u8 CArcadeController_vtable;
}

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(void *a);
};

/* Constructor of the arcade machine controller (type 0x31): game 0xA by default; games 2, 4 and 5 start an ambient
 * sound (0x29, 0x22, 0x2E) kept at +0x9C. */
extern "C" void *CArcadeController_Ctor(void *controller, void *arg1) {
    u8 *self = (u8 *) controller;
    u8 *params;
    s32 c0;
    s32 c1;
    s32 c2;
    s32 gameMode;

    CController_Ctor(controller, arg1, self + 0x18);
    params          = self + 0x18;
    *(void **) self = (void *) &CArcadeController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x31);
    params[0x10] = 0x0A;
    Vec3_Clear(self + 0x30);
    Vec3_CtorZero(self + 0x3c);
    Fx_FromInt(&c2, 1);
    Fx_FromInt(&c1, 1);
    Fx_FromInt(&c0, 1);
    Vec3_Set(self + 0x48, &c0, &c1, &c2);
    Mtx_CtorEmpty(self + 0x54);
    self[0x94]             = 1;
    *(u16 *) (self + 0x10) = 0x31;
    ((VA *) controller)->f3(*(void **) ((u8 *) arg1 + 4));
    self[0x2C] = 0;
    gameMode   = self[0x28];
    if (gameMode == 2) {
        *(s32 *) (self + 0x9C) = Sound_PlayAt(0x29, *(u8 **) (self + 4) + 0x78);
    } else if (gameMode == 4) {
        *(s32 *) (self + 0x9C) = Sound_PlayAt(0x22, *(u8 **) (self + 4) + 0x78);
    } else if (gameMode != 5) {
        *(s32 *) (self + 0x9C) = -1;
    } else {
        *(s32 *) (self + 0x9C) = Sound_PlayAt(0x2E, *(u8 **) (self + 4) + 0x78);
    }
    return controller;
}
