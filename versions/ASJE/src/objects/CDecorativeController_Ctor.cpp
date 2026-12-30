/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);
M2C_UNK Sound_SetVolume(s32, s32);
s32 Sound_PlayAt(s32, void *);
extern M2C_UNK CDecorativeController_vtable;
}
struct VC {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of controller 26; starts a looping sound for the portable waterfall 0x65 (sound 0xD6) and the
 * jellyfish tank 0x60 (sound 0xF1, volume 0x20). */
extern "C" void *CDecorativeController_Ctor(void *self, void *initData) {
    u16 objectId;
    void *owner;
    void *params;
    CController_Ctor(self, initData, (u8 *) self + 0x18);
    params             = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CDecorativeController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x1A);
    *(s16 *) ((u8 *) self + 0x10) = 0x1A;
    ((VC *) self)->f3(*(s32 *) ((u8 *) initData + 4));
    *(s32 *) ((u8 *) self + 0x28) = -1;
    owner                         = *(void **) ((u8 *) self + 4);
    objectId                      = *(u16 *) ((u8 *) owner + 0xA);
    if (objectId == 0x65) {
        *(s32 *) ((u8 *) self + 0x28) = Sound_PlayAt(0xD6, (u8 *) owner + 0x78);
    } else if (objectId == 0x60) {
        *(s32 *) ((u8 *) self + 0x28) = Sound_PlayAt(0xF1, (u8 *) owner + 0x78);
        Sound_SetVolume(*(s32 *) ((u8 *) self + 0x28), 0x20);
    }
    return self;
}
