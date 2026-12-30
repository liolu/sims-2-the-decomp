/* compiler: 1.2/sp2p3  */
/* CGradualLookAtController_Ctor from sims-2-the/src/auto/CGradualLookAtController_Ctor.cpp (same code in another game of this
 * workspace), reused by tools/donor_match.py */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef long s32;
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32);
};
extern "C" {
extern void CController_Ctor(...);
extern void ControllerParams_SetType(...);
extern void ControllerParams_Ctor(...);
extern u8 CGradualLookAtController_vtable;

/* Constructor of the controller that gradually turns an actor toward a target (type 0x10): default step 0.1 radian
 * and animation 7. Turns its own actor if none is given. */
void *CGradualLookAtController_Ctor(u8 *self, u8 *arg1) {
    volatile s32 w[2];
    u8 *params;

    CController_Ctor(self, arg1, self + 0x18);
    params        = self + 0x18;
    *(u8 **) self = &CGradualLookAtController_vtable;
    ControllerParams_Ctor(params);
    *(s32 *) (params + 0x10) = 0;
    *(s32 *) (params + 0x14) = 0;
    *(s32 *) (params + 0x18) = 0;
    ControllerParams_SetType(params, 0x10);
    w[0]                     = 0x199;
    w[1]                     = 0x199;
    *(s32 *) (params + 0x20) = 0x199;
    *(s16 *) (params + 0x1C) = 7;
    *(s8 *) (params + 0x24)  = 0;
    *(s32 *) (params + 0x28) = 0;
    *(s32 *) (params + 0x2C) = 0;
    *(s8 *) (params + 0x25)  = 0;
    *(s16 *) (self + 0x10)   = 0x10;
    *(s8 *) (self + 0x48)    = 1;
    ((VA *) self)->f3(*(s32 *) (arg1 + 4));
    if (*(s32 *) (self + 0x44) == 0) {
        *(s32 *) (self + 0x44) = *(s32 *) (self + 4);
    }
    return self;
}
}
