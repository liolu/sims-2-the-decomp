/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VObj020250ec {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32);
};
typedef struct Vec2_020250ec {
    s32 x;
    s32 y;
} Vec2_020250ec;
extern "C" void CController_Ctor(void *, void *, void *);
extern "C" void ControllerParams_Ctor(void *);
extern "C" void ControllerParams_SetType(void *, s32);
typedef struct Params020250ec {
    u8 unk0[0x20];
    s32 unk20;
    u8 unk24;
    u8 unk25[3];
} Params020250ec;
extern "C" void CRandomWalkControllerParams_Ctor(Params020250ec *);
extern "C" void ControllerParams_Dtor(Params020250ec *);
extern "C" void Actor_AddController(s32, s32, Params020250ec *, void *);
extern u8 CCowController_vtable[];

/* Constructor of the cow and bull controller (type 0x2A): starts a slow random walk (0.3) without the
 * character-specific animations. */
extern "C" u8 *CCowController_Ctor(u8 *self, u8 *params) {
    u8 *ownParams;
    Params020250ec walkParams;
    volatile Vec2_020250ec speed;
    CController_Ctor(self, params, self + 0x18);
    ownParams       = self + 0x18;
    *(void **) self = CCowController_vtable;
    ControllerParams_Ctor(ownParams);
    ControllerParams_SetType(ownParams, 0x2A);
    ownParams[0x10]             = 1;
    *(s32 *) (ownParams + 0x18) = 9;
    *(s32 *) (ownParams + 0x14) = *(s32 *) (ownParams + 0x18);
    *(u16 *) (self + 0x10)      = 0x2A;
    ((VObj020250ec *) self)->f3(*(s32 *) (params + 4));
    self[0x34]             = 0;
    self[0x35]             = 0;
    *(s32 *) (self + 0x38) = 0;
    self[0x46]             = 0;
    CRandomWalkControllerParams_Ctor(&walkParams);
    walkParams.unk24 = 0;
    speed.x          = 0x4CC;
    speed.y          = 0x4CC;
    walkParams.unk20 = 0x4CC;
    Actor_AddController(*(s32 *) (self + 4), 10, &walkParams, self);
    *(s32 *) (self + 0x40) = 0;
    self[0x45]             = 0;
    ControllerParams_Dtor(&walkParams);
    return self;
}
