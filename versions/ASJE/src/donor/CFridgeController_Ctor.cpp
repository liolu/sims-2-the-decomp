/* compiler: 1.2/sp2p3  */
/* func_0202c0f8 from sims-2-the/src/auto/func_0202c0f8.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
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
extern u8 CFridgeController_vtable;

/* Constructor of controller 31 (fridge): type 0x1F, copies the parameters, no sound playing (+0x28 = -1). */
void *CFridgeController_Ctor(void *memory, void *initData) {
    u8 *self = (u8 *) memory;
    u8 *params;
    CController_Ctor(self, initData, self + 0x18);
    params        = self + 0x18;
    *(u8 **) self = &CFridgeController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x1F);
    *(s16 *) (self + 0x10) = 0x1F;
    ((VA *) self)->f3(*(s32 *) ((u8 *) initData + 4));
    *(s32 *) (self + 0x28) = -1;
    return self;
}
}
