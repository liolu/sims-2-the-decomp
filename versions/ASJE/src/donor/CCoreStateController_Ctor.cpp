/* compiler: 1.2/sp2p3  */
/* func_02026b78 from sims-2-the/src/auto/func_02026b78.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef long s32;
typedef s32 M2C_UNK;
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(int);
};
extern "C" {
extern void CController_Ctor(...);
extern void ControllerParams_SetType(...);
extern void ControllerParams_Ctor(...);
extern M2C_UNK CCoreStateController_vtable;

/* Constructor of the controller that sets the state of the GPMenu::CCore main menu (type 0x26): state 0 and no
 * refresh by default. */
void *CCoreStateController_Ctor(void *self, void *params) {
    u8 *bytes;
    u8 *ownParams;
    bytes = (u8 *) self;
    CController_Ctor(self, params, bytes + 0x18);
    ownParams                             = bytes + 0x18;
    (*(M2C_UNK **) ((s8 *) (self) + (0))) = &CCoreStateController_vtable;
    ControllerParams_Ctor(ownParams);
    ControllerParams_SetType(ownParams, 0x26);
    (*(s32 *) ((s8 *) (ownParams) + (0x10))) = 0;
    (*(s8 *) ((s8 *) (ownParams) + (0x14)))  = 0;
    (*(s32 *) ((s8 *) (ownParams) + (0x18))) = 0;
    (*(s16 *) ((s8 *) (self) + (0x10)))      = 0x26;
    ((VA *) bytes)->f3((*(s32 *) ((s8 *) (params) + (4))));
    return self;
}
}
