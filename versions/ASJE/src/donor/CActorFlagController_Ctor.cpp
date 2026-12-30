/* compiler: 1.2/sp2p3  */
/* func_0201cbc0 from sims-2-the/src/auto/func_0201cbc0.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef long s32;
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};
extern "C" {
extern void CController_Ctor(...);
extern void ControllerParams_SetType(...);
extern void ControllerParams_Ctor(...);
extern u8 CActorFlagController_vtable;

/* Constructor of the controller that changes an actor's flags (type 0x36): by default sets an empty mask on its
 * own actor. */
void *CActorFlagController_Ctor(void *arg0, void *initParams) {
    u8 *self = (u8 *) arg0;
    u8 *params;
    CController_Ctor(self, initParams, self + 0x18);
    params        = self + 0x18;
    *(u8 **) self = &CActorFlagController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x36);
    *(s32 *) (params + 0x10) = 0;
    *(s32 *) (params + 0x14) = 0;
    *(s8 *) (params + 0x18)  = 1;
    *(s16 *) (self + 0x10)   = 0x36;
    ((VA *) self)->f3(*(s32 *) ((u8 *) initParams + 4));
    return self;
}
}
