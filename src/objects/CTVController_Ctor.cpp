/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32);
};
extern "C" {
void CController_Ctor(...);
void ControllerParams_SetType(...);
void ControllerParams_Ctor(...);
s8 Random_GetRange(...);
extern M2C_UNK CTVController_vtable;

/* Constructs controller 64: television off (+0x28), no sound (+0x2C), frame 0 (+0x30) and a random channel from 0
 * to 4 (+0x31). */
void *CTVController_Ctor(void *self, void *createInfo) {
    u8 *p = (u8 *) self;
    void *params;
    CController_Ctor(self, createInfo, p + 0x18);
    params                           = p + 0x18;
    ((CTVController *) self)->vtable = &CTVController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x40);
    ((CTVController *) self)->type = 0x40;
    ((VA *) self)->f3(M2C_FIELD(createInfo, s32 *, 4));
    ((CTVController *) self)->isOn        = 0;
    ((CTVController *) self)->isPlaying   = 0;
    ((CTVController *) self)->soundHandle = 0;
    ((CTVController *) self)->frameIndex  = 0;
    ((CTVController *) self)->channel     = Random_GetRange(0, 4);
    ((CTVController *) self)->frameTimer  = 0;
    return self;
}
}
