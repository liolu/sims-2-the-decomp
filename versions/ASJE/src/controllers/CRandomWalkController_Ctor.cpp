/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
extern "C" void CController_Ctor(void *, void *, void *);
extern "C" void CRandomWalkControllerParams_Ctor(void *);
extern "C" u8 CRandomWalkController_vtable;

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 b);
};

/* Constructor of the random stroll controller (type 0xA): remembers the actor position (+0x54) to detect a stop,
 * and starts after one frame. */
extern "C" void *CRandomWalkController_Ctor(void *self, void *arg1) {
    u8 *actor;
    u8 *actorPos;
    volatile s32 tmp[3];
    s32 v;

    CController_Ctor(self, arg1, (u8 *) self + 0x18);
    *(void **) self = (void *) &CRandomWalkController_vtable;
    CRandomWalkControllerParams_Ctor((u8 *) self + 0x18);
    *(s32 *) ((u8 *) self + 0x40) = 0;
    *(s32 *) ((u8 *) self + 0x44) = 0;
    *(s32 *) ((u8 *) self + 0x48) = 0;
    *(s32 *) ((u8 *) self + 0x54) = 0;
    *(s32 *) ((u8 *) self + 0x58) = 0;
    *(s32 *) ((u8 *) self + 0x5C) = 0;
    *(s16 *) ((u8 *) self + 0x10) = 0xA;
    ((VA *) self)->f3(*(s32 *) ((u8 *) arg1 + 4));
    *(s32 *) ((u8 *) self + 0x4C) = 1;
    *(s8 *) ((u8 *) self + 0x50)  = 0;
    actor                         = *(u8 **) ((u8 *) self + 4);
    actorPos                      = (u8 *) &((CActor *) actor)->pos.x;
    v                             = ((CActor *) actor)->pos.x;
    tmp[0]                        = v;
    *(s32 *) ((u8 *) self + 0x54) = v;
    v                             = *(s32 *) (actorPos + 4);
    tmp[1]                        = v;
    *(s32 *) ((u8 *) self + 0x58) = v;
    v                             = *(s32 *) (actorPos + 8);
    tmp[2]                        = v;
    *(s32 *) ((u8 *) self + 0x5C) = v;
    return self;
}
