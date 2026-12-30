/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VC {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 b);
};
extern "C" void CController_Ctor(void *, void *, void *);
extern "C" void ControllerParams_SetType(void *, s32);
extern "C" void ControllerParams_Ctor(void *);
extern "C" u8 CFadeController_vtable;

/* Constructor of the actor transparency fade controller (type 0x46): by default fades out its own actor in 32
 * frames. */
extern "C" void *CFadeController_Ctor(void *self, void *actor) {
    volatile s32 fr[4];
    u8 *p = (u8 *) self;
    u8 *params;
    CController_Ctor(self, actor, (u8 *) self + 0x18);
    params       = (u8 *) self + 0x18;
    *(void **) p = (void *) &CFadeController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x46);
    *(s32 *) (params + 0x10) = 0;
    fr[0]                    = 0x1000;
    fr[2]                    = 0x1000;
    *(s32 *) (params + 0x14) = 0x1000;
    fr[1]                    = 0;
    fr[3]                    = 0;
    *(s32 *) (params + 0x18) = 0;
    *(s32 *) (params + 0x1C) = 0x20;
    *(s8 *) (params + 0x20)  = 0;
    *(s8 *) (params + 0x21)  = 1;
    *(s8 *) (params + 0x22)  = 0;
    *(s8 *) (params + 0x23)  = 0;
    *(s16 *) (p + 0x10)      = 0x46;
    ((VC *) self)->f3(*(s32 *) ((u8 *) actor + 4));
    return self;
}
