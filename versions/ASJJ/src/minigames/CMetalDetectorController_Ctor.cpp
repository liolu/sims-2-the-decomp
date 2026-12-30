/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);
void *Mem_New(s32, s32, s32);
void *CActorObject_CtorFromId(void *, s32);
M2C_UNK Actor_PlayAnim(void *, s32, s32, s32, s32);
extern M2C_UNK CMetalDetectorController_vtable;
extern M2C_UNK gCamera;
}
struct VC {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of controller 18: puts the metal detector (object 0xFE, actor +0x1C) in hand and remembers the
 * camera state at +0x30. */
extern "C" void *CMetalDetectorController_Ctor(void *self, void *arg1) {
    void *params;
    void *detector;
    void *heldObject;
    CController_Ctor(self, arg1, (u8 *) self + 0x18);
    params             = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CMetalDetectorController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x12);
    *(s16 *) ((u8 *) self + 0x10) = 0x12;
    ((VC *) self)->f3(*(s32 *) ((u8 *) arg1 + 4));
    *(s8 *) ((u8 *) self + 0x34)  = 0;
    *(s8 *) ((u8 *) self + 0x35)  = 1;
    *(s32 *) ((u8 *) self + 0x28) = 0;
    *(s8 *) ((u8 *) self + 0x35)  = 1;
    *(s32 *) ((u8 *) self + 0x2C) = 0;
    *(s32 *) ((u8 *) self + 0x30) = *(s32 *) ((u8 *) &gCamera + 0x264);
    detector                      = Mem_New(0x214, 3, 4);
    if (detector != 0) {
        detector = CActorObject_CtorFromId(detector, 0xFE);
    }
    *(void **) (*(u8 **) ((u8 *) self + 4) + 0x1C) = detector;
    heldObject                                     = *(void **) (*(u8 **) ((u8 *) self + 4) + 0x1C);
    *(s32 *) ((u8 *) heldObject + 4)               = (s32) (*(s32 *) ((u8 *) heldObject + 4) & ~4);
    Actor_PlayAnim(detector, 0x87, 0, 1, 0);
    return self;
}
