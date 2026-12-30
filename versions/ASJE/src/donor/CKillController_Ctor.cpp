/* compiler: 1.2/sp2p3  */
/* CKillController_Ctor from sims-2-the/src/auto/CKillController_Ctor.cpp (same code in another game of this workspace), reused
 * by tools/donor_match.py */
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
extern u8 CKillController_vtable;
extern void CController_Ctor(...);
extern void ControllerParams_SetType(...);
extern void ControllerParams_Ctor(...);

/* Constructor of the controller that removes an actor (type 0x1E): by default removes its own actor without
 * touching the room table. */
void *CKillController_Ctor(void *self, void *arg1) {
    u8 *obj;
    u8 *params;
    obj = (u8 *) self;
    CController_Ctor(self, arg1, obj + 0x18);
    params       = obj + 0x18;
    *(u8 **) obj = &CKillController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x1E);
    *(s32 *) (params + 0x10) = 0;
    *(u8 *) (params + 0x14)  = 0;
    *(s16 *) (obj + 0x10)    = 0x1E;
    ((VA *) obj)->f3(*(s32 *) ((u8 *) arg1 + 4));
    return self;
}
}
