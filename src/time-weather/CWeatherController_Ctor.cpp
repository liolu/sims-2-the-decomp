/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(void *a);
};

extern "C" void CController_Ctor(void *a, void *b, void *c);
extern "C" void ControllerParams_Ctor(void *a);
extern "C" void ControllerParams_SetType(void *a, s32 b);
extern "C" u8 CWeatherController_vtable;

/* Constructor of the controller that changes the weather or sky (type 0x34): speed 1.0, type 0, no waiting. */
extern "C" void *CWeatherController_Ctor(u8 *self, u8 *owner) {
    u8 *params;
    volatile s32 tmp[2];

    CController_Ctor(self, owner, self + 0x18);
    params                                = self + 0x18;
    ((CWeatherController *) self)->vtable = (void *) &CWeatherController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x34);
    tmp[0]                              = 0x1000;
    tmp[1]                              = 0x1000;
    *(u32 *) (params + 0x10)            = 0x1000;
    *(u32 *) (params + 0x14)            = 0;
    *(s8 *) (params + 0x18)             = 0;
    ((CWeatherController *) self)->type = 0x34;
    ((VA *) self)->f3(*(void **) (owner + 4));
    ((CWeatherController *) self)->started = 0;
    return self;
}
