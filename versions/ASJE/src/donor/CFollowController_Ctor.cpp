/* compiler: 1.2/sp2p3  */
/* CFollowController_Ctor from sims-2-the/src/auto/CFollowController_Ctor.cpp (same code in another game of this workspace),
 * reused by tools/donor_match.py */
typedef unsigned char u8;
typedef unsigned short u16;
typedef long s32;
typedef unsigned long u32;
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};
extern "C" {
extern u8 CFollowController_vtable[];
extern void CController_Ctor(...);
extern void ControllerParams_Ctor(u8 *arg0);
extern void ControllerParams_SetType(u8 *arg0, s32 arg1);

/* Constructor of the controller that makes an actor follow another (type 2): default follow distance 10.0, no
 * followed actor. */
u8 *CFollowController_Ctor(u8 *self, u8 *arg1) {
    u8 *params;
    volatile s32 fr[2];
    CController_Ctor(self, arg1, self + 0x18);
    *(u32 *) self = (u32) CFollowController_vtable;
    params        = self + 0x18;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 2);
    *(u32 *) (params + 0x10) = 0;
    fr[0]                    = 0xA000;
    fr[1]                    = 0xA000;
    *(u32 *) (params + 0x14) = 0xA000;
    *(u32 *) (self + 0x34)   = 0;
    *(u32 *) (self + 0x38)   = 0;
    *(u32 *) (self + 0x3C)   = 0;
    *(u16 *) (self + 0x10)   = 2;
    ((VA *) self)->f3(*(s32 *) (arg1 + 4));
    *(u16 *) (self + 0x40) = 0;
    return self;
}
}
